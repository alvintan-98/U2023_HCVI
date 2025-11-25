//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_HeaderId.hxx
// Created: Jan 19, 2000
// Description:
//
// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif



#ifndef SAC_HEADERID_HXX
#define SAC_HEADERID_HXX

#define EVP_NULL_HEADER_ID	-1

class SAC_SignalHeader;
class SAC_HeaderId {
    private:
	int header_id;
    public:
	SAC_HeaderId ();
	SAC_HeaderId (const SAC_SignalHeader &);
	SAC_HeaderId (int id);
	SAC_HeaderId (const SAC_HeaderId & other);
	~SAC_HeaderId ();

	SAC_HeaderId & operator = (const SAC_HeaderId & other);

	SAC_SignalHeader *GetHeader () const;
	operator double () const;
	operator float () const;
	operator int () const;
	int operator == (const SAC_HeaderId & other) const;
	int operator != (const SAC_HeaderId & other) const;

	boolean Valid () const;
	void Zap ();

	static SAC_HeaderId Find (const SAC_SignalHeader &);
	static SAC_HeaderId Allocate (const SAC_SignalHeader &);
	static void Deallocate (const SAC_HeaderId &);
    };
inline SAC_HeaderId::SAC_HeaderId () : header_id (EVP_NULL_HEADER_ID)	{ };
inline SAC_HeaderId::SAC_HeaderId (int id) : header_id (id)		{ };
inline SAC_HeaderId &SAC_HeaderId::operator = (const SAC_HeaderId &other)	{ header_id = other.header_id; return *this; };
inline SAC_HeaderId::~SAC_HeaderId ()					{ header_id = EVP_NULL_HEADER_ID; };
inline SAC_HeaderId::operator double () const 				{ return double (header_id); };
inline SAC_HeaderId::operator float () const 				{ return float (header_id); };
inline SAC_HeaderId::operator int () const 				{ return header_id; };
inline int SAC_HeaderId::operator == (const SAC_HeaderId &other) const 	{ return header_id == other.header_id; };
inline int SAC_HeaderId::operator != (const SAC_HeaderId & other) const 	{ return header_id != other.header_id; };
inline boolean SAC_HeaderId::Valid () const 				{ return boolean (header_id >= 0); };
inline void SAC_HeaderId::Zap () 					{ header_id = EVP_NULL_HEADER_ID; };


/* ***************************************************************************** */

class SAC_HeaderIdArray : public VIntArray {
    public:
	SAC_HeaderIdArray (const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0);
        SAC_HeaderIdArray (const SAC_HeaderIdArray &other,
			  const ev_ShmDebugInfo &debugInfo) : VIntArray(other, debugInfo) {};
	SAC_HeaderId & operator[] (int index);
	const SAC_HeaderId & operator[] (int index) const; /* Added for C++3.0 Neela */
	SAC_HeaderId* GetArray();
};
inline SAC_HeaderIdArray::SAC_HeaderIdArray (const ev_ShmDebugInfo &debugInfo, int step, int start) : VIntArray (debugInfo, SAC_HeaderId (), step, start)	{ };
inline SAC_HeaderId &SAC_HeaderIdArray::operator[] (int index) 		{ return *(SAC_HeaderId *)&VIntArray::operator[] (index); };
inline const SAC_HeaderId &SAC_HeaderIdArray::operator[] (int index) 		const { return *(SAC_HeaderId *)&VIntArray::operator[] (index); }; /* Added for C++3.0  Neela */
inline SAC_HeaderId* SAC_HeaderIdArray::GetArray () 		{ return (SAC_HeaderId *)VIntArray::GetArray(); };



#define EV_WFTNameId_GROUP 0x00008000
#define EV_WFTNameId_MASK  0x00007FFF

//=================================================================================
// SAC_WFTNameId - This is the equivalent of the WFTNameId but for the 
// STAND_ALONE pattern compiler. Previous to this EV_WFTNameId was defined
// as an int for the stand alone compiler. This class only implemnts the 
// parts of EV_WFTNameId that are required by the STAND_ALONE compiler.
//=================================================================================
class SAC_WFTNameId {
public:

    SAC_WFTNameId (): name_index(-1)		{};
    SAC_WFTNameId (int id, boolean groupid = FALSE) : name_index(id)		{ if (groupid) name_index |= EV_WFTNameId_GROUP; };
    SAC_WFTNameId (const SAC_WFTNameId  &other)	: name_index(other.name_index)	{};

    //----------------------------------------------------------------------
    // Create a WFTNameId that contains a group of wftnameids. This object is
    // used for MultiState patterns. Note, the GetName and GetData methods will
    // return NULL for this type of id.
    //----------------------------------------------------------------------
    SAC_WFTNameId (int num_nameids, SAC_WFTNameId* nameids);

    bool Valid() { return (name_index >= 0); }

    int GetCpgid() { return 0; }

    //----------------------------------------------------------------------
    //----------------------------------------------------------------------
    operator int() const;

    //----------------------------------------------------------------------
    //----------------------------------------------------------------------
    SAC_WFTNameId&  operator= (const SAC_WFTNameId &);

    //----------------------------------------------------------------------
    //----------------------------------------------------------------------
    int operator==(const SAC_WFTNameId &) const;

    //----------------------------------------------------------------------
    //----------------------------------------------------------------------
    int operator!=(const SAC_WFTNameId &) const;

    //----------------------------------------------------------------------
    // Returns name of WFTNameId object if not a groupid, otherwise returns
    // NULL.
    //----------------------------------------------------------------------
    const char* GetName() const;

    //----------------------------------------------------------------------
    //----------------------------------------------------------------------
    int GetNameIdValue() const { return name_index; }

  private:
    int name_index;

  };

inline               SAC_WFTNameId::operator int() const	                    { return (name_index == -1)? name_index : (name_index&EV_WFTNameId_MASK); };
inline SAC_WFTNameId& SAC_WFTNameId::operator= (const SAC_WFTNameId &id)	    { name_index = id.name_index; return *this; };
inline int           SAC_WFTNameId::operator==(const SAC_WFTNameId &id) const { return boolean(name_index == id.name_index); }
inline int           SAC_WFTNameId::operator!=(const SAC_WFTNameId &id) const { return boolean(name_index != id.name_index); }


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

