#pragma once

#include "UnisonVars.h"
#include <primitives.h>
#include <debug_statement.h>
#include <Multisite.hxx>
#if defined(TPA)
#include <dev/VirtArray.h>
#include <Pgid.hxx>
#endif

#ifndef UTL_COMMON_PWT
#include <UTL_CommonPWT.h>
#endif
#include <map>
#include <vector>
#include <set>
#define EV_SS_ID_INVALID	0	/* not an Id */
#define EV_MSD_SS_ID_INVALID	0	/* not an MSD SS Id */

class ev_MSD_SSId {
private:
    unsigned32 msd_ss_id;
public:
    enum MSD_SSId_Type {
	MSD_Timing_SS     = 0x10000000,
	MSD_LowSpeed_SS   = 0x20000000,
	MSD_SSId_DataMask = 0x0FFFFFFF,
	MSD_SSId_TypeMask = 0xF0000000
    };

    ev_MSD_SSId (unsigned32 Formated) : msd_ss_id (Formated) { }
    ~ev_MSD_SSId () { msd_ss_id = EV_MSD_SS_ID_INVALID; }

    unsigned32 GetMsdId () const { return msd_ss_id; }
    operator int() const { return msd_ss_id; }
#if defined(TPA)
   // Static data member of the class
   static VInt2dArray MSD_SSId_Array;

   // Static method of the class
   static void DebugDump (FILE *fp, int indent);
#endif
};

#if !defined(TPA)

class ev_StoredStateId {
    public:

        enum StoredStateType  /* enumerations for the types */
        {
            Sequential	  = EV_SS_TY_SEQ, /* the default type */
            NonSequential = EV_SS_TY_NON_SEQ,
            HWCell,
            Illegal
        }; 

    private:
	/* added to fix a problem, should be redone when size of TestProg object is more convient */
	static unsigned32 StoredStateId_Transaction;

	union {
		struct {
			unsigned16 Id: 16;		/* stored state Id */
			StoredStateType	SS_Type:3;	/* type of stored state this is */
			unsigned32 Tc: 13;		/* creation transaction count */
		} Parts;
		unsigned32 Whole;
	};


    public:
	/*************** static ******************/
	static unsigned32 MergeSSData(unsigned32 Id, unsigned32 SS_Type, unsigned32 tc = 0);
	static StoredStateType GetType(unsigned32 Data);
	static unsigned16 GetId(unsigned32 Data);
	static unsigned32 GetTC(unsigned32 Data);
	static void IncrementTC();

	/***********************************************/
		
	ev_StoredStateId(unsigned32 Formated);
	ev_StoredStateId();
	ev_StoredStateId(StoredStateType type);
	ev_StoredStateId(const ev_StoredStateId &GivenId);
	~ev_StoredStateId();
	StoredStateType GetType() const;		/* return type of stored state */
	unsigned16 GetId() const;			/* return the Id number of this thing */
	unsigned32 GetTC() const;			/* return the trasaction count */
	void SetType(StoredStateType GivenType);	/* Set type of stored state */
	void Zap();      /* reset all values to constuctued defaults */
	boolean Valid()	const; /* return true if there it is a valid stored state Id */

	/* All opens return the Id if sucessful and EV_SS_ID_INVALID if not */
	/* Create a new stored state and open for writing */
	/* the type argument will override the type in the class */
	boolean OpenCreate(StoredStateType type = Sequential);	
	boolean OpenAppend();	/* Open a created Id to append more data to it */
	void Execute() const;	/* execute the stored state */
	void Execute(ev_SiteNumber Site) const;	/* execute the stored state */
	void Close(); 		/* close stored state */
	void CloseNoExec(); 	/* close stored state without execution */
	boolean Delete();	/* delete the Stored state pointed to by this ID */
	boolean Create(StoredStateType type = Sequential);	/* Create a Stored state */

	void DebugDump(FILE *fp, int indent)const;

		

	/***************** overloaded operators *********************/

	const ev_StoredStateId &operator=(const ev_StoredStateId &Old);
	int operator==(const ev_StoredStateId &left) const;
	int operator!=(const ev_StoredStateId &left) const;
	operator int() const;

};
	
//
// This singleton class globally manages and allocates stored state IDs	
class utl_MasterStoredStateIdList
{
private:
    int16_t m_nextId;
    std::set<int16_t> m_freeList;
    std::map<int16_t,ev_StoredStateId> m_storedStateIdList;

    static utl_MasterStoredStateIdList* m_instance;
    utl_MasterStoredStateIdList(); // private constructor

public:
    static utl_MasterStoredStateIdList* Instance();
    int16_t AllocateId(ev_StoredStateId&);   // allocate an Id
    void FreeId(int16_t id);                 // free an allocated Id
};

/******************************************************************************/

#include "PrimitiveArrays.hxx"

class ev_StoredStateArray : public IntPtrArray {
        private:
                ev_StoredStateArray(const ev_StoredStateArray &);

	public:
		ev_StoredStateArray(const ev_ShmDebugInfo &debugInfo, int Size = 0);
		int Size() const;
		~ev_StoredStateArray();
			
		ev_StoredStateArray(const ev_StoredStateArray &From, const ev_ShmDebugInfo &debugInfo);

		void AddEntry(int index, const ev_StoredStateId &SomeId);
		int GetInt(int index) const;
		unsigned32 &GetEntry(int index); 
		ev_StoredStateId::StoredStateType GetType(int index) const;
		unsigned16 GetId(int index) const;
		void SetType(int index, ev_StoredStateId::StoredStateType SS_Type);
		void Zap(int index);	/* please note this will just zero the entry and not squeeze the array */

               //Solve of hiding the base class method with the new compiler workshop 6
               void Zap() { IntPtrArray::Zap(); };
 
                
		boolean Valid(int index) const;
		boolean OpenCreate(int index, ev_StoredStateId::StoredStateType SS_Type = ev_StoredStateId::Sequential);
		boolean OpenAppend(int index, ev_StoredStateId::StoredStateType SS_Type = ev_StoredStateId::Sequential);
		void Execute(int index);
		void Close(int index);
		boolean Create(int index);
		boolean Delete(int index);
		void DebugDump(FILE *fp, int indent)const;

};

/***************** Inline functions ***********************************/

inline ev_StoredStateId::
ev_StoredStateId()
{
	Parts.Id = EV_SS_ID_INVALID;	/* init to nothingness */
	Parts.SS_Type = Sequential;
	TR_DEBUG1(EV_STORED_STATE,BIT_0,0,"Constucted a ev_StoredStateId of type. %08x", Parts.SS_Type);
}

inline ev_StoredStateId::
ev_StoredStateId(StoredStateType type)
{
	Parts.Id = EV_SS_ID_INVALID;	/* init to nothingness */
	Parts.SS_Type = type;
	TR_DEBUG1(EV_STORED_STATE,BIT_0,0,"Constucted a ev_StoredStateId of type. %08x", Parts.SS_Type);
}

inline ev_StoredStateId::
ev_StoredStateId(const ev_StoredStateId &GivenId)
{
	Parts.Id = GivenId.Parts.Id;	/* init to the given Id assume it is there */
	Parts.SS_Type = GivenId.Parts.SS_Type;
	TR_DEBUG2(EV_STORED_STATE,BIT_0,0,"Constuct ev_StoredStateId %d of type %08x", 
		Parts.Id, Parts.SS_Type);
}

inline ev_StoredStateId::
~ev_StoredStateId()
{
	TR_DEBUG1(EV_STORED_STATE,BIT_0,0,"Delete ev_StoredStateId %d",Parts.Id);
	Parts.Id = EV_SS_ID_INVALID;
	Parts.SS_Type = Illegal;
}

inline ev_StoredStateId::StoredStateType ev_StoredStateId::
GetType() const	/* return type of stored state */
{
	return(Parts.SS_Type);
}

inline unsigned16 ev_StoredStateId::
GetId() const 	/* return the Id number of this thing */
{
	return(Parts.Id);
}

inline unsigned32 ev_StoredStateId::
GetTC() const 	/* return the Id number of this thing */
{
	return(Parts.Tc);
}

inline void ev_StoredStateId::
SetType(StoredStateType GivenType)	/* Set type of stored state */
{
	TR_DEBUG1(EV_STORED_STATE,BIT_1,0,"ev_StoredStateId Set Type %08x\n",
		GivenType);
	EV_ASSERT1 (Parts.Id == EV_SS_ID_INVALID, "ev_StoredStateId::SetType() Id %d exists!",Parts.Id);
	Parts.SS_Type = GivenType;
}

inline void ev_StoredStateId::
Zap()      /* reset all values to constuctued defaults */
{
	TR_DEBUG1(EV_STORED_STATE,BIT_0,0,"ev_StoredStateId Zap %d",Parts.Id);
	Parts.Id = EV_SS_ID_INVALID;
	Parts.SS_Type = Sequential;
}


inline const ev_StoredStateId &ev_StoredStateId::
operator=(const ev_StoredStateId &Old)
{
	Parts.Id      = Old.Parts.Id;
	Parts.SS_Type = Old.Parts.SS_Type;
	return(*this);
}

inline int ev_StoredStateId::
operator==(const ev_StoredStateId &left) const
{
	return( (Parts.Id == left.Parts.Id) && (Parts.SS_Type == left.Parts.SS_Type) );
}


inline int ev_StoredStateId::
operator!=(const ev_StoredStateId &left) const
{
	return( (Parts.Id != left.Parts.Id) || (Parts.SS_Type != left.Parts.SS_Type) );
}

inline int ev_StoredStateArray::
Size() const 
{ 
	return (*this).GetSize(); 
}

inline ev_StoredStateArray::
~ev_StoredStateArray() 
{
	TR_DEBUG1(EV_STORED_STATE, BIT_16, 0, "Destructor ev_StoredStateArray(%d)", Size() );
}
			
inline void ev_StoredStateArray::
AddEntry(int index, const ev_StoredStateId &SomeId) 
{
	(*this)[index] = (int) SomeId;
}

inline int ev_StoredStateArray::
GetInt(int index) const
{
	const int Thing = (int) this->GetData(index);
	return(Thing);
}

inline unsigned32 &ev_StoredStateArray::
GetEntry(int index)
{
	return((unsigned32 &) (*this)[index]);
}

inline ev_StoredStateId::StoredStateType ev_StoredStateArray::
GetType(int index) const
{
	return( ev_StoredStateId::GetType((unsigned32) this->GetData(index)) );
}

inline unsigned16 ev_StoredStateArray::
GetId(int index) const
{
	return( ev_StoredStateId::GetId((unsigned32) this->GetData(index)) );
}

inline void ev_StoredStateArray::
SetType(int index, ev_StoredStateId::StoredStateType SS_Type)
{
	ev_StoredStateId Thing((unsigned32) (*this)[index]);
	Thing.SetType(SS_Type);
	AddEntry(index, Thing);
}

inline boolean ev_StoredStateArray::
Valid(int index) const
{
	ev_StoredStateId Thing((unsigned32) (*this)[index]);
	return Thing.Valid();
}
			
inline boolean ev_StoredStateArray::
OpenCreate(int index, ev_StoredStateId::StoredStateType SS_Type)
{
	ev_StoredStateId Thing((unsigned32) (*this)[index]);
	boolean Ret = Thing.OpenCreate(SS_Type);
	if (Ret) { /* if process gone well */
		AddEntry(index, Thing); /* Id have been modified */
	}
	return(Ret);
}

		
inline boolean ev_StoredStateArray::
OpenAppend(int index, ev_StoredStateId::StoredStateType SS_Type)
{
	ev_StoredStateId Thing((unsigned32) (*this)[index]);
	boolean Ret = (boolean)FALSE;  
	if (SS_Type == Thing.GetType()) {
		Ret = (Thing.OpenAppend());
		if (Ret) { /* if process gone well */
			AddEntry(index, Thing); /* Id have been modified */
		}
	}
	return(Ret);
}

			
inline void ev_StoredStateArray::
Execute(int index)
{
	const ev_StoredStateId Thing((unsigned32) (*this)[index]);
	Thing.Execute();
}

inline void ev_StoredStateArray::
Close(int index) 
{
	ev_StoredStateId Thing((unsigned32) (*this)[index]);
	Thing.Close();
	AddEntry(index, Thing); /* Thing is not constant */
}

inline boolean ev_StoredStateArray::
Delete(int index) 
{
	ev_StoredStateId Thing((unsigned32) (*this)[index]);
	boolean Ret = Thing.Delete();
	AddEntry(index, Thing); /* Thing is not constant */
	return(Ret);
}

#endif /* !TPA */

//
// Class containing a stored state "cell". This consists of the parameters for a call to UTL_ExecHwCell
class UTL_HWCellStoredState
{
private:
    int m_pgid;                // pgid
    int m_id;                  // property id
    UTL::FloatM m_value;       // multisite float parameter to property
    int m_modifier;            // modifiers
    int m_hwType;              // hardware type
    int m_property_id;		   // property id
    intptr_t m_driver_id;	   // driver id
    unsigned int m_flags;      // flags

public:
    UTL_HWCellStoredState(int pgid, int id, const UTL::FloatM& value, int modifier, int hwType, int property_id, intptr_t driver_id, unsigned int flags);
    bool Execute() const;

    friend class UTL_HWCellStoredStateArray;
};

//
// Class which contains a stored state, this is a vector of cells consisting of the parameters to 
// be passed for a call to UTL_ExecHwCell
class UTL_HWCellStoredStateArray
{
private:
    std::vector<UTL_HWCellStoredState> m_cellList; // the vector of cells

public:
    UTL_HWCellStoredStateArray(); // constructor
    bool Execute() const;         // execute the list
    void Add (int pgid, int id, const UTL::FloatM& value, int modifier, int hwType, int property_id, intptr_t driver_id, unsigned int flags); // add a cell to the list
};

//
// Singleton class to track the stored state lists for UTL_ExecHwCell.
class UTL_HWCellStoredStateRegistry
{
private:
    unsigned int openStoredStateId; // currently recording stored state id
    std::map<unsigned int, UTL_HWCellStoredStateArray> m_storedStateRegistry; // map from the stored state ids to their cell lists

    static UTL_HWCellStoredStateRegistry *m_instance; // singleton pointer
    UTL_HWCellStoredStateRegistry();                    // singleton has a private constructor. It should only 
                                                        // be constructed by the Instance function
public:
    static UTL_HWCellStoredStateRegistry *Instance();   // singleton instance function
    void Create(unsigned int storedStateId);            // create a stored state and return allocated it
    bool HaveStoredState(unsigned int storedStateId);   // true it the id exists
    void Delete(unsigned int storedStateId);            // delete the given stored state id and cell list
    bool StoredStateIsOpen();                           // true if a stored state is recording
    bool OpenAppend(unsigned int storedStateId);        // open a stored state for recording
    void Close();                                       // close a stored state for recording
    void Add (int pgid, int id, const UTL::FloatM& value, int modifier, int hwType, int property_id, intptr_t driver_id, unsigned int flags); // add a cell to the currently recording stored state
    bool Execute(unsigned int storedStateId);           // execute the given stored state
};


