#ifndef PATTERNLV_MICRO_INST_TABLE_HXX
#define PATTERNLV_MICRO_INST_TABLE_HXX
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PatternLV_MicroInstTable.hxx

   Created:
      8/5/93

   Purpose:
      Definition of the 4gl PatternLV_MicroInstTable class.  This class 
		is used to store the micro instructions with the execption of the
		RPT and NOP instructions. These instructions are encoded into the
		microinstruction id.

   History:
      9/30/93     GLT   Created

 ***************************************************************************/

#include <stdio.h>

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#if defined(VIRTARRAY_HXX)
#include <dev/VirtArray.h>
#endif

#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#else
// The object is to be build for use in shared memory

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#include <PrimitiveArrays.hxx>

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#endif // defined(STAND_ALONE)

#ifndef MICRO_INST_PARSER_HXX
#include <MicroInstParser.hxx>
#endif

#ifndef STATE_MACHINE_HXX
#include <EVD_StateMachine.hxx>
#endif

enum EVu_ResolveStatus {
    EVu_NotResolved = 0x0,
    EVu_Resolved    = 0x1,
    EVu_ResolveComplete = 0x2,
    EVu_MultiResolved = 0x4,
    EVu_SinglePat     = 0x8
};

class MicroInstRefTableData;
class PatternLV;
class MicroInstRefTable : public BaseSharedObject {
	private:
		ShmptrNamePool		RefNames;
		IntArray		SortArray;
		IntArray		Addrs;
		IntArray		InstrTypes;
#if !defined (STAND_ALONE)
		PatternLVArray		RefLVs;	
		IntArray		ResolvedAddrs;
		IntArray		RefStatus;
		int			NumResolved;
                VirtVPtrArray*          ReqPatLVs;


		EVu_ResolveStatus* GetRefStatus()  	{ return (EVu_ResolveStatus *)RefStatus.GetArray(); }
		int* GetResolvedAddrs() { return ResolvedAddrs.GetArray(); }
#endif // !defined (STAND_ALONE)

		friend class MicroInstRefTableData;
		friend class PatternLV;
		friend class UTLPatternLV;
	public:
		int* GetSortArray()	{ return SortArray.GetArray(); }
		int* GetAddrs()		{ return Addrs.GetArray(); }	
		int* GetInsTypes ()	{ return InstrTypes.GetArray(); };
	

            //-------------------------------------------------------------------------------------------------------
			// Constructor for the Refernece Table 
            //-------------------------------------------------------------------------------------------------------
		MicroInstRefTable();

            //-------------------------------------------------------------------------------------------------------
			// Destructor for the Reference Table
            //-------------------------------------------------------------------------------------------------------
		~MicroInstRefTable();

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		int GetNumRefs () const { return SortArray.LargestDefined() +1; }


            //-------------------------------------------------------------------------------------------------------
			// displays the current contents of the Reference table
            //------------------------------------------------------------------------------------------------------
		void DebugDump (FILE* file = stderr, int indent =0) const;
								
            //-------------------------------------------------------------------------------------------------------
			// returns the index in the table where the reference for the specified vector is contained.
			// If the specified vector does not contain a reference -1 is returned.
            //-------------------------------------------------------------------------------------------------------
		int GetRefIndex(int ref_addr) const;

            //-------------------------------------------------------------------------------------------------------
			// Add a reference to the table
            //-------------------------------------------------------------------------------------------------------
		int AddRef  (const char* label_name, int addr, int inst_type); 

            //-------------------------------------------------------------------------------------------------------
			// returns the reference rec at the specified index in the ref table
            //-------------------------------------------------------------------------------------------------------
		int GetReferenceData (int index, const char*& name, int& addr, int& ref_type, PatternLV*& ref_lv,
                int& resolved_addr, int& ref_status) const;


#if !defined (STAND_ALONE)
            //-------------------------------------------------------------------------------------------------------
			// Modify an existing reference
            //-------------------------------------------------------------------------------------------------------
		int ChangeRef  (int index, const char* label_name, int inst_type); 
            //-------------------------------------------------------------------------------------------------------
			// returns the number of reference records that have the same address as the record pointed
			// to by the specified index. This method is used by the SetMicroInst method in PatternLV_Compile.
			// It should not be used by 
            //-------------------------------------------------------------------------------------------------------
		int GetNumAddrRefs(int index);
	
            //-------------------------------------------------------------------------------------------------------
			// Removes the reference for the specified vector number.
            //-------------------------------------------------------------------------------------------------------
		int RemoveRef(int addr);

            //-------------------------------------------------------------------------------------------------------
			// This method removes the specifed refernece from the table. The ref_index specifies
			// the location in the table. 
            //-------------------------------------------------------------------------------------------------------
		int RemoveRefI (int index);


            //-------------------------------------------------------------------------------------------------------
			// This method updates the address in the reference data for any address > target_address.
			// The update is accomplished by adding the offset to all address that apply.
            //-------------------------------------------------------------------------------------------------------
		void UpdateRefAddrs(int target_address, int offset);

            //-------------------------------------------------------------------------------------------------------
            // This method resolves the references to an array of PatternLVs passed in.
            //-------------------------------------------------------------------------------------------------------
            boolean ResolveRefs (std::vector<PatternLV*>& PatSet, PatternLV *Parent, const char* ThreadName, bool displayErrors);

            //-------------------------------------------------------------------------------------------------------
			// This method will remove all references to that pattern, returns TRUE if pattern was found.
            //-------------------------------------------------------------------------------------------------------
		boolean UnresolveRefs (PatternLV *Parent, PatternLV *Pat);


            //-------------------------------------------------------------------------------------------------------
            // Add the RequiredPatLVs array to the object. This array will be filled in by resolve.
            // and then the pointer will be set to NULL.  The Array is passed in from the PatternLV
            // ResolveRefs method and will contain the PatternLVs required for the pattern associated
            // with this MicroInstRefTable.
            //-------------------------------------------------------------------------------------------------------
            void AddReqPatLVList (VirtVPtrArray* reqlvs) { ReqPatLVs = reqlvs; }


#else
            //-------------------------------------------------------------------------------------------------------
            // returns the reference rec at the specified index in the ref table
            //-------------------------------------------------------------------------------------------------------
            int GetReferenceData (int index, const char*& name, int& addr, int& ref_type);


#endif // !defined (STAND_ALONE)

            //-------------------------------------------------------------------------------------------------------
            // Returns the pattern offset of the loop start  that corresponds to the refrence at the specified
            // index. If the reference type at the index is not the specified type, or there is no corresponding
            // startloop reference, -1 will be returned. 
            //-------------------------------------------------------------------------------------------------------
            int GetLoopStartLocation(int index, EVi_RefType reftype);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
            int NumReferences () const;


            //-------------------------------------------------------------------------------------------------------
			// sort the reference table according to the address of the reference
            //-------------------------------------------------------------------------------------------------------
		void SortRefTable();

	};


class MicroInstrTableData;
class MicroInstTable : public BaseSharedObject {
	private:
		EVD_SymbolLookup LookupTable;

	friend class MicroInstrTableData;

	public:
            //-------------------------------------------------------------------------------------------------------
            // Constructor for the label table 
            //-------------------------------------------------------------------------------------------------------
		MicroInstTable();

            //-------------------------------------------------------------------------------------------------------
	    // Destructor for the label table
            //-------------------------------------------------------------------------------------------------------
		~MicroInstTable();

            //-------------------------------------------------------------------------------------------------------
	    // displays the current contents of the MicroInstTable
            //-------------------------------------------------------------------------------------------------------
		void DebugDump (FILE* file = stderr, int indent =0) const;
								
            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		EVD_StateDataId AddMicroInst (const char* inst); 



            //-------------------------------------------------------------------------------------------------------
	    // This method removes the inst that has the specified micro instruction id . This call will primarily
	    // be used by the PatternWorkSpace when a vector is deleted that contains a micro instruction.  If the
            // usage == 0 afer the remove, the return value will be true (the inst has been removed from the table).
            //-------------------------------------------------------------------------------------------------------
	    bool RemoveMicroInst (const EVD_StateDataId& microinst_id);

            //-------------------------------------------------------------------------------------------------------
	    // This method removes the specified micro instruction from the table. If the
            // usage == 0 after the remove,the return value will be true (the inst has been removed from the table).
            //-------------------------------------------------------------------------------------------------------
            bool RemoveMicroInst (const char* micro_inst);

            //-------------------------------------------------------------------------------------------------------
	    // returns the index of the array after condessing out the non used entries. This method is
	    // currently not used. But it is needed when we want to optimize the space required for the
	    // file image of the pattern. (Using this will mean all micro inst ids will have to be updated
	    // as the pattern is saved. Currently the table is written with unused locations so the micro
	    // instruction ids can be written to the file as is.
            //-------------------------------------------------------------------------------------------------------
		int GetMicroInstRecIndex(const EVD_StateDataId& label_id) const;

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		const char* GetMicroInstData (const EVD_StateDataId& microinst_id) const;

            //-------------------------------------------------------------------------------------------------------
            // returns the largest index of the array.
            //-------------------------------------------------------------------------------------------------------
		const int GetNumMicroInst () const;

	};


#endif /* PATTERNLV_MICRO_INST_TABLE_HXX */
