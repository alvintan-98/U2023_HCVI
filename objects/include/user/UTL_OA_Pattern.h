
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Pattern.h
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

#include <StringVars.h>
#include <ObjectBase.h>
#include <PinVars.h>
#include <EnumVars.h>

// #include <UnisonInclude.h>

// CONSTANT DECLARATION ********************************************************

namespace UTL
{
    /** @file
    @brief Defines @ref PatternAPIs "Pattern" object APIs */
    /** @defgroup PatternAPIs Pattern
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Pattern object is a reference to an instance of the Unison Pattern
    object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternTool">Pattern Tool</a>.
            
    The Pattern API calls allow access to the pattern and vector data,
    and allow pattern vector modifications.        
    */
            
    /** @defgroup Pattern_ENUMS Pattern API Support Enums
	@{
	@ingroup PatternAPIs
	@par Pattern Support Enums
    
    */
// ENUM DECLARATIONS ***********************************************************
    enum PATTERN_TYPE
    {
        PATTERN_LOGIC,                  ///< Logic pattern.
        PATTERN_SCAN,                   ///< Scan pattern.
        PATTERN_KAP,                    ///< Keep Alive pattern (KAP).
        PATTERN_USEQ,                   ///< Micro-sequencer pattern (USeq).
	INVALID_PATTERN_TYPE
    };

    enum PATTERN_VECTOR_TYPE 
    {
	PATTERN_VECTOR_SCAN,
	PATTERN_VECTOR_PARALLEL
    };
    enum PIN_REF_TYPE {
        PIN_REF_DSPSEND,                ///< DSP Send reference
        PIN_REF_REGSEND,                ///< Register Send reference
        PIN_REF_CAPTURE,                ///< DSP Capture reference
        PIN_REF_ALIGN,                  ///< MPT Align reference
        PIN_REF_INVALID
    };

    typedef EnumS<PIN_REF_TYPE>          PinRefTypeS;
    typedef EnumS<PATTERN_VECTOR_TYPE>   PatternVectorTypeS;
    typedef EnumS<PATTERN_TYPE>          PatternTypeS;
    typedef EnumM<PATTERN_TYPE>          PatternTypeM;

    /** @} */
    /** @defgroup Pattern_STRUCTS Pattern API Support Structs
	@{
	@ingroup PatternAPIs
	@par Pattern Support Structs
    */
// STRUCT DECLARATIONS *********************************************************
    /** @brief Struct used for digital Pattern objects */
   struct PatternVectorInfo
   {
         StringS              Label;                  ///< Label assigned to this vector.
         StringS              AliasData;              ///< Alias array, one per pin.
         StringS              MicroInstr;             ///< Micro instruction string for this vector.
         StringS              Triggers;               ///< Trigger string for this vector.
         StringS              Comment;                ///< Comment string for this vector.
         StringS              WFTRef;                 ///< Waveform used on the vector.
         StringS              SubsetPinsName;         ///< SubsetPin list name used on the vector.
	 StringS              USeqPinsName;           ///< USeqPins list name used on the vector.
	 PatternVectorTypeS   VectorType;             ///< Type of vector (scan or parallel).
         PinML                Pins;                   ///< Pins used on the vector.
	 PinML                ScanBackgroundPins;     ///< Background vector pins used on the vector (only valid on scan vectors).
	 
   };

    /** @} */
  /** @} */
// CLASS DECLARATION ***********************************************************
    /** @brief %Object used for digital patterns */
    class Pattern : public Object
    {
        public:
    /** @addtogroup PatternAPIs
    @{
    @ingroup ObjectAccess
    */
        /** @defgroup Pattern_CONSTR Pattern Constructors
        @{
        @ingroup PatternAPIs
        @par Description
                
        These are the constructors and destructors for Pattern access
        objects.
        */
            /**
            @par Synopsis
            
            - Pattern myPattern(Name);
            - Pattern myPattern = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create 
                        from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The string initialization constructor and operator equal string
            method are supplied as a convenient way to lookup a Unison object by name.
            These services are functionally the same as the global GetObject() function. If
            the Unison object is not found they will fault, forcing the developer to fix
            the situation.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison object to look up in the form of a StringS structured 
                        variable. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0013 - Object not found.
            - ERR0014 - Object does not match type.
            @par Examples
            @code
Pattern Pat1 = "FuncPattern";
Pat1 = "StressSetup";
            @endcode
            @par See Also
            
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Pattern();
            /** See @ref Pattern() */
            Pattern( const Object & );
            /** See @ref Pattern() */
            Pattern( const Pattern & );
            /** See @ref Pattern() */
            explicit Pattern( const MagicVar & );
            /** See @ref Pattern() */
            Pattern( const StringS & );
            /** See @ref Pattern() */
            Pattern( const char * );
            /** See @ref Pattern() */
            ~Pattern();
    
            /** See @ref Pattern() */
            Pattern & operator= ( const Object & );
            /** See @ref Pattern() */
            Pattern & operator= ( const Pattern & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */
    
            /**
            @par Synopsis
            
            - Pattern myPattern = Pattern::Find (Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from 
                        a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The Find static method is used to look up a Unison Pattern
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Pattern to look up in the form of a StringS 
                        structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Pattern which will be either invalid or a valid 
                        reference to the requested Pattern. If the Name parameter matches 
                        a Unison object of a different type than Pattern\, an invalid 
                        object reference will be returned. }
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
Pattern setup1 = Pattern::Find("FuncSetup");
            @endcode
            @par See Also
            
            - FindObject() function - Look up of an existing object by name.
            */
            static Pattern Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static Pattern Find( const char * );    // finds an object by name
            /** @} */
    
        /** @defgroup Pattern_ACCESS Pattern Environment Access
        @{
        @ingroup PatternAPIs
        @par Description
                
        These APIs allow access to the details of the Pattern.
	
	@note Pattern APIs which Add(), Set(), Delete(), Insert(), or Remove() will result in modifications to the pattern workspace and will be saved if the pattern is saved from the
	OperatorTool.
	
        */
		// Overall pattern methods
            /**
            @par Synopsis
            
            - int myID = myPattern.GetIdentifier()
            
            @par Description
            
            Returns a unique identifier for the pattern
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int identifier for the pattern }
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
int ID = MyPat.GetIdentifier()
            @endcode
            @par See Also
            - GetPatternType() - get the pattern type
            
            */
	    int GetIdentifier() const;
            /**
            @par Synopsis
            
            - PatternTypeS myPatternType = myPattern.GetPatternType()
            
            @par Description
            
            Get the type of the pattern.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Pattern type\, one of #PATTERN_TYPE }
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
PatternTypeS PatternType = MyPat.GetPatternType();
            @endcode
            @par See Also
            - GetIdentifier() - get a unique identifier
            
            */
            PatternTypeS GetPatternType () const;
            /**
            @par Synopsis
            
            - PinML myPatternPins = myPattern.GetPatternPins()
            
            @par Description
            
            Get the overall list of pins used by the pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinML of pins used in Pattern }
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
PinML MyPins = MyPat.GetPatternPins();
            @endcode
            @par See Also
            
            - GetNumberOfVectors() - get number of vectors
            */
            PinML GetPatternPins () const;
            /**
            @par Synopsis
            
            - int myVectorCount = myPattern.GetNumberOfVectors()
            
            @par Description
            
            Get the number vectors in the pattern.
            Returns reference domain information for an MTD configured pattern.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int number of vectors }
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
int NumberOfVectors = MyPat.GetNumberOfVectors();
            @endcode
            @par See Also
            - GetPatternPins() - get the pattern pins
            - GetPatternType() - get the pattern type
            
            */
            int GetNumberOfVectors () const;
            /**
            @par Synopsis
            
            - int myLocation = myPattern.GetLabelLocation(label)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS &label }
                 @cell{ I }
                 @cell{ Label name to look for }
              @endrow
            @endtable
            @par Description
                      
			Find the vector that the specified label is on or
			return negative 1 (-1) if not found.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ label }
                 @cell{ Label name to look for }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int location of vector containing the label }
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
int Location = MyPat.GetLabelLocation(MyLabel);
            @endcode
            @par See Also
            
            - GetLabel() - get label for vector 
            */
	    int GetLabelLocation (const StringS &label) const;
            /** @} */


        /** @defgroup Pattern_VECTOR_ACCESS Pattern Vector Access
        @{
        @ingroup PatternAPIs
        @par Description
                
        These APIs allow access to the details of Pattern vectors.
        */
		// Vector access methods
            /**
            @anchor GetVectorInfo
            @par Synopsis
            
            - PatternVectorInfo myVectorInfo = myPattern.GetVectorInfo(vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ Vector to get info of }
              @endrow
            @endtable
            @par Description
                      
			Returns a struct with all the pattern information
			for the specified vector.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ vector number }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ #PatternVectorInfo struct of info for that vector }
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
int vector = MyPat.GetLabelLocation(MyLabel);
PatternVectorInfo VectorInfo = MyPat.GetVectorInfo(vector);
            @endcode
            @par See Also
            
            - GetAliasData() - get alias data string
            */
            PatternVectorInfo GetVectorInfo (int vector) const;
            /**
            @par Synopsis
            
            - StringS myLabel = myPattern.GetLabel(vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int vector location }
              @endrow
            @endtable
            @par Description
                      
			Returns the label assigned to the specified vector
			or a blank string.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ vector location to get label of }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS label for the vector location }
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
StringS MyLabel = MyPat.GetLabel(vector);
            @endcode
            @par See Also
            
            - GetLabelLocation() - get location for known label
            - GetVectorInfo() - get all data for the vector
            - GetAliasData() - get alias data string
            - GetMicroInstruction() - get microinstruction for the vector
            */
	    StringS GetLabel (int vector) const;
            /**
            @par Synopsis
            
            - StringS myAliases = myPattern.GetAliasData (vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int vector location }
              @endrow
            @endtable
            @par Description
                      
			Returns the vector string for specified vector. The
			string is indexed by the pattern pins by index.  If the
            vector is a scan vector the background vector is returned.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location to get StringS of }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS alias string for specified vector }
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
StringS AliasData = MyPat.GetAliasData(vector);
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            - GetMicroInstruction() - get microinstruction for the vector
            */
	    StringS GetAliasData (int vector) const;
            /**
            @par Synopsis
            
            - StringS myAlias = myPattern.GetAliasData (vector, pins)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ PinML pins }
                 @cell{ I }
                 @cell{ Pins from the Pattern }
              @endrow
            @endtable
            @par Description
                      
			Returns alias characters for the specified vector and
			pins. The return string will be in order of the supplied
			pins parameter. If a pin in the specified pin group is not part of
			the pattern this method will return a blank character in that pin 
            location in the return string.  If the vector is a scan vector, 
            the background vector aliases for that vector will be returned for
            the specified pins.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location to get the vector StringS of }
              @endrow
              @startrow
                 @cell{ pins }
                 @cell{ Pins to get the vector StringS of  }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS alias string for specified vector and pins }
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
StringS AliasData = MyPat.GetAliasData(vector, MyPins);
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            - GetMicroInstruction() - get microinstruction for the vector
            */
	    StringS GetAliasData (int vector, const PinML &pins) const;

            /**
            @par Synopsis
            
            - StringS1D myScanVector = myPattern.GetScanAliasData (vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int vector location }
              @endrow
            @endtable
            @par Description
                      
			Returns the vector string array for the specified scan vector. The
			string array is indexed in the order of the pattern pins. 
            The contents of each string is the array of aliases for the 
            scan chain (index 0 contains ScanBit 1, index 2 ScanBit 2,
			etc.). If the vector is not a scan vector UTL_VOID will be 
            returned.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location to get StringSID.}
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS1D array of scan vectors per pin for specified vector. }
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
StringS1D ScanVectorData = MyPat.GetScanAliasData(vector);
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            - GetMicroInstruction() - get microinstruction for the vector
            */
	    StringS1D GetScanAliasData (int vector) const;
            /**
            @par Synopsis
            
            - StringS1D myScanVector = myPattern.GetScanAliasData (vector, pins)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ PinML pins }
                 @cell{ I }
                 @cell{ Pins from the Pattern }
              @endrow
            @endtable
            @par Description
                      
            Returns an array of StringS objects which contained the scan
            vector aliases. The return array is in the  same order as
            the pins parameter. If the pin is a scan pin, the StringS
            will contain all the aliases  for the scan chain. If the
            pin is not a scan pin  the background alias for that pin
            will be returned. If the vector is not a scan vector
            UTL_VOID will be returned. 

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location to get the scan vector StringS1D. }
              @endrow
              @startrow
                 @cell{ pins }
                 @cell{ Pins to get the scan vector StringS1D. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS1D array of scan vector strings for specified vector and pins. }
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
StringS VectorPinData = MyPat.GetScanAliasData(vector, MyPins);
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            - GetMicroInstruction() - get microinstruction for the vector
            */
	    StringS1D GetScanAliasData (int vector, const PinML &pins) const;

            /**
            @par Synopsis
            
            - int vectorType = myPattern.GetScanChainLength(vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
                      
			Returns the scan chain length for the specified vector.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int Length of the scan chain if the vector is a scan vector. If the vector is not a scan vector 0 will be returned. }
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
int chainLen = MyPat.GetVectorType(MyVector);
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            - GetScanAliasData() - get all data for the vector
            */
	    int GetScanChainLength (int vector) const;


            /**
            @par Synopsis
            
            - StringS myMicrocode = myPattern.GetMicroInstruction(vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
                      
			Returns microinstruction string for specified vector.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS microinstruction for specified vector}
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
StringS uCode = MyPat.GetMicroInstruction(MyVector);
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            - GetAliasData() - get alias data string
            */
	    StringS GetMicroInstruction (int vector) const;

            /**
            @par Synopsis
            
            - PatternVectorTypeS vectorType = myPattern.GetVectorType(vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
                      
			Returns the vector type for the specified vector.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PatternVectorTypeS vector type of the specified vector}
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
PatternVectorTypeS vecType = MyPat.GetVectorType(MyVector);
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            */
	    PatternVectorTypeS GetVectorType (int vector) const;

            /**
            @par Synopsis
            
            - StringS mySubsetPins = myPattern.GetSubsetPinsName(vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
	    Returns the name of the SubsetPins for the specified vector.
            Returns reference domain's information for an MTD configured pattern.
            This API is only valid for pattern supporting SubsetPins.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ vector location to get SubsetPins for }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS name of the SubsetPins }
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
StringS MySubsetPins = MyPat.GetSubsetPinsName(MyVector);
            @endcode
            @par See Also
            - GetUSeqPinsName() - get name of the micro-sequencer pins for the vector (for pattern types supporting USeqPins)
            - GetSubsetPinsNameForDomain() - get name of the subset pins of a vector of the specified domain (for pattern types supporting SubsetPins)
            - GetUSeqPinsNameForDomain() - get name of the micro-sequencer pins of a vector of the specified domain (for pattern types supporting USeqPins)
            - GetVectorInfo() - get all data for the vector
            */
	    StringS GetSubsetPinsName (int vector) const;

            /**
            @par Synopsis
            
            - StringS myUSeqPins = myPattern.GetUSeqPinsName(vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description

       	    Returns the name of the micro-sequencer pins for the specified vector.
            It returns the reference domain information in the case of a multi-time domain configured pattern.
            This API is only valid for USeq type patterns.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ vector location to get micro-sequencer pins for }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS name of the micro-sequencer pins }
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
StringS MyUSeqPins = MyPat.GetUSeqPinsName(MyVector);
            @endcode
            @par See Also
            - GetSubsetPinsName() - get SubsetPins name for the vector (for pattern types supporting SubsetPins)
            - GetSubsetPinsNameForDomain() - get name of the subset pins of a vector of the specified domain (for pattern types supporting SubsetPins)
            - GetUSeqPinsNameForDomain() - get name of the micro-sequencer pins of a vector of the specified domain (for pattern types supporting USeqPins)
            - GetVectorInfo() - get all data for the vector
            */
	    StringS GetUSeqPinsName (int vector) const;

            /**
            @par Synopsis
            
            - StringS myWFTRefName = myPattern.GetWFTRefName(vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
                      
			Returns the WFTRef (timeset name) for the specified
			vector.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS WFTRef (timeset name) for the vector }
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
StringS MyWFTRef = MyPat.GetWFTRefName(MyVector)
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            */
	    StringS GetWFTRefName (int vector) const;

            /**
            @par Synopsis
            
            - PinML myPins = myPattern.GetPins (vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
                      
			Returns the pins assigned
			or empty PinML.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location to get the pins PinML of }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinML object representing the set of pins }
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
PinML MyPins = MyPat.GetPins(vector);
            @endcode
            @par See Also
            
            - GetVectorInfo() - get all data for the vector
            */
        PinML GetPins (int vector);
        PinML GetPins (int vector) const;

            /**
            @par Synopsis
            
            - StringS myAliasMap = myPattern.GetAliasMap()
            
            @par Description
            
			Returns the default AliasMap
			or a blank string.
            Returns reference domain information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS of default AliasMap }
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
StringS MyAliasMap = MyPat.GetAliasMap();
            @endcode
            @par See Also
            
            - GetAliasData() - get alias data string
            */
        StringS GetAliasMap () const;

            /**
            @par Synopsis
            
            - StringS myAliasMap = myPattern.GetAliasMap(pins)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinML pins }
                 @cell{ I }
                 @cell{ Pins from the Pattern }
              @endrow
            @endtable
            @par Description
                      
			Returns the AliasMap assigned to the specified pins
			or a blank string.
            Returns reference domain's information for an MTD configured pattern.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ pins }
                 @cell{ Pins to get the AliasMap StringS  }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS AliasMap for the pins }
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
StringS MyAliasMap = MyPat.GetAliasMap(MyPins);
            @endcode
            @par See Also
            
            - GetAliasMap() - get default AliasMap name
            - GetAliasData() - get alias data string
            */
        StringS GetAliasMap (const PinML &pins) const;
        
            /**
            @par Synopsis
            
            - StringS myComment = myPattern.GetComment (vector)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int vector location }
              @endrow
            @endtable
            @par Description
                      
	    Returns the comment string for the specified vector.
            It will result in an error for an MTD configured pattern,
            use GetCommentForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS comment for specified vector }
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
StringS mComment = MyPat.GetComment(vector);
            @endcode
            @par See Also
            
            - GetAliasData() - get alias data for the vector
            - GetVectorInfo() - get all data for the vector
            - GetMicroInstruction() - get microinstruction for the vector
            */
        StringS GetComment (int vector) const;
            /** @} */

        /** @defgroup Pattern_MOD_ACCESS Pattern Vector Modification
        @{
        @ingroup PatternAPIs
        @par Description
                
        These APIs allow modification of Pattern vectors.
	
	@note Pattern APIs which Add(), Set(), Delete(), Insert(), or Remove() will result in modifications to the pattern workspace and will be saved if the pattern is saved from the
	OperatorTool.
	
        */
		// Vector modification methods
            /**
            @par Synopsis
            
            - bool successful = myPattern.SetAliasData(vector, data)
            - bool successful = myPattern.SetAliasData(vector, pins, data)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ PinML pins }
                 @cell{ I }
                 @cell{ pins to replace alias data on }
              @endrow
              @startrow
                 @cell{ StringS &data }
                 @cell{ I }
                 @cell{ replacement alias data }
              @endrow
            @endtable
            @par Description

            Modifies the specified vector with the specified alias data
            for the specified pin group, or for the whole vector. Will
            return true if the modification was successful.
            It will result in an error for an MTD configured pattern,
            use SetAliasDataForDomain() instead.
	    
	    @note Pattern APIs which Add(), Set(), Delete(), Insert(), or Remove() will result in modifications to the pattern workspace and will be saved if the pattern is saved from the
	OperatorTool.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ pins }
                 @cell{ Optional PinML List of pins to modify the vector for }
              @endrow
              @startrow
                 @cell{ data }
                 @cell{ StringS alias data to use instead of the alias data in pattern file }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
bool success = MyPat.SetAliasData (MyVector, MyData);
            @endcode
            @par See Also
            
            - SetMicroInstruction() - change the vector microinstruction
            - SetWFTRefName() - change the vector WFTRef
            - GetAliasData() - get alias data string
            */
	    bool SetAliasData (int vector, const StringS &data);
        /** See @ref SetAliasData() */
	    bool SetAliasData (int vector, const PinML &pins, const StringS &data);
	    
	    /**
            @par Synopsis
            
            - bool successful = myPattern.SetComment(vector, comment)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ StringS comment }
                 @cell{ I }
                 @cell{ comment to set }
              @endrow
            @endtable
            @par Description

            Modifies the specified vector with the specified comment. Will
            return true if the modification was successful.
            It will result in an error for an MTD configured pattern,
            use SetCommentForDomain() instead.
	    
	    @note Pattern APIs which Add(), Set(), Delete(), Insert(), or Remove() will result in modifications to the pattern workspace and will be saved if the pattern is saved from the
	OperatorTool.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ comment }
                 @cell{ StringS comment to add/use instead of the comment in pattern file }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.SetComment (MyVector, "MyComment");
            @endcode
            @par See Also
            
            - SetAliasData() - change the alias data
            - SetMicroInstruction() - change the vector microinstruction
            - SetWFTRefName() - change the vector WFTRef
            - GetAliasData() - get alias data string
            */
	    bool SetComment (int vector, const StringS &comment);
	    
            /**
            @par Synopsis
            
            - bool successful = myPattern.SetMicroInstruction (vector, instruction);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ StringS instruction }
                 @cell{ I }
                 @cell{ Replacement microinstruction }
              @endrow
            @endtable
            @par Description
                      
			Replaces the microinstruction on the specified
			vector with the specified string. Will return true
			if the modification was successful.
            It will result in an error for an MTD configured pattern,
            use SetMicroInstructionForDomain() instead.
	    
	    @note Pattern APIs which Add(), Set(), Delete(), Insert(), or Remove() will result in modifications to the pattern workspace and will be saved if the pattern is saved from the
	OperatorTool.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement microinstruction }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
bool success = MyPat.SetMicroInstruction (MyVector, MyuCode);
            @endcode
            @par See Also
            
            - SetAliasData() - change the alias data
            - SetWFTRefName() - change the vector WFTRef
            - GetMicroInstruction() - get the microinstruction string 
            */
	    bool SetMicroInstruction (int vector, const StringS &instruction);
            /**
            @par Synopsis
            
            - bool successful = myPattern.SetWFTRefName(vector, wftref)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ StringS wftref }
                 @cell{ I }
                 @cell{ replacement WFTRef string }
              @endrow
            @endtable
            @par Description
                      
			Replaces the WFTRef string on the specified vector
			with the specified WFTRef string. Will return true
			if the modification was successful.
            It will result in an error for an MTD configured pattern,
            use SetWFTRefNameForDomain() instead.
	    
	    @note Pattern APIs which Add(), Set(), Delete(), Insert(), or Remove() will result in modifications to the pattern workspace and will be saved if the pattern is saved from the
	OperatorTool.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ wftref }
                 @cell{ StringS replacement WFTRef to use instead }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
bool success = MyPat.SetWFTRefName (MyVector, MyWFTRef);
            @endcode
            @par See Also
            
            - SetAliasData() - change the alias data
            - SetMicroInstruction() - change the vector microinstruction
            - GetWFTRefName() - get the timeset name for the specified vector 
            */
	    bool SetWFTRefName (int vector, const StringS &wftref);
            /** @} */

            /**
            @par Synopsis
            
            - bool successful = myPattern.DeleteVector (vector);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
            Removes the specified vector, reducing the size of the
            pattern by one vector. It will result in an error for an
            MTD configured pattern, use DeleteVectorForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.DeleteVector (MyVector);
            @endcode
            @par See Also
            
            - InsertVector() - add a new vector
            */
            bool DeleteVector(int vector);

            /**
            @par Synopsis
            
            - bool successful = myPattern.InsertVector (vector);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
            Add a vector at the specified vector location, pushing
            any existing vectors beyond the specified vector out
            by one.  Will return true if the modification was successful.
            It will result in an error for an MTD configured pattern,
            use InsertVectorForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.InsertVector (MyVector);
            @endcode
            @par See Also
            
            - SetAliasData() - change the alias data
            - SetWFTRefName() - change the vector WFTRef
            - GetMicroInstruction() - get the microinstruction string 
            */
            bool InsertVector(int vector);

            /**
            @par Synopsis
            
            - int nlabels = myPattern.GetNumberOfLabels (vector);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
            Returns the number of labels on the specified vector
            location. It will result in an error for an MTD 
            configured pattern, use GetNumberOfLabelsForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ integer number of labels }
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
int nlabels = MyPat.GetNumberOfLabels(MyVector);
for (int labnum = 0; labnum < nlabels; ++labnum) {
}
            @endcode
            @par See Also
            - SetLabel() - change a Label
            - GetLabel() - read a Label
            */
            int GetNumberOfLabels(int vector) const;

            /**
            @par Synopsis
            
            - StringS label = myPattern.GetLabel (vector, index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ label index number }
              @endrow
            @endtable
            @par Description
            Read label at a specified vector location and specified
            label index. The syntax supports mulitiple labels per
            vector. The index must be greater than or equal to zero
            and less than the value returned from GetNumberOfLabels or the
            method will fault. The returned string can be empty.
            It will result in an error for an MTD configured pattern,
            use GetLabelForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int label index  }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS label string }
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
StringS label = MyPat.GetLabel(MyVector, 0);
            @endcode
            @par See Also
            
            - GetNumberOfLabels() - get number of labels on specified vector
            - SetLabel() - change label
            */
            StringS GetLabel(int vector, int index) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetLabel (vector, index, string);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ label index number }
              @endrow
              @startrow
                 @cell{ StringS string }
                 @cell{ I }
                 @cell{ Label string }
              @endrow
            @endtable
            @par Description
            Will change label at specified vector number and
            specified label index. If the label already exists
            in any other vector location, it will be removed
            from there. To add a label make the index
            number equal to the value returned from GetNumberOfLabels.
            An empty label string indicates that label should be
            deleted. Will return true if the modification was 
            successful. It will result in an error for an MTD 
            configured pattern, use SetLabelForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int label index }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ StringS label string }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.SetLabel (MyVector, 0, MyLabel);
            @endcode
            @par See Also
            
            - SetAliasData() - change the alias data
            - SetWFTRefName() - change the vector WFTRef
            - GetMicroInstruction() - get the microinstruction string 
            */
            bool SetLabel(int vector, int index, const StringS& label);

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetSyncRefInstructions(vector, sync_refs)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ StringS sync_refs }
                 @cell{ I }
                 @cell{ Replacement sync reference instructions }
              @endrow
            @endtable
            @par Description
            Replaces the SyncRef instructions for all SyncRef names on 
            the specified vector with the specified string. The instructions
            are in the order returned by sequencing through
            the GetSyncRefName() method. A blank string indicates clear of that
            instruction. Will return true if the modification was successful.
            It will result in an error for an MTD configured pattern,
            use SetSyncRefInstructionsForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ sync_refs }
                 @cell{ StringS Replacement microinstruction }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
bool success = MyPat.SetSyncRefInstructions (MyVector, "T T");
            @endcode
            @par See Also
            - SetSyncRefInstruction() - modify sync ref based on index
            - GetSyncRefInstruction() - get the sync ref instruction string 
            */
            bool SetSyncRefInstructions(int vector, const StringS& sync_refs);

            /**
            @par Synopsis
            
            - StringS sync_refs = myPattern.GetSyncRefInstructions (vector);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
            Reads all SyncRef instructions for the specified vector. The
            instructions will be delimted by commas and can be blank for
            any specific SyncRef name. It will result in an error for an 
            MTD configured pattern, use GetSyncRefInstructionsForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS comma delimited instructions }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
StringS MySyncInstructions = MyPat.GetSyncRefInstructions (MyVector);
            @endcode
            @par See Also
            - GetSyncRefInstruction() - modify sync ref based on index
            - SetSyncRefInstructions() - change sync ref instruction string 
            
            */
            StringS GetSyncRefInstructions(int vector) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.AddSyncRefName (sync_ref_name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS sync_ref_name }
                 @cell{ I }
                 @cell{ Name of new SyncRef }
              @endrow
            @endtable
            @par Description
            Appends a new SyncRef name to the end of the specified list
            of existing SyncRefs. Will return true if the modification 
            was successful. It will result in an error for an MTD 
            configured pattern, use AddSyncRefNameForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ sync_ref_name }
                 @cell{ StringS Name of new SyncRef }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.AddSyncRefName ("TriggerVI");
            @endcode
            @par See Also
            - RemoveSyncRefName() - delete existing SyncRef name
            - GetNumberOfSyncRefs() - return the number of existing SyncRefs
            
            */
            bool AddSyncRefName(const StringS& sync_name);

            /**
            @par Synopsis
            
            - bool successful = myPattern.RemoveSyncRefName (sync_ref_name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS sync_ref_name }
                 @cell{ I }
                 @cell{ Replacement SyncRef name to remove }
              @endrow
            @endtable
            @par Description
            Removes specified SyncRef name. Will also delete all instructions
            for the specified SyncRef name so caution should be used. Will return 
            true if the modification was successful. It will result in an error 
            for an MTD configured pattern, use RemoveSyncRefName() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ sync_ref_name }
                 @cell{ StringS SyncRef name to remove }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.RemoveSyncRefName ("TriggerVI");
            @endcode
            @par See Also
            - AddSyncRefName() - add new SyncRef name
            - GetNumberOfSyncRefs() - return the number of existing SyncRefs
            
            */
            bool RemoveSyncRefName(const StringS& sync_name);

            /**
            @par Synopsis
            
            - int my_index = myPattern.GetSyncRefIndex (sync_ref_name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS sync_ref_name }
                 @cell{ I }
                 @cell{ SyncRef name to find }
              @endrow
            @endtable
            @par Description
            Will return index of specified SyncRef name or will return
            negative one (-1) if the name is not found.
            It will result in an error for an MTD configured pattern,
            use GetSyncRefIndexForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement microinstruction }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool myindex = MyPat.GetSyncRefIndex ("TriggerVI");
            @endcode
            @par See Also
            - AddSyncRefName() - add new SyncRef name
            - RemoveSyncRefName() - remove existing SyncRef name
            - GetNumberOfSyncRefs() - return the number of existing SyncRefs
            
            */
            int GetSyncRefIndex(const StringS& sync_name) const;

            /**
            @par Synopsis
            
            - int num_sync_refs = myPattern.GetNumberOfSyncRefs ();
            
            @par Description
            Returns the number of SyncRef names that are defined for
            the Pattern object. It will result in an error for an MTD 
            configured pattern, use GetNumberOfSyncRefsForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int number of SyncRefs }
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
int num_sync_refs = MyPat.GetNumberOfSyncRefs();
            @endcode
            @par See Also
            - GetSyncRefIndex() - get index for specified SyncRef
            */
            int GetNumberOfSyncRefs() const;

            /**
            @par Synopsis
            
            - StringS sync_ref_name = myPattern.GetSyncRefName (index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into SyncRef array }
              @endrow
            @par Description
            Returns the SyncRef name at the specified index into the
            array of SyncRef names. The method will fault if the index
            is less than zero or equal to or greater than the value
            returned from GetNumberOfSyncRefs(). It will result in an error 
            for an MTD configured pattern, use GetSyncRefNameForDomain() 
            instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index into SyncRef array }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS SyncRef name }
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
StringS sync_ref_name = MyPat.GetSyncRefName (my_index);
            @endcode
            @par See Also
            - GetSyncRefIndex() - get index for specified SyncRef
            
            */
            StringS GetSyncRefName(int index) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetSyncRefInstruction (vector, index, instruction);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index of SyncRef }
              @endrow
              @startrow
                 @cell{ StringS instruction }
                 @cell{ I }
                 @cell{ Replacement instruction }
              @endrow
            @endtable
            @par Description
            Replaces the SyncRef instruction on the specified
            vector and specified SyncRef index ith the specified 
            string. Will return true if the modification was successful.
            It will result in an error for an MTD configured pattern,
            use SetSyncRefInstructionForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index into SyncRef array }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement instruction }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
bool success = MyPat.SetSyncRefInstruction (MyVector, MyIndex, "T");
            @endcode
            @par See Also
            - GetSyncRefInstruction() - read SyncRef instruction
            - GetSyncRefIndex() - get index for specified SyncRef
            - GetNumberOfSyncRefs() - return the number of existing SyncRefs

            */
            bool SetSyncRefInstruction(int vector, int index, const StringS& value);

            /**
            @par Synopsis
            
            - StringS instruction = myPattern.GetSyncRefInstruction (vector, index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index of SyncRef }
              @endrow
            @endtable
            @par Description
            Returns SyncRef instruction at specified vector and
            specified index into SyncRef array. If no instruction
            is programmed at this location a blank string will be
            returned. It will result in an error for an MTD configured 
            pattern, use GetSyncRefInstructionForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index into SyncRef array }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS SyncRef instruction}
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
int MyVector = MyPat.GetLabelLocation("EditMe");
Strings sync_ref_instr = MyPat.GetSyncRefInstruction (MyVector, MyIndex);
            @endcode
            @par See Also
            - SetSyncRefInstruction() - change SyncRef instruction
            - GetSyncRefIndex() - get index for specified SyncRef
            - GetNumberOfSyncRefs() - return the number of existing SyncRefs
            
            */
            StringS GetSyncRefInstruction(int vector, int index) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetDefaultVector (data);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS data }
                 @cell{ I }
                 @cell{ Replacement vector alias string }
              @endrow
            @endtable
            @par Description
            Replaces the Default Vector alias string for the Pattern.
            The number of alias characters in the string must match the
            number of pins in the PinList definition for the pattern.
            Will return true if the modification was successful.
            It will result in an error for an MTD configured pattern,
            use SetDefaultVectorForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ data }
                 @cell{ StringS Replacement vector string }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.SetDefaultVector (alias_string);
            @endcode
            @par See Also
            - GetDefaultVector() - get Default Vector alias information
            - GetPins() - get PinList pins of pattern

            */
            bool SetDefaultVector(const StringS& vector_string);

            /**
            @par Synopsis
            
            - StringS vector_string = myPattern.GetDefaultVector ();
            
            @par Description
            Reads the Default vector assigned to the pattern. The string
            will represent the number and order of the PinList definition
            of the pattern.
            It will result in an error for an MTD configured pattern,
            use GetDefaultVectorForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS array of alias characters }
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
StringS vector_string = MyPat.GetDefaultVector();
            @endcode
            @par See Also
            - SetDefaultVector() - change Default Vector alias information
            - GetPins() - get PinList pins of pattern
            
            */
            StringS GetDefaultVector() const;

            /**
            @par Synopsis
            
            - StringS pin_refs = myPattern.GetPinRefInstructions (vector);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
            @endtable
            @par Description
            Will return the pin reference instructions for the specified
            vector. The instructions will be comma delimited and in the
            order of the array returned from GetPinRefName().
            It will result in an error for an MTD configured pattern,
            use GetPinRefNameForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS comma delimited string of pin references }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
Strings pin_refs = MyPat.GetPinRefInstructions (MyVector);
            @endcode
            @par See Also
            - SetPinRefInstructions() - change all pin reference instructions
            - GetPinRefInstruction() - get pin reference instruction by index
            - SetPinRefInstruction() - change pin reference instruction by index
            
            */
            StringS GetPinRefInstructions(int vector) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetPinRefInstructions (vector, instruction);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ StringS instruction }
                 @cell{ I }
                 @cell{ Replacement pin ref instructions }
              @endrow
            @endtable
            @par Description
            Replaces all the microinstruction on the specified vector
            with the specified string. The instructions are comma 
            delimited and in the order of the array returned from 
            GetPinRefName(). It will result in an error for an MTD 
            configured pattern, use SetPinRefInstructionsForDomain() 
            instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement instructions }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
bool success = MyPat.SetPinRefInstructions(MyVector, pin_refs);
            @endcode
            @par See Also
            - GetPinRefInstructions() - get all pin reference instructions
            - SetPinRefInstruction() - change pin reference instruction by index
            - GetPinRefInstruction() - get pin reference instruction by index
            
            */
            bool SetPinRefInstructions(int vector, const StringS& pin_refs);

            /**
            @par Synopsis
            
            - int index = myPattern.AddPinRefName (type, ref_name, pins);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinRefTypeS type }
                 @cell{ I }
                 @cell{ Pin reference type }
              @endrow
              @startrow
                 @cell{ StringS ref_name }
                 @cell{ I }
                 @cell{ Name of reference }
              @endrow
              @startrow
                 @cell{ PinML pins }
                 @cell{ I }
                 @cell{ Pins of reference }
              @endrow
            @endtable
            @par Description
            Add a new Pin Reference to the end of the Pin
            Reference array. If the operation is successful the
            index in the array will be returned. Otherwise a
            negative one (-1) will be returned.
            It will result in an error for an MTD configured pattern,
            use AddPinRefNameForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ type }
                 @cell{ PinRefTypeS type\, one of #PIN_REF_TYPE }
              @endrow
              @startrow
                 @cell{ ref_name }
                 @cell{ StringS name of new reference }
              @endrow
              @startrow
                 @cell{ pins }
                 @cell{ PinML pins of new reference }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int index into array of Pin References }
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
int index = MyPat.AddPinRefName (PIN_REF_CAPTURE, "my_capture1", capture_pins);
            @endcode
            @par See Also
            - RemovePinRefName() - delete a pin reference

            */
            int AddPinRefName(const PinRefTypeS& type, const StringS& ref_name, const PinML& pins);

            /**
            @par Synopsis
            
            - bool successful = myPattern.RemovePinRefName (ref_name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS ref_name }
                 @cell{ I }
                 @cell{ Name of reference }
              @endrow
            @endtable
            @par Description
            Removes an existing Pin Reference name from the array of
            Pin References. This will delete all the instructions for
            the pin reference.  Will return true if the modification 
            was successful. It will result in an error for an MTD configured 
            pattern, use RemovePinRefNameForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ref_name }
                 @cell{ StringS name of new reference }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.RemovePinRefName ("my_capture1");
            @endcode
            @par See Also
            - AddPinRefName() - create a new Pin Reference name

            */
            bool RemovePinRefName(const StringS& ref_name);

            /**
            @par Synopsis
            
            - int index = myPattern.GetPinRefIndex (ref_name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS ref_name }
                 @cell{ I }
                 @cell{ Name of reference }
              @endrow
            @endtable
            @par Description
            Returns the index into the Pin Reference array for the
            specified reference name. If not found a negative one (-1)
            will be returned. It will result in an error for an MTD configured 
            pattern, use GetPinRefIndexForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ref_name }
                 @cell{ StringS name of reference }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int index into array of Pin References }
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
int index = MyPat.GetPinRefIndex ("my_capture1");
            @endcode
            @par See Also
            - GetNumberOfPinRefs() - get the number of references in the Pin Reference array
            - SetPinRefInstruction() - change pin reference instruction by index
            - GetPinRefInstruction() - get pin reference instruction by index
            */
            int GetPinRefIndex(const StringS& ref_name) const;

            /**
            @par Synopsis
            
            - int num_refs = myPattern.GetNumberOfPinRefs ();
            
            @par Description
            Returns the number of Pin References in the array of
            Pin References for this pattern. It will result in an 
            error for an MTD configured pattern, use 
            GetNumberOfPinRefsForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int number of Pin References }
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
int num_refs = MyPat.GetNumberOfPinRefs();
            @endcode
            @par See Also
            - GetPinRefIndex() - find Pin Reference index by name
            - SetPinRefInstruction() - change pin reference instruction by index
            - GetPinRefInstruction() - get pin reference instruction by index
            
            */
            int GetNumberOfPinRefs() const;

            /**
            @par Synopsis
            
            - PinRefTypeS type = myPattern.GetPinRefType (index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
            @endtable
            @par Description
            Returns the type of the Pin Reference at the specified
            index. It will result in an error for an MTD configured 
            pattern, use GetPinRefTypeForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinRefTypeS type\, one of #PIN_REF_TYPE }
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
int num_refs = MyPat.GetNumberOfPinRefs();
for (int pref = 0; pref < num_refs; ++pref) {
    PinRefTypeS type = MyPat.GetPinRefType (pref);
    StringS ref_name = MyPat.GetPinRefName (pref);
    PinML pins = MyPat.GetPinRefPins (pref);
}
            @endcode
            @par See Also
            - GetPinRefIndex() - find Pin Reference index by name
            - SetPinRefInstruction() - change pin reference instruction by index
            - GetPinRefInstruction() - get pin reference instruction by index
            
            */
            PinRefTypeS GetPinRefType(int index) const;

            /**
            @par Synopsis
            
            - StringS ref_name = myPattern.GetPinRefName (index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
            @endtable
            @par Description
            Returns the name of the Pin Reference at the specified
            index. It will result in an error for an MTD configured 
            pattern, use GetPinRefNameForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS name of Pin Reference }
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
int num_refs = MyPat.GetNumberOfPinRefs();
for (int pref = 0; pref < num_refs; ++pref) {
    PinRefTypeS type = MyPat.GetPinRefType (pref);
    StringS ref_name = MyPat.GetPinRefName (pref);
    PinML pins = MyPat.GetPinRefPins (pref);
}
            @endcode
            @par See Also
            - GetPinRefIndex() - find Pin Reference index by name
            - SetPinRefInstruction() - change pin reference instruction by index
            - GetPinRefInstruction() - get pin reference instruction by index

            */
            StringS GetPinRefName(int index) const;

            /**
            @par Synopsis
            
            - PinML pins = myPattern.GetPinRefPins (index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
            @endtable
            @par Description
            Returns the pins of the Pin Reference at the specified
            index. It will result in an error for an MTD configured 
            pattern, use GetPinRefPinsForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinML pins of Pin Reference }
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
int num_refs = MyPat.GetNumberOfPinRefs();
for (int pref = 0; pref < num_refs; ++pref) {
    PinRefTypeS type = MyPat.GetPinRefType (pref);
    StringS ref_name = MyPat.GetPinRefName (pref);
    PinML pins = MyPat.GetPinRefPins (pref);
}
            @endcode
            @par See Also
            - GetPinRefIndex() - find Pin Reference index by name
            - SetPinRefInstruction() - change pin reference instruction by index
            - GetPinRefInstruction() - get pin reference instruction by index

            */
            PinML GetPinRefPins(int index) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetPinRefInstruction (vector, index, instruction);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
              @startrow
                 @cell{ StringS instruction }
                 @cell{ I }
                 @cell{ Replacement Pin Reference instruction }
              @endrow
            @endtable
            @par Description
            Replaces the Pin Reference instruction on the specified
            vector and specified index into the Pin Reference array 
            with the specified string. Will return true if the modification 
            was successful. It will result in an error for an MTD configured 
            pattern, use SetPinRefInstructionForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement Pin Reference instruction }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
bool success = MyPat.SetPinRefInstruction (MyVector, pref, MyInst);
            @endcode
            @par See Also
            - GetPinRefIndex() - find Pin Reference index by name
            - GetNumberOfPinRefs() - get the number of Pin References
            - GetPinRefInstruction() - get pin reference instruction by index

            */
            bool SetPinRefInstruction(int vector, int index, const StringS &instruction);

            /**
            @par Synopsis
            
            - StringS instruction = myPattern.GetPinRefInstruction (vector, index, instruction);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
            @endtable
            @par Description
            Returns the pin reference instruction on the specified
            vector and specified index into the Pin Reference array.
            If there is no instruction the returned string will be
            empty. It will result in an error for an MTD configured 
            pattern, use GetPinRefInstructionForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS Replacement microinstruction }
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
int MyVector = MyPat.GetLabelLocation("EditMe");
StringS instruction = MyPat.GetPinRefInstruction (MyVector, index);
            @endcode
            @par See Also
            - GetPinRefIndex() - find Pin Reference index by name
            - GetNumberOfPinRefs() - get the number of Pin References
            - SetPinRefInstruction() - change pin reference instruction by index
            
            */
            StringS GetPinRefInstruction(int vector, int index) const;

            /**
            @par Synopsis
            
            - StringS alias_string = myPattern.GetDefBackgroundAliasData ();
            
            @par Description
            Returns the alias string for the default background vector
            specified for the pattern. If a default background vector
            is not specified for the pattern it will return an empty
            string. It will result in an error for an MTD configured 
            pattern, use GetDefBackgroundAliasDataForDomain() instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS alias string }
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
StringS alias_string = MyPat.GetDefBackgroundAliasData ();
            @endcode
            @par See Also
            - SetDefBackgroundAliasData() - change the Default Background alias information
            - GetDefaultVector() - get the Default Vector alias information
            - SetDefaultVector() - change the Default Vector alias information

            */
            StringS GetDefBackgroundAliasData() const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetDefBackgroundAliasData (alias_string);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS alias_string }
                 @cell{ I }
                 @cell{ Replacement alias information }
              @endrow
            @endtable
            @par Description
            Replaces the alias information for the Default Background
            vector. The specified string must match the PinList pins with
            any data ratio multipication. It will result in an error for 
            an MTD configured pattern, use SetDefBackgroundAliasDataForDomain() 
            instead.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ alias_string }
                 @cell{ StringS Replacement alias information }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.SetDefBackgroundAliasData (MyData);
            @endcode
            @par See Also
            - GetDefBackgroundAliasData() - get the Default Background alias information
            - GetDefaultVector() - get the Default Vector alias information
            - SetDefaultVector() - change the Default Vector alias information
            
            */
            bool SetDefBackgroundAliasData(const StringS& vector_string);

        /** @defgroup Pattern_MTD Pattern MTD APIs
        @{
        @ingroup PatternAPIs
        @par Description
                
        These APIs support the details of MTD (Multi-Time Domain) Patterns.
        For more information about MTD patterns, see
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Programming&topic=section_MTDPattern">Multi-Time Domain Patterns</a>.
	
        @note Pattern APIs which Add(), Set(), Delete(), Insert(), or Remove() will result in modifications to the pattern workspace and will be saved if the pattern is saved from the
	OperatorTool.
	
        */
            /**
            @par Synopsis
            
            - int myRatio = myPattern.GetPeriodRatio()
            
            @par Description
            
            Returns the period ratio when the Pattern object uses
            the MTD (Multi-Time Domain) feature. Returns zero if the Pattern is invalid.
            Returns one if the Pattern is not using the MTD feature.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int period ratio of the pattern }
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
            int ratio = MyPat.GetPeriodRatio()
            @endcode
            @par See Also
            - GetDataRatio() - get the DataRatio for the domain
            - GetDomainRatio() - get the DomainRatio for the domain
            */
            int GetPeriodRatio() const;

            /**
            @par Synopsis
            
            - int myDomainCount = myPattern.GetNumberOfDomains()
            
            @par Description
            
            Returns the number of the MTD (Multi-Time Domain) domains specified
            in the Pattern object. Returns zero if the Pattern is invalid.
            Returns one if the Pattern is not using the MTD feature.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int number of domains }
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
            int numDomains = MyPat.GetNumberOfDomains()
            @endcode
            @par See Also
            - GetDomainName() - get the name of a domain by index
            - GetNumberOfDataRatios() - number of DataRatios for the domain
            */
            int GetNumberOfDomains() const;

            /**
            @par Synopsis
            
            - StringS myDomain = myPattern.GetDomainName(domainIndex)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int domainIndex }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDomains() method }
              @endrow
            @endtable
            @par Description
                      
            Returns the user specified name of the Domain specified by the domain index.
            Returns UTL_VOID if the Pattern or argument is invalid.
            Returns an empty string if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainIndex }
                 @cell{ the index of the Domain in the Pattern }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string Domain name }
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
            const StringS name = MyPat.GetDomainName(domainIndex);
            @endcode
            @par See Also
            - GetNumberOfDomains() - get number of domains
            */
            const StringS GetDomainName(int domainIndex) const;

            /**
            @par Synopsis
            
            - int myRatio = myPattern.GetDomainRatio(domainIndex)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int domainIndex }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDomains() method }
              @endrow
            @endtable
            @par Description
                      
            Returns the user specified ratio of the Domain specified by the domain index.
            Returns zero if the Pattern or argument is invalid.
            Returns one if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainIndex }
                 @cell{ the index of the Domain in the Pattern }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int Domain ratio }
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
            int ratio = MyPat.GetDomainRatio(domainIndex);
            @endcode
            @par See Also
            - GetNumberOfDomains() - get number of domains
            */
            int GetDomainRatio(int domainIndex) const;

            /**
            @par Synopsis
            
            - int myRatioCount = myPattern.GetNumberOfDataRatios(domainIndex)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int domainIndex }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDomains() method }
              @endrow
            @endtable
            @par Description
                      
            Returns the number of DataRatio values defined on the specified domain index.
            Returns zero if the Pattern or argument is invalid.
            Returns one if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainIndex }
                 @cell{ the index of the Domain in the Pattern }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int number of DataRatios of the domain }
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
            int numDataRatios = MyPat.GetNumberOfDataRatios(domainIndex);
            @endcode
            @par See Also
            - GetNumberOfDomains() - get number of domains
            */
            int GetNumberOfDataRatios(int domainIndex) const;

            /**
            @par Synopsis
            
            - int myRatio = myPattern.GetDataRatio(domainIndex, dataRatioIndex)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int domainIndex }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDomains() method }
              @endrow
              @startrow
                 @cell{ int dataRatioIndex }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDataRatios() method }
              @endrow
            @endtable
            @par Description
                      
            Returns the DataRatio value defined on the specified domain index and data ratio index.
            Returns zero if the Pattern or argument is invalid.
            Returns one if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainIndex }
                 @cell{ the index of the Domain in the Pattern }
              @endrow
              @startrow
                 @cell{ dataRatioIndex }
                 @cell{ the index of the DataRatio of the Domain }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int DataRatio value }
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
            int dataRatio = MyPat.GetDataRatio(domainIndex, dataRatioIndex);
            @endcode
            @par See Also
            - GetNumberOfDomains() - get number of domains
            - GetNumberOfDataRatios() - get number of DataRatios of the domain
            */
            int GetDataRatio(int domainIndex, int dataRatioIndex) const;

            /**
            @par Synopsis
            
            - int myVectorCount = myPattern.GetNumberOfVectorsForDomain(domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int domainName }
                 @cell{ I }
                 @cell{ string the name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the number of vectors specified by the domain name.
            Returns zero if the Pattern or argument is invalid.
            Returns the same value as the GetNumberOfVectors() method
            if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int number of vectors of the domain }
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
            int numVectors = MyPat.GetNumberOfVectorsForDomain(domainName);
            @endcode
            @par See Also
            - GetNumberOfVectors() - get number of vectors
            */
            int GetNumberOfVectorsForDomain(const StringS &domainName) const;

            /**
            @par Synopsis
            
            - int myLabel = myPattern.GetLabelLocationForDomain(label, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const StringS &label }
                 @cell{ I }
                 @cell{ string name of a pattern label }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the vector offset of the label in the domain specified by the domain name.
            Returns -1 if the Pattern or argument is invalid.
            Returns the same value as the GetLabelLocation() method
            if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ label }
                 @cell{ pattern lable name }
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int vector offset of the label }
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
            int loc = MyPat.GetLabelLocationForDomain(label, domainName);
            @endcode
            @par See Also
            - GetLabelLocation() - get vector offset of label
            */
            int GetLabelLocationForDomain(const StringS &label, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - PatternVectorInfo myInfo = myPattern.GetVectorInfoForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns a struct with all the pattern information for the specified vector
            of the specified domain name. Returns the same data as the GetVectorInfo() method
            if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ #PatternVectorInfo struct of info for that vector }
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
            PatternVectorInfo info = MyPat.GetVectorInfoForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetVectorInfo() - get vector information
            */
            PatternVectorInfo GetVectorInfoForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS myLabel = myPattern.GetLabelForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the label assigned to the specified vector of the specified domain.
            Returns the same value as the GetLabel() method if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string label for the vector location }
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
            StringS label = MyPat.GetLabelForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetLabel() - get vector label
            */
            StringS GetLabelForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS myAliases = myPattern.GetAliasDataForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the alias string for the specified vector of the specified domain.
            Returns the same value as the GetAliasData() method
            if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string alias string for the vector location }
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
            StringS aliasData = MyPat.GetAliasDataForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetAliasData() - get alias data of a vector
            */
            StringS GetAliasDataForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS myAlias = myPattern.GetAliasDataForDomain(vector, pins, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const PinML &pins }
                 @cell{ I }
                 @cell{ pins of a domain }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the alias string for the specified vector and pins of the specified domain.
            If any of the specified pins do not resolve to the specified domain, 
            it will result in an error. Returns the same value as the GetAliasData() method
            if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ pins }
                 @cell{ pins of a domain }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string alias string for the vector location of the pins }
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
            StringS aliasData = MyPat.GetAliasDataForDomain(vector, pins, domainName);
            @endcode
            @par See Also
            - GetAliasData() - get alias data of a vector
            */
            StringS GetAliasDataForDomain(int vector, const PinML &pins, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS myMicrocode = myPattern.GetMicroInstructionForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the microinstruction string for the specified vector of the specified domain.
            Returns the same value as the GetMicroInstruction() method
            if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string microinstruction for the vector location }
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
            StringS instr = MyPat.GetMicroInstructionForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetMicroInstruction() - get microinstruction of a vector
            */
            StringS GetMicroInstructionForDomain(int vector, const StringS &domainName) const;


            /**
            @par Synopsis
            
            - StringS mySubsetPins = myPattern.GetSubsetPinsNameForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Returns the name of the subset pins for the specified vector of the specified domain.
            Returns the same value as the GetSubsetPinsName() method if the Pattern is not using the MTD feature.
            This API is only valid for pattern supporting SubsetPins.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string name of the subset pins for the vector location }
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
            StringS pinsName = MyPat.GetSubsetPinsNameForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetSubsetPinsName() - get name of the subset pins of a vector
            */
            StringS GetSubsetPinsNameForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS myUSeqPins = myPattern.GetUSeqPinsNameForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description

            Returns the name of the micro-sequencer pins for the specified vector of the specified domain.
            It returns the same value as the GetUSeqPinsName() method if the Pattern is not using the multi-time domain feature.
            This API is only valid for USeq type patterns.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string name of the micro-sequencer pins for the vector location }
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
            StringS MyUSeqPins = MyPat.GetUSeqPinsNameForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetSubsetPinsName() - get name of the subset pins of a vector (for pattern types supporting SubsetPins)
            - GetSubsetPinsNameForDomain() - get name of the subset pins of a vector of the specified domain (for pattern types supporting SubsetPins)
            - GetUSeqPinsName() - get name of the micro-sequencer pins of a vector (for pattern types supporting USeqPins)
            */
            StringS GetUSeqPinsNameForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS myWFTRef = myPattern.GetWFTRefNameForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the WFTRef name for the specified vector of the specified domain.
            Returns the same value as the GetWFTRefName() method if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string WFTRef name for the vector location }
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
            StringS wftref = MyPat.GetWFTRefNameForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetWFTRefName() - get WFTRef name of a vector
            */
            StringS GetWFTRefNameForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetAliasDataForDomain(vector, data, domainName)
            - bool successful = myPattern.SetAliasDataForDomain(vector, pins, data, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const PinML &pins }
                 @cell{ I }
                 @cell{ pins to replace alias data on }
              @endrow
              @startrow
                 @cell{ const StringS &data }
                 @cell{ I }
                 @cell{ string replacement alias data }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Modifies the specified vector with the specified alias data for the specified pin group,
            or for the whole vector. Return true if the modification was successful.
            Same action as the SetAliasData() method if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ pins }
                 @cell{ Optional PinML List of pins to modify the vector for }
              @endrow
              @startrow
                 @cell{ data }
                 @cell{ alias data to set }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
            bool ret = MyPat.SetAliasDataForDomain(vector, data, domainName);
            @endcode
            @par See Also
            - SetAliasData() - change the alias data
            */
            bool SetAliasDataForDomain(int vector, const StringS &data, const StringS &domainName);

            /** See @ref SetAliasDataForDomain() */
            bool SetAliasDataForDomain(int vector, const PinML &pins, const StringS &data, const StringS &domainName);

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetCommentForDomain(vector, comment, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &comment }
                 @cell{ I }
                 @cell{ replacement comment }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Modifies the specified vector with the specified comment. Return true if the modification was successful.
            Same action as the SetComment() method if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ comment }
                 @cell{ comment to set }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
            bool ret = MyPat.SetCommentForDomain(vector, data, domainName);
            @endcode
            @par See Also
            - SetComment() - change the comment for the vector
            */
            bool SetCommentForDomain(int vector, const StringS &data, const StringS &domainName);
       
            /**
            @par Synopsis
            
            - StringS myComment = myPattern.GetCommentForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the comment for the specified vector of the specified domain.
            Returns the same value as the GetComment() method
            if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ comment for the vector location }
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
            StringS instr = MyPat.GetCommentForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetComment() - get comment of a vector
            */
        StringS GetCommentForDomain (int vector, const StringS &domainName) const;
            
            /**
            @par Synopsis
            
            - bool successful = myPattern.SetMicroInstructionForDomain(vector, instruction, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &instruction }
                 @cell{ I }
                 @cell{ string replacement microinstruction }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Replaces the microinstruction on the specified vector of the specified domain
            with the specified string. Will return true if the modification was successful.
            Same action as the SetMicroInstruction() method if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ microinstruction to set }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
            bool ret = MyPat.SetMicroInstructionForDomain(vector, instruction, domainName);
            @endcode
            @par See Also
            - SetMicroInstruction() - change the vector microinstruction
            */
            bool SetMicroInstructionForDomain(int vector, const StringS &instruction, const StringS &domainName);

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetWFTRefNameForDomain(vector, wftref, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &wftref }
                 @cell{ I }
                 @cell{ string replacement WFTRef name }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Replaces the WFTRef string on the specified vector of the specified domain
            with the specified WFTRef string. Returns true if the modification was successful.
            Same action as the SetWFTRefName() method if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ wftref }
                 @cell{ WFTRef name to set }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
            bool ret = MyPat.SetWFTRefNameForDomain(vector, wftref, domainName);
            @endcode
            @par See Also
            - SetWFTRefName() - change the vector WFTRef
            */
            bool SetWFTRefNameForDomain(int vector, const StringS &wftref, const StringS &domainName);

            /**
            @par Synopsis
            
            - StringS myAliasMap = myPattern.GetAliasMapForDomain(domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int domainName }
                 @cell{ I }
                 @cell{ string the name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the default AliasMap of the specified domain or a empty string.
            Returns the same value as the GetAliasMap() method
            if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string default AliasMap name }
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
            StringS aliasMap = MyPat.GetAliasMapForDomain(domainName);
            @endcode
            @par See Also
            - GetAliasMap() - get default AliasMap name
            */
            StringS GetAliasMapForDomain(const StringS &domainName) const;

            /**
            @par Synopsis
            
            - PinML myPins = myPattern.GetPinsForDomain(vector, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ int value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVectorsForDomain() method }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
                      
            Returns the pins assigned for the specified vector of the specified domain.
            Returns the same value as the GetPins() method if the Pattern is not using the MTD feature.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ Vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ string pins for the vector location }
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
            StringS wftref = MyPat.GetPinsForDomain(vector, domainName);
            @endcode
            @par See Also
            - GetPins() - get pins of a vector
            */
            PinML GetPinsForDomain(int vector, const StringS &domainName) const;
        
            /**
            @par Synopsis
            
            - bool successful = myPattern.DeleteVectorForDomain (vector, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Removes the specified vector, reducing the size of the
            pattern by one vector. Returns the same value as the 
            DeleteVector() method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.DeleteVectorForDomain (MyVector, domainName);
            @endcode
            @par See Also
            
            - InsertVectorForDomain() - add a new vector
            */
            bool DeleteVectorForDomain(int vector, const StringS &domainName);

            /**
            @par Synopsis
            
            - bool successful = myPattern.InsertVectorForDomain (vector, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Add a vector at the specified vector location, pushing
            any existing vectors beyond the specified vector out
            by one.  Will return true if the modification was successful.
            Returns the same value as the InsertVector() method if the 
            Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.InsertVectorForDomain (MyVector, domainName);
            @endcode
            @par See Also
            
            - SetAliasDataForDomain() - change the alias data
            - SetWFTRefNameForDomain() - change the vector WFTRef
            - GetMicroInstructionForDomain() - get the microinstruction string 

            */
            bool InsertVectorForDomain(int vector, const StringS &domainName);

            /**
            @par Synopsis
            
            - int nlabels = myPattern.GetNumberOfLabelsForDomain (vector, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Returns the number of labels on the specified vector
            location. Returns the same value as the GetNumberOfLabels() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ integer number of labels }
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
int nlabels = MyPat.GetNumberOfLabelsForDomain(MyVector, domainName);
for (int labnum = 0; labnum < nlabels; ++labnum) {
}
            @endcode
            @par See Also
            - SetLabelForDomain() - change a Label
            - GetLabelForDomain() - read a Label
            */
            int GetNumberOfLabelsForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS label = myPattern.GetLabelForDomain (vector, index, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ label index number }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Read label at a specified vector location and specified
            label index. The syntax supports mulitiple labels per
            vector. The index must be greater than or equal to zero
            and less than the value returned from GetNumberOfLabels or the
            method will fault. Returns the same value as the GetLabel() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int label index  }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS label string }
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
StringS label = MyPat.GetLabelForDomain(MyVector, 0, domainName);
            @endcode
            @par See Also
            
            - GetNumberOfLabelsForDomain() - get number of labels on specified vector
            - SetLabelForDomain() - change label
            */
            StringS GetLabelForDomain(int vector, int index, const StringS &domainName) const; 

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetLabelForDomain (vector, index, string, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ label index number }
              @endrow
              @startrow
                 @cell{ StringS string }
                 @cell{ I }
                 @cell{ Label string }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Will change label at specified vector number and
            specified label index. If the label already exists
            in any other vector location, it will be removed
            from there. To add a label make the index
            number equal to the value returned from GetNumberOfLabels.
            An empty label string indicates that label should be
            deleted. Will return true if the modification was 
            successful. Returns the same value as the SetLabel() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int label index }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ StringS label string }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.SetLabelForDomain (MyVector, 0, MyLabel, domainName);
            @endcode
            @par See Also
            
            - SetAliasDataForDomain() - change the alias data
            - SetWFTRefNameForDomain() - change the vector WFTRef
            - GetMicroInstructionForDomain() - get the microinstruction string 
            */
            bool SetLabelForDomain(int vector, int index, const StringS& label, const StringS &domainName);

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetSyncRefInstructionsForDomain(vector, sync_refs, domainName)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ StringS sync_refs }
                 @cell{ I }
                 @cell{ Replacement sync reference instructions }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Replaces the SyncRef instructions for all SyncRef names on 
            the specified vector with the specified string. The instructions
            are and in the order returned by sequencing through
            the GetSyncRefName() method. A blank string indicates clear of that
            instruction. Will return true if the modification was successful.
            Returns the same value as the SetSyncRefInstructions() method if 
            the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ sync_refs }
                 @cell{ StringS Replacement microinstruction }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocationForDomain("EditMe", domainName);
bool success = MyPat.SetSyncRefInstructionsForDomain (MyVector, "TT T",, domainName);
            @endcode
            @par See Also
            - SetSyncRefInstructionForDomain() - modify sync ref based on index
            - GetSyncRefInstructionForDomain() - get the sync ref instruction string 
            */
            bool SetSyncRefInstructionsForDomain(int vector, const StringS& sync_refs, const StringS &domainName);

            /**
            @par Synopsis
            
            - StringS sync_refs = myPattern.GetSyncRefInstructions (vector, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Reads all SyncRef instructions for the specified vector. The
            instructions will be delimted by commas and can be blank for
            any specific SyncRef name. Returns the same value as the 
            GetSyncRefInstructions() method if the Pattern is not using 
            the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS comma delimited instructions }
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
int MyVector = MyPat.GetLabelLocationForDomain("EditMe", domainName);
StringS MySyncInstructions = MyPat.GetSyncRefInstructionsForDomain (MyVector, domainName);
            @endcode
            @par See Also
            - GetSyncRefInstructionForDomain() - modify sync ref based on index
            - SetSyncRefInstructionsForDomain() - change sync ref instruction string 
            
            */
            StringS GetSyncRefInstructionsForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.AddSyncRefNameForDomain (sync_ref_name, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS sync_ref_name }
                 @cell{ I }
                 @cell{ Name of new SyncRef }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Appends a new SyncRef name to the end of the specified list
            of existing SyncRefs. Will return true if the modification 
            was successful. Returns the same value as the AddSyncRefName() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ sync_ref_name }
                 @cell{ StringS Name of new SyncRef }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.AddSyncRefNameForDomain ("TriggerVI", domainName);
            @endcode
            @par See Also
            - RemoveSyncRefNameForDomain() - delete existing SyncRef name
            - GetNumberOfSyncRefsForDomain() - return the number of existing SyncRefs
            
            */
            bool AddSyncRefNameForDomain(const StringS& sync_name, const StringS &domainName);

            /**
            @par Synopsis
            
            - bool successful = myPattern.RemoveSyncRefName (sync_ref_name, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS sync_ref_name }
                 @cell{ I }
                 @cell{ Replacement SyncRef name to remove }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Removes specified SyncRef name. Will also delete all instructions
            for the specified SyncRef name so caution should be used. Will return 
            true if the modification was successful. Returns the same value as the 
            RemoveSyncRefName() method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ sync_ref_name }
                 @cell{ StringS SyncRef name to remove }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.RemoveSyncRefNameForDomain ("TriggerVI", domainName);
            @endcode
            @par See Also
            - AddSyncRefNameForDomain() - add new SyncRef name
            - GetNumberOfSyncRefsForDomain() - return the number of existing SyncRefs
            
            */
            bool RemoveSyncRefNameForDomain(const StringS& sync_name, const StringS &domainName);

            /**
            @par Synopsis
            
            - int my_index = myPattern.GetSyncRefIndexForDomain (sync_ref_name, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS sync_ref_name }
                 @cell{ I }
                 @cell{ SyncRef name to find }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Will return index of specified SyncRef name or will return
            negative one (-1) if the name is not found. Returns the same 
            value as the GetSyncRefIndex() method if the Pattern is not 
            using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement microinstruction }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool myindex = MyPat.GetSyncRefIndexForDomain ("TriggerVI", domainName);
            @endcode
            @par See Also
            - AddSyncRefNameForDomain() - add new SyncRef name
            - RemoveSyncRefNameForDomain() - remove existing SyncRef name
            - GetNumberOfSyncRefsForDomain() - return the number of existing SyncRefs
            
            */
            int GetSyncRefIndexForDomain(const StringS& sync_name, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - int num_sync_refs = myPattern.GetNumberOfSyncRefsForDomain (domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable

            @par Description
            Returns the number of SyncRef names that are defined for
            the Pattern object. Returns the same value as the 
            GetNumberOfSyncRefs() method if the Pattern is not using 
            the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int number of SyncRefs }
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
int num_sync_refs = MyPat.GetNumberOfSyncRefsForDomain(domainName);
            @endcode
            @par See Also
            - GetSyncRefIndexForDomain() - get index for specified SyncRef
            */
            int GetNumberOfSyncRefsForDomain(const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS sync_ref_name = myPattern.GetSyncRefNameForDomain (index, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into SyncRef array }
              @endrow
            @par Description
            Returns the SyncRef name at the specified index into the
            array of SyncRef names. The method will fault if the index
            is less than zero or equal to or greater than the value
            returned from GetNumberOfSyncRefsForDomain(). Returns the same 
            value as the GetSyncRefName() method if the Pattern is not 
            using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index into SyncRef array }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS SyncRef name }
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
StringS sync_ref_name = MyPat.GetSyncRefNameForDomain (my_index, domainName);
            @endcode
            @par See Also
            - GetSyncRefIndexForDomain() - get index for specified SyncRef
            
            */
            StringS GetSyncRefNameForDomain(int index, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetSyncRefInstructionForDomain (vector, index, instruction, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index of SyncRef }
              @endrow
              @startrow
                 @cell{ StringS instruction }
                 @cell{ I }
                 @cell{ Replacement instruction }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Replaces the SyncRef instruction on the specified
            vector and specified SyncRef index ith the specified 
            string. Will return true if the modification was successful.
            Returns the same value as the SetSyncRefInstruction() method 
            if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index into SyncRef array }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement instruction }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocationForDomain("EditMe", domainName);
bool success = MyPat.SetSyncRefInstructionForDomain(MyVector, MyIndex, "T", domainName);
            @endcode
            @par See Also
            - GetSyncRefInstructionForDomain() - read SyncRef instruction
            - GetSyncRefIndexForDomain() - get index for specified SyncRef
            - GetNumberOfSyncRefsForDomain() - return the number of existing SyncRefs

            */
            bool SetSyncRefInstructionForDomain(int vector, int index, const StringS& value, const StringS &domainName);

            /**
            @par Synopsis
            
            - StringS instruction = myPattern.GetSyncRefInstructionForDomain (vector, index, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index of SyncRef }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Returns SyncRef instruction at specified vector and
            specified index into SyncRef array. If no instruction
            is programmed at this location a blank string will be
            returned. Returns the same value as the 
            GetSyncRefInstruction() method if the Pattern is not 
            using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index into SyncRef array }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS SyncRef instruction}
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
int MyVector = MyPat.GetLabelLocationForDomain("EditMe", domainName);
Strings sync_ref_instr = MyPat.GetSyncRefInstructionForDomain (MyVector, MyIndex, domainName);
            @endcode
            @par See Also
            - SetSyncRefInstructionForDomain() - change SyncRef instruction
            - GetSyncRefIndexForDomain() - get index for specified SyncRef
            - GetNumberOfSyncRefsForDomain() - return the number of existing SyncRefs
            
            */
            StringS GetSyncRefInstructionForDomain(int vector, int index, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetDefaultVectorForDomain (data, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS data }
                 @cell{ I }
                 @cell{ Replacement vector alias string }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Replaces the Default Vector alias string for the Pattern.
            The number of alias characters in the string must match the
            number of pins in the PinList definition for the pattern.
            Will return true if the modification was successful.
            Returns the same value as the SetDefaultVector() method if the 
            Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ data }
                 @cell{ StringS Replacement vector string }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.SetDefaultVectorForDomain (alias_string, domainName);
            @endcode
            @par See Also
            - GetDefaultVector() - get Default Vector alias information
            - GetPins() - get PinList pins of pattern

            */
            bool SetDefaultVectorForDomain(const StringS& vector_string, const StringS &domainName);

            /**
            @par Synopsis
            
            - StringS vector_string = myPattern.GetDefaultVectorForDomain (domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable

            @par Description
            Reads the Default vector assigned to the pattern. The string
            will represent the number and order of the PinList definition
            of the pattern. Returns the same value as the GetDefaultVector() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS array of alias characters }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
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
StringS vector_string = MyPat.GetDefaultVectorForDomain(domainName);
            @endcode
            @par See Also
            - SetDefaultVectorForDomain() - change Default Vector alias information
            - GetPinsForDomain() - get PinList pins of pattern
            
            */
            StringS GetDefaultVectorForDomain(const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS pin_refs = myPattern.GetPinRefInstructionsForDomain (vector, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Will return the pin reference instructions for the specified
            vector. The instructions will be comma delimited and in the
            order of the array returned from GetPinRefName().
            Returns the same value as the GetPinRefName() method if the 
            Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS comma delimited string of pin references }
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
int MyVector = MyPat.GetLabelLocationForDomain("EditMe", domainName);
Strings pin_refs = MyPat.GetPinRefInstructionsForDomain (MyVector, domainName);
            @endcode
            @par See Also
            - SetPinRefInstructionsForDomain() - change all pin reference instructions
            - GetPinRefInstructionForDomain() - get pin reference instruction by index
            - SetPinRefInstructionForDomain() - change pin reference instruction by index
            
            */
            StringS GetPinRefInstructionsForDomain(int vector, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetPinRefInstructionsForDomain (vector, instruction, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ StringS instruction }
                 @cell{ I }
                 @cell{ Replacement pin ref instructions }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Replaces all the microinstruction on the specified vector
            with the specified string. The instructions are comma 
            delimited and in the order of the array returned from 
            GetPinRefName(). Returns the same value as the 
            GetPinRefInstructions() method if the Pattern is not 
            using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement instructions }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocationForDomain("EditMe", domainName);
bool success = MyPat.SetPinRefInstructionsForDomain(MyVector, pin_refs, domainName);
            @endcode
            @par See Also
            - GetPinRefInstructionsForDomain() - get all pin reference instructions
            - SetPinRefInstructionForDomain() - change pin reference instruction by index
            - GetPinRefInstructionForDomain() - get pin reference instruction by index
            
            */
            bool SetPinRefInstructionsForDomain(int vector, const StringS& pin_refs, const StringS &domainName);

            /**
            @par Synopsis
            
            - int index = myPattern.AddPinRefNameForDomain (type, ref_name, pins, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinRefTypeS type }
                 @cell{ I }
                 @cell{ Pin reference type }
              @endrow
              @startrow
                 @cell{ StringS ref_name }
                 @cell{ I }
                 @cell{ Name of reference }
              @endrow
              @startrow
                 @cell{ PinML pins }
                 @cell{ I }
                 @cell{ Pins of reference }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Add a new Pin Reference to the end of the Pin
            Reference array. If the operation is successful the
            index in the array will be returned. Otherwise a
            negative one (-1) will be returned.
            Returns the same value as the AddPinRefName() method if 
            the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ type }
                 @cell{ PinRefTypeS type\, one of #PIN_REF_TYPE }
              @endrow
              @startrow
                 @cell{ ref_name }
                 @cell{ StringS name of new reference }
              @endrow
              @startrow
                 @cell{ pins }
                 @cell{ PinML pins of new reference }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int index into array of Pin References }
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
int index = MyPat.AddPinRefNameForDomain (PIN_REF_CAPTURE, "my_capture1", capture_pins, domainName);
            @endcode
            @par See Also
            - RemovePinRefNameForDomain() - delete a pin reference

            */
            int AddPinRefNameForDomain(const PinRefTypeS& type, const StringS& ref_name, const PinML& pins, const StringS &domainName);

            /**
            @par Synopsis
            
            - bool successful = myPattern.RemovePinRefNameForDomain (ref_name, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS ref_name }
                 @cell{ I }
                 @cell{ Name of reference }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Removes an existing Pin Reference name from the array of
            Pin References. This will delete all the instructions for
            the pin reference.  Will return true if the modification 
            was successful. Returns the same value as the RemovePinRefName() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ref_name }
                 @cell{ StringS name of new reference }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.RemovePinRefNameForDomain ("my_capture1", domainName);
            @endcode
            @par See Also
            - AddPinRefNameForDomain() - create a new Pin Reference name

            */
            bool RemovePinRefNameForDomain(const StringS& ref_name, const StringS &domainName);

            /**
            @par Synopsis
            
            - int index = myPattern.GetPinRefIndexForDomain (ref_name, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS ref_name }
                 @cell{ I }
                 @cell{ Name of reference }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Returns the index into the Pin Reference array for the
            specified reference name. If not found a negative one (-1)
            will be returned. Returns the same value as the GetPinRefIndex() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ref_name }
                 @cell{ StringS name of reference }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int index into array of Pin References }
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
int index = MyPat.GetPinRefIndexForDomain ("my_capture1", domainName);
            @endcode
            @par See Also
            - GetNumberOfPinRefsForDomain() - get the number of references in the Pin Reference array
            - SetPinRefInstructionForDomain() - change pin reference instruction by index
            - GetPinRefInstructionForDomain() - get pin reference instruction by index
            */
            int GetPinRefIndexForDomain(const StringS& ref_name, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - int num_refs = myPattern.GetNumberOfPinRefsForDomain (domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable

            @par Description
            Returns the number of Pin References in the array of
            Pin References for this pattern. Returns the same value 
            as the GetNumberOfPinRefs() method if the Pattern is not 
            using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int number of Pin References }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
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
int num_refs = MyPat.GetNumberOfPinRefsForDomain(domainName);
            @endcode
            @par See Also
            - GetPinRefIndexForDomain() - find Pin Reference index by name
            - SetPinRefInstructionForDomain() - change pin reference instruction by index
            - GetPinRefInstructionForDomain() - get pin reference instruction by index
            
            */
            int GetNumberOfPinRefsForDomain(const StringS &domainName) const;

            /**
            @par Synopsis
            
            - PinRefTypeS type = myPattern.GetPinRefTypeForDomain (index, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Returns the type of the Pin Reference at the specified
            index. Returns the same value as the GetPinRefType() method 
            if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinRefTypeS type\, one of #PIN_REF_TYPE }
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
int num_refs = MyPat.GetNumberOfPinRefsForDomain(domainName);
for (int pref = 0; pref < num_refs; ++pref) {
    PinRefTypeS type = MyPat.GetPinRefTypeForDomain (pref, domainName);
    StringS ref_name = MyPat.GetPinRefNameForDomain (pref, domainName);
    PinML pins = MyPat.GetPinRefPinsForDomain (pref, domainName);
}
            @endcode
            @par See Also
            - GetPinRefIndexForDomain() - find Pin Reference index by name
            - SetPinRefInstructionForDomain() - change pin reference instruction by index
            - GetPinRefInstructionForDomain() - get pin reference instruction by index
            
            */
            PinRefTypeS GetPinRefTypeForDomain(int index, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS ref_name = myPattern.GetPinRefNameForDomain (index, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Returns the name of the Pin Reference at the specified
            index. Returns the same value as the GetPinRefName() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS name of Pin Reference }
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
int num_refs = MyPat.GetNumberOfPinRefsForDomain(domainName);
for (int pref = 0; pref < num_refs; ++pref) {
    PinRefTypeS type = MyPat.GetPinRefTypeForDomain (pref, domainName);
    StringS ref_name = MyPat.GetPinRefNameForDomain (pref, domainName);
    PinML pins = MyPat.GetPinRefPinsForDomain (pref, domainName);
}
            @endcode
            @par See Also
            - GetPinRefIndexForDomain() - find Pin Reference index by name
            - SetPinRefInstructionForDomain() - change pin reference instruction by index
            - GetPinRefInstructionForDomain() - get pin reference instruction by index

            */
            StringS GetPinRefNameForDomain(int index, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - PinML pins = myPattern.GetPinRefPinsForDomain (index, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Returns the pins of the Pin Reference at the specified
            index. Returns the same value as the GetPinRefPins() 
            method if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinML pins of Pin Reference }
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
int num_refs = MyPat.GetNumberOfPinRefsForDomain(domainName);
for (int pref = 0; pref < num_refs; ++pref) {
    PinRefTypeS type = MyPat.GetPinRefTypeForDomain (pref, domainName);
    StringS ref_name = MyPat.GetPinRefNameForDomain (pref, domainName);
    PinML pins = MyPat.GetPinRefPinsForDomain (pref, domainName);
}
            @endcode
            @par See Also
            - GetPinRefIndexForDomain() - find Pin Reference index by name
            - SetPinRefInstructionForDomain() - change pin reference instruction by index
            - GetPinRefInstructionForDomain() - get pin reference instruction by index

            */
            PinML GetPinRefPinsForDomain(int index, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetPinRefInstructionForDomain (vector, index, instruction, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
              @startrow
                 @cell{ StringS instruction }
                 @cell{ I }
                 @cell{ Replacement Pin Reference instruction }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Replaces the Pin Reference instruction on the specified
            vector and specified index into the Pin Reference array 
            with the specified string. Will return true if the modification 
            was successful. 
            Returns the same value as the SetPinRefInstruction() method if 
            the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ instruction }
                 @cell{ StringS Replacement Pin Reference instruction }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
int MyVector = MyPat.GetLabelLocationForDomain("EditMe", domainName);
bool success = MyPat.SetPinRefInstructionForDomain (MyVector, pref, MyInst, domainName);
            @endcode
            @par See Also
            - GetPinRefIndexForDomain() - find Pin Reference index by name
            - GetNumberOfPinRefsForDomain() - get the number of Pin References
            - GetPinRefInstructionForDomain() - get pin reference instruction by index

            */
            bool SetPinRefInstructionForDomain(int vector, int index, const StringS &instruction, const StringS &domainName);

            /**
            @par Synopsis
            
            - StringS instruction = myPattern.GetPinRefInstructionForDomain (vector, index, instruction, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int vector }
                 @cell{ I }
                 @cell{ vector location }
              @endrow
              @startrow
                 @cell{ int index }
                 @cell{ I }
                 @cell{ index into array of Pin References }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Returns the pin reference instruction on the specified
            vector and specified index into the Pin Reference array.
            If there is no instruction the returned string will be
            empty. 
            Returns the same value as the GetPinRefInstruction() method 
            if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ vector }
                 @cell{ int vector location }
              @endrow
              @startrow
                 @cell{ index }
                 @cell{ int index of Pin Reference }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS Replacement microinstruction }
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
int MyVector = MyPat.GetLabelLocationForDomain("EditMe", domainName);
StringS instruction = MyPat.GetPinRefInstructionForDomain (MyVector, index, domainName);
            @endcode
            @par See Also
            - GetPinRefIndexForDomain() - find Pin Reference index by name
            - GetNumberOfPinRefsForDomain() - get the number of Pin References
            - SetPinRefInstructionForDomain() - change pin reference instruction by index
            
            */
            StringS GetPinRefInstructionForDomain(int vector, int index, const StringS &domainName) const;

            /**
            @par Synopsis
            
            - StringS alias_string = myPattern.GetDefBackgroundAliasDataForDomain (domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable

            @par Description
            Returns the alias string for the default background vector
            specified for the pattern. If a default background vector
            is not specified for the pattern it will return an empty
            string. 
            Returns the same value as the GetDefBackgroundAliasData() method 
            if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS alias string }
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
StringS alias_string = MyPat.GetDefBackgroundAliasDataForDomain (domainName);
            @endcode
            @par See Also
            - SetDefBackgroundAliasDataForDomain() - change the Default Background alias information
            - GetDefaultVectorForDomain() - get the Default Vector alias information
            - SetDefaultVectorForDomain() - change the Default Vector alias information

            */
            StringS GetDefBackgroundAliasDataForDomain(const StringS &domainName) const;

            /**
            @par Synopsis
            
            - bool successful = myPattern.SetDefBackgroundAliasDataForDomain (alias_string, domainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS alias_string }
                 @cell{ I }
                 @cell{ Replacement alias information }
              @endrow
              @startrow
                 @cell{ const StringS &domainName }
                 @cell{ I }
                 @cell{ string name of a domain }
              @endrow
            @endtable
            @par Description
            Replaces the alias information for the Default Background
            vector. The specified string must match the PinList pins with
            any data ratio multipication. 
            Returns the same value as the SetDefBackgrounAliasData() method 
            if the Pattern is not using the MTD feature.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ alias_string }
                 @cell{ StringS Replacement alias information }
              @endrow
              @startrow
                 @cell{ domainName }
                 @cell{ Domain name }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool true on successful modification }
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
bool success = MyPat.SetDefBackgroundAliasDataForDomain (MyData, domainName);
            @endcode
            @par See Also
            - GetDefBackgroundAliasDataForDomain() - get the Default Background alias information
            - GetDefaultVectorForDomain() - get the Default Vector alias information
            - SetDefaultVectorForDomain() - change the Default Vector alias information
            
            */
            bool SetDefBackgroundAliasDataForDomain(const StringS& vector_string, const StringS &domainName);

            /** @} */
      /** @} */
        private:
    };
}
//------------------------------------------------------------------------------


