////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren (tel)
// Module:      EVO_AliasMap.hxx
// Created:     Friday February 02, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/02/07       Initial implementation, tel_PMOS_111603
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/AliasMap/EVO_AliasMap.cxx
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_TestProg.hxx>
#endif


#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#else // ! defined(STAND_ALONE)

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#ifndef PRIMITIVE_ARRAYS_HXX
#include <PrimitiveArrays.hxx>
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif

#endif // ! defined(STAND_ALONE)

#ifndef UTL_WAVEFORM_SUPPORT_H
#include <dev/UTLWaveformSupport.h>
#endif


#include <vector>

//////////////////////////////////////////////////////////////////////////////////////
//
// NEW ALIAS MAP FOR UNISON DIGITAL
//
//////////////////////////////////////////////////////////////////////////////////////

// ***************************************************************************** 
// EVAM_EventTypes enum contains the different alias events as used by MSDI

enum EVAM_EventTypes {
    EVAM_InvalidEvent = 0,
    EVAM_DriveDataLow = 1,
    EVAM_DriveDataHigh,
    EVAM_CompareDataLow,
    EVAM_CompareDataHigh,
    EVAM_CompareDataMidBand,
    EVAM_CompareDataValid,
    EVAM_CompareMask,
    EVAM_RepeatLastDataState,
    EVAM_DSPSend,
    EVAM_DSPCompare,
    EVAM_RegSend,
    EVAM_RegSendInvert,
    EVAM_RegCompare,
    EVAM_RegCompareInvert,
    EVAM_EndEvents
};

// ***************************************************************************** 
// Enum to identify various edges of WFFormat object from TimingResolver point
// of view.

enum EVW_EdgeType {
    EVW_ET_Unknown,
    // Drive DataEdge types
    EVW_ET_DriveData,
    EVW_ET_DriveReturn,
    EVW_ET_DrivePrecede,
    EVW_ET_DriveData2,
    // Drive IOEdge types
    EVW_ET_DriveIOStart,
    EVW_ET_DriveIOReturn,
    // Compare IOEdge types
    EVW_ET_CompareIOStart,
    EVW_ET_CompareIOReturn,
    // Compare DataEdge types
    EVW_ET_CompareData,
    EVW_ET_CompareClose,
    EVW_ET_MAX_EdgeType
};

enum UNAM_PARAM_TYPE
{
    UNAM_PARAM_TYPE_UNDEF,
    UNAM_PARAM_TYPE_NUMDATA,
    UNAM_PARAM_TYPE_AVAILABLE,
    UNAM_PARAM_TYPE_ALIAS,
    UNAM_PARAM_TYPE_SOURCE,
    UNAM_PARAM_TYPE_REFERENCE,
    UNAM_PARAM_TYPE_DIRECTION,
    UNAM_PARAM_TYPE_SCAN,
    UNAM_PARAM_TYPE_DATA,
    UNAM_PARAM_TYPE_LAST // keep this last
};

enum UNAM_SOURCE
{
    UNAM_SOURCE_UNDEF,
    UNAM_SOURCE_PAT,
    UNAM_SOURCE_APG,       // not valid for GUI
    UNAM_SOURCE_REGSEND,
    UNAM_SOURCE_REGSEND_I, // not valid for GUI
    UNAM_SOURCE_DSPSEND,
    UNAM_SOURCE_PREV,
    UNAM_SOURCE_LAST // keep this last
};

enum UNAM_DIR
{
    UNAM_DIR_UNDEF,
    UNAM_DIR_INPUT,
    UNAM_DIR_OUTPUT,
    UNAM_DIR_MASK,
    UNAM_DIR_BOTH,
    UNAM_DIR_LAST // keep this last
};

enum UNAM_SCAN_DIR
{
    UNAM_SCAN_DIR_UNDEF,
    UNAM_SCAN_DIR_INPUT,
    UNAM_SCAN_DIR_OUTPUT,
    UNAM_SCAN_DIR_LAST // keep this last
};

static const char UNAM_EMPTY_ALIAS = ' ';
#define EVW_InvalidAliasGrpId -1
namespace AliasMapRec {

    // Enums and Structs used to Serialize the UNO_AliasMap Object.

    enum RecType {
        TYPE_MAP_REC,
        TYPE_GROUP_REC,
        TYPE_ROW_REC
    };

    struct Rec {
        RecType type;
        int size;
    };

    struct MapRec: public Rec {
        int numGroups;
    };

    struct GroupRec: public Rec {
        int numData;
        int numRows;
    };

    struct RowRec: public Rec {
        int data;
        UNAM_SOURCE source;
        UNAM_DIR direction;
        UNAM_SCAN_DIR scanDirection;
        char alias;
        char refAlias;
        int16 unused;
    };
};

typedef std::vector<unsigned char> ByteVector;


class UNO_AliasMap : public BaseSymbol
{
    public:
        //=============================================================================
        // Constructors/Destructors
        //=============================================================================

#if !defined(STAND_ALONE)      
        //-----------------------------------------------------------------------------
        // Default constuctor
        //-----------------------------------------------------------------------------
        UNO_AliasMap();
#endif // !defined(STAND_ALONE)      

        //-----------------------------------------------------------------------------
        // Constuctor with AliasMap name
        //-----------------------------------------------------------------------------
        UNO_AliasMap( const char* name);

        //-----------------------------------------------------------------------------
        // Copy constructor
        //-----------------------------------------------------------------------------
        UNO_AliasMap( const char* name, const UNO_AliasMap& source_aliasmap);
        UNO_AliasMap( const UNO_AliasMap& source_aliasmap);

        //-----------------------------------------------------------------------------
        // Destructor
        //-----------------------------------------------------------------------------
        virtual ~UNO_AliasMap( void );


        //=============================================================================
        // Alias ID and group ID lookup. Group ID here is not same as group index used elsewhere
        // These methods simply return the values by using a lookup table. The lookup table
        // will be updated when changes are made to the Alias information.
        //=============================================================================

        //--------------------------------------------------------------------------
        // Returns boolean which shows whether the Clear command in GUI
        // is active for the current alias.
        //--------------------------------------------------------------------------
        bool ClearActive(int group_index);

        //-----------------------------------------------------------------------------
        // Get the ID of this Alias map object
        //-----------------------------------------------------------------------------
        int GetId(void) const;

        //-----------------------------------------------------------------------------
        // Convert alias char to alias ID
        //-----------------------------------------------------------------------------
        int AliasToAliasId(char alias_char) const;

        //-----------------------------------------------------------------------------
        // Convert alias ID to alias char
        //-----------------------------------------------------------------------------
        char AliasIdToAlias(int alias_id) const;

        //-----------------------------------------------------------------------------
        // Convert alias char to alias group ID (not same as alias group index)
        //-----------------------------------------------------------------------------
        int AliasToAliasGroupId(char alias_char) const;


        //-----------------------------------------------------------------------------
        // Return an id based on the ScanGroup for the specified alias. The Id will be
        // -1 if the alias is not in a ScanGroup. Return values for vaild ScanAliasIds
        // are 0..3 (there are a maximum or 4 scan alias per direction).
        //-----------------------------------------------------------------------------
        int GetScanAliasId(char alias_char) const;

        //-------------------------------------------------------------------------------------------
        // Returns the parnter alias that has the same direction as the specified alias but the data
        // value that is specified.
        //-------------------------------------------------------------------------------------------
        int GetPartnerAliasId(int targetAliasId, int targetData) const;

        //****************************************************************************
        // returns the num_data bits for the specified alias
        //****************************************************************************
        int GetNumDataBits(char alias) const;

        //=============================================================================
        // Group access. Group index here is not same as group ID
        //=============================================================================

        //-----------------------------------------------------------------------------
        // Returns number of groups
        //-----------------------------------------------------------------------------
        int GetNumberOfGroups() const;

        //-----------------------------------------------------------------------------
        // Get num data by group index
        //-----------------------------------------------------------------------------
        int GetGroupNumData(int group_index) const;

        //-----------------------------------------------------------------------------
        // Get instrument availability string
        //-----------------------------------------------------------------------------
        const char* GetGroupAvailability(int group_index);

        //-----------------------------------------------------------------------------
        // Get group scan group aliases by group index and direction
        //-----------------------------------------------------------------------------
        const char* GetGroupScanGroups(int group_index, UNAM_SCAN_DIR direction) const;


        //=============================================================================
        // Row based access
        //=============================================================================

        //-----------------------------------------------------------------------------
        // Returns number of aliases in the specified group.
        //-----------------------------------------------------------------------------
        int GetNumAliases(int group_index) const;

        //-----------------------------------------------------------------------------
        // Get group aliases by group index
        //-----------------------------------------------------------------------------
        const char* GetGroupAliases(int group_index) const;

        //-----------------------------------------------------------------------------
        // Get group aliases by group Id
        //-----------------------------------------------------------------------------
        const char* GetAliasesByGroupId(int group_id) const;

        //-----------------------------------------------------------------------------
        // Get aliases by group index and alias row.
        // Returns char(0), if parameters are out of index.
        //-----------------------------------------------------------------------------
        char GetAlias(int group_index, int alias_row) const;

        //-----------------------------------------------------------------------------
        // Returns Alias information for the specified group, and alias based on
        // the index of the group and alias.  The returned value is the alias,
        // other information is returned through reference parameters. If the alias
        // row does not use RefAlias, the refalias will be returned as char(0). If
        // row is a RefAlias, the source, dir and data of the referenced alias
        // will be returend.
        //-----------------------------------------------------------------------------
        char GetAliasData(int group_index, int alias_row, UNAM_SOURCE& source, UNAM_DIR& dir, int& data, char& refalias) const;

        //-----------------------------------------------------------------------------
        // Returns Alias information for the specified alias. The information for this
        // alias is returned through reference parameters. If the alias
        // is not a RefAlias, the refalias will be returned as char(0). If
        // alias is a RefAlias, the source, dir and data of the referenced alias
        // will be returend.  The return value will be false if the alias is not
        // in the AliasMap.
        //-----------------------------------------------------------------------------
        bool GetAliasData(char alias, UNAM_SOURCE& source, UNAM_DIR& dir, int& data, char& refalias) const;


        //=============================================================================
        // Alias access
        //=============================================================================

        //-----------------------------------------------------------------------------
        // Get alias defined data by alias char or group and alias row
        // If the alias is a reference alias, the Data for the referenced alias is returned.
        // If the alias is not in the alias map, the data will be -1;
        //-----------------------------------------------------------------------------
        int GetAliasData(char alias_char) const;
        int GetAliasData(int group_index, int alias_row) const;

        //-----------------------------------------------------------------------------
        // Get alias defined direction by alias char or group and alias row
        // If the alias is a reference alias, the direction for the referenced alias is returned.
        // If the alias is not in the alias map, the direction will be UNAM_DIR_UNDEF.
        //-----------------------------------------------------------------------------
        UNAM_DIR GetAliasDirection(char alias_char) const;
        UNAM_DIR GetAliasDirection(int group_index, int alias_row) const;

        //-----------------------------------------------------------------------------
        // Get alias defined source by alias char or group and alias row
        // If the alias is not in the alias map, the direction will be UNAM_SOURCE_UNDEF.
        //-----------------------------------------------------------------------------
        UNAM_SOURCE GetAliasSource(char alias_char) const;
        UNAM_SOURCE GetAliasSource(int group_index, int alias_row) const;

        //-----------------------------------------------------------------------------
        // Get alias defined reference alias by alias char or group and alias row
        // If the alias is not a reference alias, the return value is char(0)
        //-----------------------------------------------------------------------------
        char GetReferenceAlias(char alias_char) const;
        char GetReferenceAlias(int group_index, int alias_row) const;

        //-----------------------------------------------------------------------------
        // Get alias defined scan direction by alias char or group and alias row (slower than GetGroupScanGroups())
        // If the alias is not in the alias map or not scan alias, the direction will be UNAM_SCAN_DIR_UNDEF.
        //-----------------------------------------------------------------------------
        UNAM_SCAN_DIR GetAliasScanDirection(char alias_char) const;
        UNAM_SCAN_DIR GetAliasScanDirection(int group_index, int alias_row) const;

        // ------------------------------------------------------------------
        // Returns PatSelField for specified alias character
        // ------------------------------------------------------------------
        UTL::PatSelField GetPatSelect(unsigned char alias_char, bool is_scan) const;

        //=============================================================================
        // Group adding. Group index here is not same as group ID
        //=============================================================================

        //-----------------------------------------------------------------------------
        // Add a group to the alias map and return the group index of the new group.
        // Will insert to specified not negative position.
        //-----------------------------------------------------------------------------
#if !defined(STAND_ALONE)      
        int AddGroup(int insert_index = -1);
#else
        int AddGroup();
#endif // !defined(STAND_ALONE)      

        //-----------------------------------------------------------------------------
        // Add Alias information to define one row of the group. Returns false
        // if group_index is not valid, or alias already exists.
        // Will insert to specified not negative position.
        //-----------------------------------------------------------------------------
        bool AddAlias(int group_index, char alias, int data = 0, UNAM_DIR direction = UNAM_DIR_UNDEF, UNAM_SOURCE source = UNAM_SOURCE_UNDEF, int insert_index = -1);

        //-----------------------------------------------------------------------------
        // Add Alias information for a Reference Alias row. Returns false
        // if group_index is not valid, or alias already exists.
        // Will insert to specified not negative position.
        //-----------------------------------------------------------------------------
        bool AddRefAliasData(int group_index, char alias, char refalias, UNAM_SOURCE source, int insert_index = -1);

        //-----------------------------------------------------------------------------
        // Set num data by group index
        // if group_index is not valid, or num_data is invalid
        //-----------------------------------------------------------------------------
        bool SetGroupNumData(int group_index, int num_data);
        bool SetGroupNumData(int group_index, const char* num_data_str);

        //-----------------------------------------------------------------------------
        // Set instrument availability mask by group index.
        //-----------------------------------------------------------------------------
        bool SetGroupAvailability(int group_index, const char* digital_type_names);

        //-----------------------------------------------------------------------------
        // Set group scan group aliases by group index and direction
        //-----------------------------------------------------------------------------
        bool SetGroupScanGroup(int group_index, UNAM_SCAN_DIR direction, const char* scan_aliases);
        bool SetGroupScanGroup(int group_index, const char* direction, const char* scan_aliases);


        //=============================================================================
        // Alias adding. Group index here is not same as group ID
        //=============================================================================

#if !defined(STAND_ALONE)      
        //-----------------------------------------------------------------------------
        // Set Alias char. Returns false
        // if group_index is not valid, or alias already exists.
        // Will not alias change other parameters.
        //-----------------------------------------------------------------------------
        bool SetAlias(int group_index, int alias_row, char alias_char);
#endif // !defined(STAND_ALONE)      

        //-----------------------------------------------------------------------------
        // Set alias defined data by alias char or group and alias row
        // Returns false if the alias is not in the AliasMap or the data is invalid
        //-----------------------------------------------------------------------------
        bool SetAliasData(char alias_char, int data);
        bool SetAliasData(int group_index, int alias_row, int data);
        
        //-----------------------------------------------------------------------------
        // Set alias defined direction by alias char or group and alias row
        // Returns false if the alias is not in the AliasMap.
        //-----------------------------------------------------------------------------
        bool SetAliasDirection(char alias_char, UNAM_DIR direction);
        bool SetAliasDirection(char alias_char, const char* direction);

        //-----------------------------------------------------------------------------
        // Set alias defined source by alias char or group and alias row
        // Returns false if the alias is not in the AliasMap.
        // Char interface is different for GUI.
        //-----------------------------------------------------------------------------
        bool SetAliasSource(char alias_char, UNAM_SOURCE source);
        bool SetAliasSource(char alias_char, const char* source, bool guiMode = false);

        //-----------------------------------------------------------------------------
        // Set alias defined reference alias by alias char or group and alias row
        // Returns false if the ref_alias is not in the AliasMap or the alias_char is
        // already defined in the AliasMap
        //-----------------------------------------------------------------------------
        bool SetReferenceAlias(char alias_char, char ref_alias);
        bool SetReferenceAlias(int group_index, int alias_row, char ref_alias);

        //-----------------------------------------------------------------------------
        // Set alias defined scan direction by alias char or group and alias row (slower than SetGroupScanGroup())
        // Returns false if the alias is not in the AliasMap.
        //-----------------------------------------------------------------------------
        bool SetAliasScanDirection(char alias_char, UNAM_SCAN_DIR direction);
        bool SetAliasScanDirection(char alias_char, const char* direction);

#if !defined(STAND_ALONE)      
        //=============================================================================
        // Group and alias removing. Group index here is not same as group ID
        //=============================================================================

        //-----------------------------------------------------------------------------
        // Remove specified group
        // This operation will invalidate all group indexes after removed one.
        // Returns false if the group_index is not valid.
        //-----------------------------------------------------------------------------
        bool RemoveGroup(int group_index);

        //-----------------------------------------------------------------------------
        // Remove specified alias
        // Returns false if the group_index or alias_row is not valid.
        //-----------------------------------------------------------------------------
        bool RemoveAliasRow(int group_index, int alias_row);

#endif // !defined(STAND_ALONE)      

        //=============================================================================
        // Support methods
        //=============================================================================

        // ------------------------------------------------------------------
        // Returns help string for each paramenter.
        // ------------------------------------------------------------------
        static const char* GetParameterHelpInfo(UNAM_PARAM_TYPE param);

        // ------------------------------------------------------------------
        // Returns a string for each source type.
        // Char interface is different for GUI.
        // ------------------------------------------------------------------
        static const char* GetSourceString(UNAM_SOURCE source, bool guiMode = false);

        // ------------------------------------------------------------------
        // Returns a string for each dir type.
        // ------------------------------------------------------------------
        static const char* GetDirString(UNAM_DIR dir);

        // ------------------------------------------------------------------
        // Returns a string for each scan dir type.
        // ------------------------------------------------------------------
        static const char* GetScanDirString(UNAM_SCAN_DIR dir);

        // ------------------------------------------------------------------
        // Returns source type from string.
        // Return value is UNAM_SOURCE_LAST, if string type is not found.
        // Char interface is different for GUI.
        // ------------------------------------------------------------------
        static UNAM_SOURCE GetSourceType(const char* source, bool guiMode = false);

        // ------------------------------------------------------------------
        // Returns dir type from string.
        // Return value is UNAM_DIR_LAST, if string type is not found.
        // ------------------------------------------------------------------
        static UNAM_DIR GetDirType(const char* dir);

        // ------------------------------------------------------------------
        // Returns scan dir type from string.
        // Return value is UNAM_SCAN_DIR_LAST, if string type is not found.
        // ------------------------------------------------------------------
        static UNAM_SCAN_DIR GetScanDirType(const char* dir);
        
        // ------------------------------------------------------------------
        // If any alias specified in ScanGroup or RefAlias is not valid, give an error and return false.
        // If Data or Direction is defined with RefAlias, give a warning and return true.
        // ------------------------------------------------------------------
        bool Validate() const;
        
        //-----------------------------------------------------------------------------
        // Serialize the UNO_AliasMap object in preparation for storage in a binary file.
        // Returns a ByteVector containing the serialized data.
        //-----------------------------------------------------------------------------
        ByteVector* Serialize(void) const;

        //-----------------------------------------------------------------------------
        // Deserialize the UNO_AliasMap object in preparation for storage in a binary file.
        // Returns a bool to indicate whether the data was properly serialized or not.
        //-----------------------------------------------------------------------------
        bool Deserialize(const ByteVector* dataVector);

        //-----------------------------------------------------------------------------
        // Clear out all data in the UNO_Alias object.
        //-----------------------------------------------------------------------------
        void Zap(void);

        //-----------------------------------------------------------------------------
        // Perform bitwise operations and conversion for 'Data' columns.
        //-----------------------------------------------------------------------------
        bool PackData(int& data, int data_index, const char* str, int group_index, int sub_row);
        const char* UnpackData(int data, int data_index, UNAM_DIR unamDir);
        void MaskNumDataBits(int numdata, int& data);

#if !defined(STAND_ALONE)      

        //-----------------------------------------------------------------------------
        // Display the contents of the object.
        //-----------------------------------------------------------------------------
        virtual void DebugDump__vtl( FILE*        the_file   = stderr,
                                     unsigned int the_indent = 0,
                                     const char*  the_select = NULL ) const;

        //-----------------------------------------------------------------------------
	// General custom function to handle cross library calls.
        //-----------------------------------------------------------------------------
	virtual void CustomAction__vtl(ev_ObjectDataTransport &obdt);

        //-----------------------------------------------------------------------------
        // Send change status to ancestors.
        //-----------------------------------------------------------------------------
        void ChangeNotify();

       // Returns true if the AliasMap is destructible because not used by any patterns
       // Returns false with an error message if not destructible
       bool DestroyAliasMap();
       bool Destructible() const;

#endif // !defined(STAND_ALONE)      

        //-----------------------------------------------------------------------------
	// Update the AliasGroup availability for currently installed digital types
        //-----------------------------------------------------------------------------
	bool UpdateAliasGroupAvailablity(int group_index);

        //-----------------------------------------------------------------------------
        // Returns the Largest AliasId used in this AliasMap
        //-----------------------------------------------------------------------------
       int GetLargestAliasId() const;
    
       //-----------------------------------------------------------------------------
       // Returns the vector of alias map names
       //-----------------------------------------------------------------------------
       static std::vector<std::string>& GetAliasMapNames(){return m_aliasMapNames;};

    protected:
        inline bool SetChrptr1dArray( Chrptr1dArray& array, int index, const char* str);
        inline const char* GetChrptr1dArray( const Chrptr1dArray& array, int index) const;
        inline int FindInChrptr1dArray(const Chrptr1dArray& array, int index, char alias_char) const;
        inline bool CleanInChrptr1dArray(Chrptr1dArray& array, int index, char alias_char);
        inline bool AddInChrptr1dArray(Chrptr1dArray& array, int index, char alias_char);

        bool UpdateAliasToGroupID(const char *aliasStr);
        int GetAliasGrpId(const char *aliasStr);
        
        void Clone( const UNO_AliasMap& source_aliasmap);

        static bool GetBit(int field, int bitIndex);
        static void SetBits(int& field, int mask, int shift, int bits);

        char ResolveReferenceAlias(char alias_char) const;

    private:
        int m_aliasMapID;
        int m_lastAlias;
        IntArray m_aliasToAliasID;// index is char
        IntArray m_aliasIDToAlias;

        IntArray m_aliasIDToSource;
        IntArray m_aliasIDToDir;
        IntArray m_aliasIDToData;
        IntArray m_aliasIDToRefAlias;
        IntArray m_aliasIDToGroupIndex;

        int m_numGroups;
        IntArray m_aliasToGroupID;// index is char
        IntArray m_groupAliasNum;
        Chrptr1dArray m_groupAliasesStr;
        IntArray m_groupNumData;
        Chrptr1dArray m_groupAvailability;
        bool availabilityUpdated;
        Chrptr1dArray m_groupScanInputAliasesStr;
        Chrptr1dArray m_groupScanOutputAliasesStr;
        static std::vector<std::string> m_aliasMapNames;
};


//------------------------------------------------------------------------------





