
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


            

// ENUM DECLARATIONS ***********************************************************
    enum PATTERN_TYPE
    {
        PATTERN_LOGIC,                  // Logic pattern.
        PATTERN_SCAN,                   // Scan pattern.
        PATTERN_KAP,                    // Keep Alive pattern (KAP).
        PATTERN_USEQ,                   // Micro-sequencer pattern (USeq).
	INVALID_PATTERN_TYPE
    };

    enum PATTERN_VECTOR_TYPE 
    {
	PATTERN_VECTOR_SCAN,
	PATTERN_VECTOR_PARALLEL
    };
    enum PIN_REF_TYPE {
        PIN_REF_DSPSEND,                // DSP Send reference
        PIN_REF_REGSEND,                // Register Send reference
        PIN_REF_CAPTURE,                // DSP Capture reference
        PIN_REF_ALIGN,                  // MPT Align reference
        PIN_REF_INVALID
    };

    typedef EnumS<PIN_REF_TYPE>          PinRefTypeS;
    typedef EnumS<PATTERN_VECTOR_TYPE>   PatternVectorTypeS;
    typedef EnumS<PATTERN_TYPE>          PatternTypeS;
    typedef EnumM<PATTERN_TYPE>          PatternTypeM;


// STRUCT DECLARATIONS *********************************************************
   struct PatternVectorInfo
   {
         StringS              Label;                  // Label assigned to this vector.
         StringS              AliasData;              // Alias array, one per pin.
         StringS              MicroInstr;             // Micro instruction string for this vector.
         StringS              Triggers;               // Trigger string for this vector.
         StringS              Comment;                // Comment string for this vector.
         StringS              WFTRef;                 // Waveform used on the vector.
         StringS              SubsetPinsName;         // SubsetPin list name used on the vector.
	 StringS              USeqPinsName;           // USeqPins list name used on the vector.
	 PatternVectorTypeS   VectorType;             // Type of vector (scan or parallel).
         PinML                Pins;                   // Pins used on the vector.
	 PinML                ScanBackgroundPins;     // Background vector pins used on the vector (only valid on scan vectors).
	 
   };

// CLASS DECLARATION ***********************************************************
    class Pattern : public Object
    {
        public:



            Pattern();
            Pattern( const Object & );
            Pattern( const Pattern & );
            explicit Pattern( const MagicVar & );
            Pattern( const StringS & );
            Pattern( const char * );
            ~Pattern();
    
            Pattern & operator= ( const Object & );
            Pattern & operator= ( const Pattern & );
            OA_INHERIT_ASSIGN(Object);
    

            static Pattern Find( const StringS & ); // finds an object by name
            static Pattern Find( const char * );    // finds an object by name
    

		// Overall pattern methods

	    int GetIdentifier() const;

            PatternTypeS GetPatternType () const;

            PinML GetPatternPins () const;

            int GetNumberOfVectors () const;

	    int GetLabelLocation (const StringS &label) const;



		// Vector access methods

            PatternVectorInfo GetVectorInfo (int vector) const;

	    StringS GetLabel (int vector) const;

	    StringS GetAliasData (int vector) const;

	    StringS GetAliasData (int vector, const PinML &pins) const;


	    StringS1D GetScanAliasData (int vector) const;

	    StringS1D GetScanAliasData (int vector, const PinML &pins) const;


	    int GetScanChainLength (int vector) const;



	    StringS GetMicroInstruction (int vector) const;


	    PatternVectorTypeS GetVectorType (int vector) const;


	    StringS GetSubsetPinsName (int vector) const;


	    StringS GetUSeqPinsName (int vector) const;


	    StringS GetWFTRefName (int vector) const;


        PinML GetPins (int vector);
        PinML GetPins (int vector) const;


        StringS GetAliasMap () const;


        StringS GetAliasMap (const PinML &pins) const;
        

        StringS GetComment (int vector) const;


		// Vector modification methods

	    bool SetAliasData (int vector, const StringS &data);
	    bool SetAliasData (int vector, const PinML &pins, const StringS &data);
	    

	    bool SetComment (int vector, const StringS &comment);
	    

	    bool SetMicroInstruction (int vector, const StringS &instruction);

	    bool SetWFTRefName (int vector, const StringS &wftref);


            bool DeleteVector(int vector);


            bool InsertVector(int vector);


            int GetNumberOfLabels(int vector) const;


            StringS GetLabel(int vector, int index) const;


            bool SetLabel(int vector, int index, const StringS& label);


            bool SetSyncRefInstructions(int vector, const StringS& sync_refs);


            StringS GetSyncRefInstructions(int vector) const;


            bool AddSyncRefName(const StringS& sync_name);


            bool RemoveSyncRefName(const StringS& sync_name);


            int GetSyncRefIndex(const StringS& sync_name) const;


            int GetNumberOfSyncRefs() const;


            StringS GetSyncRefName(int index) const;


            bool SetSyncRefInstruction(int vector, int index, const StringS& value);


            StringS GetSyncRefInstruction(int vector, int index) const;


            bool SetDefaultVector(const StringS& vector_string);


            StringS GetDefaultVector() const;


            StringS GetPinRefInstructions(int vector) const;


            bool SetPinRefInstructions(int vector, const StringS& pin_refs);


            int AddPinRefName(const PinRefTypeS& type, const StringS& ref_name, const PinML& pins);


            bool RemovePinRefName(const StringS& ref_name);


            int GetPinRefIndex(const StringS& ref_name) const;


            int GetNumberOfPinRefs() const;


            PinRefTypeS GetPinRefType(int index) const;


            StringS GetPinRefName(int index) const;


            PinML GetPinRefPins(int index) const;


            bool SetPinRefInstruction(int vector, int index, const StringS &instruction);


            StringS GetPinRefInstruction(int vector, int index) const;


            StringS GetDefBackgroundAliasData() const;


            bool SetDefBackgroundAliasData(const StringS& vector_string);



            int GetPeriodRatio() const;


            int GetNumberOfDomains() const;


            const StringS GetDomainName(int domainIndex) const;


            int GetDomainRatio(int domainIndex) const;


            int GetNumberOfDataRatios(int domainIndex) const;


            int GetDataRatio(int domainIndex, int dataRatioIndex) const;


            int GetNumberOfVectorsForDomain(const StringS &domainName) const;


            int GetLabelLocationForDomain(const StringS &label, const StringS &domainName) const;


            PatternVectorInfo GetVectorInfoForDomain(int vector, const StringS &domainName) const;


            StringS GetLabelForDomain(int vector, const StringS &domainName) const;


            StringS GetAliasDataForDomain(int vector, const StringS &domainName) const;


            StringS GetAliasDataForDomain(int vector, const PinML &pins, const StringS &domainName) const;


            StringS GetMicroInstructionForDomain(int vector, const StringS &domainName) const;



            StringS GetSubsetPinsNameForDomain(int vector, const StringS &domainName) const;


            StringS GetUSeqPinsNameForDomain(int vector, const StringS &domainName) const;


            StringS GetWFTRefNameForDomain(int vector, const StringS &domainName) const;


            bool SetAliasDataForDomain(int vector, const StringS &data, const StringS &domainName);

            bool SetAliasDataForDomain(int vector, const PinML &pins, const StringS &data, const StringS &domainName);


            bool SetCommentForDomain(int vector, const StringS &data, const StringS &domainName);
       

        StringS GetCommentForDomain (int vector, const StringS &domainName) const;
            

            bool SetMicroInstructionForDomain(int vector, const StringS &instruction, const StringS &domainName);


            bool SetWFTRefNameForDomain(int vector, const StringS &wftref, const StringS &domainName);


            StringS GetAliasMapForDomain(const StringS &domainName) const;


            PinML GetPinsForDomain(int vector, const StringS &domainName) const;
        

            bool DeleteVectorForDomain(int vector, const StringS &domainName);


            bool InsertVectorForDomain(int vector, const StringS &domainName);


            int GetNumberOfLabelsForDomain(int vector, const StringS &domainName) const;


            StringS GetLabelForDomain(int vector, int index, const StringS &domainName) const; 


            bool SetLabelForDomain(int vector, int index, const StringS& label, const StringS &domainName);


            bool SetSyncRefInstructionsForDomain(int vector, const StringS& sync_refs, const StringS &domainName);


            StringS GetSyncRefInstructionsForDomain(int vector, const StringS &domainName) const;


            bool AddSyncRefNameForDomain(const StringS& sync_name, const StringS &domainName);


            bool RemoveSyncRefNameForDomain(const StringS& sync_name, const StringS &domainName);


            int GetSyncRefIndexForDomain(const StringS& sync_name, const StringS &domainName) const;


            int GetNumberOfSyncRefsForDomain(const StringS &domainName) const;


            StringS GetSyncRefNameForDomain(int index, const StringS &domainName) const;


            bool SetSyncRefInstructionForDomain(int vector, int index, const StringS& value, const StringS &domainName);


            StringS GetSyncRefInstructionForDomain(int vector, int index, const StringS &domainName) const;


            bool SetDefaultVectorForDomain(const StringS& vector_string, const StringS &domainName);


            StringS GetDefaultVectorForDomain(const StringS &domainName) const;


            StringS GetPinRefInstructionsForDomain(int vector, const StringS &domainName) const;


            bool SetPinRefInstructionsForDomain(int vector, const StringS& pin_refs, const StringS &domainName);


            int AddPinRefNameForDomain(const PinRefTypeS& type, const StringS& ref_name, const PinML& pins, const StringS &domainName);


            bool RemovePinRefNameForDomain(const StringS& ref_name, const StringS &domainName);


            int GetPinRefIndexForDomain(const StringS& ref_name, const StringS &domainName) const;


            int GetNumberOfPinRefsForDomain(const StringS &domainName) const;


            PinRefTypeS GetPinRefTypeForDomain(int index, const StringS &domainName) const;


            StringS GetPinRefNameForDomain(int index, const StringS &domainName) const;


            PinML GetPinRefPinsForDomain(int index, const StringS &domainName) const;


            bool SetPinRefInstructionForDomain(int vector, int index, const StringS &instruction, const StringS &domainName);


            StringS GetPinRefInstructionForDomain(int vector, int index, const StringS &domainName) const;


            StringS GetDefBackgroundAliasDataForDomain(const StringS &domainName) const;


            bool SetDefBackgroundAliasDataForDomain(const StringS& vector_string, const StringS &domainName);

        private:
    };
}
//------------------------------------------------------------------------------


