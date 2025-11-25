#ifndef WFTHEADER_HXX
#define WFTHEADER_HXX

#include <tr_typedefs.h>
#include <PrimitiveArrays.hxx>

#define EVP_NULL_HEADER_ID	-1

class EVO_SignalHeader;
class EV_HeaderId {
    private:
	int header_id;
    public:
	EV_HeaderId ();
	EV_HeaderId (const EVO_SignalHeader &);
	EV_HeaderId (int id);
	EV_HeaderId (const EV_HeaderId & other);
	~EV_HeaderId ();

	EV_HeaderId & operator = (const EV_HeaderId & other);

	EVO_SignalHeader *GetHeader () const;
	operator double () const;
	operator float () const;
	operator int () const;
	int operator == (const EV_HeaderId & other) const;
	int operator != (const EV_HeaderId & other) const;

	boolean Valid () const;
	void Zap ();

	static EV_HeaderId Find (const EVO_SignalHeader &);
	static EV_HeaderId Allocate (const EVO_SignalHeader &);
	static EV_HeaderId Replace (const EVO_SignalHeader &, int);
	static void Deallocate (const EV_HeaderId &);
	static EVO_SignalHeader *GetHeader (const EV_HeaderId &);
    };
inline EV_HeaderId::EV_HeaderId () : header_id (EVP_NULL_HEADER_ID)	{ };
inline EV_HeaderId::EV_HeaderId (int id) : header_id (id)		{ };
inline EV_HeaderId &EV_HeaderId::operator = (const EV_HeaderId &other)	{ header_id = other.header_id; return *this; };
inline EV_HeaderId::~EV_HeaderId ()					{ header_id = EVP_NULL_HEADER_ID; };
inline EV_HeaderId::operator double () const 				{ return double (header_id); };
inline EV_HeaderId::operator float () const 				{ return float (header_id); };
inline EV_HeaderId::operator int () const 				{ return header_id; };
inline int EV_HeaderId::operator == (const EV_HeaderId &other) const 	{ return header_id == other.header_id; };
inline int EV_HeaderId::operator != (const EV_HeaderId & other) const 	{ return header_id != other.header_id; };
inline boolean EV_HeaderId::Valid () const 				{ return boolean (header_id >= 0); };
inline void EV_HeaderId::Zap () 					{ header_id = EVP_NULL_HEADER_ID; };

/* ***************************************************************************** */

class EV_HeaderIdArray : public IntArray {
    public:
	EV_HeaderIdArray (const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0);
        EV_HeaderIdArray (const EV_HeaderIdArray &other,
			  const ev_ShmDebugInfo &debugInfo) : IntArray(other, debugInfo) {};
	EV_HeaderId & operator[] (int index);
	const EV_HeaderId & operator[] (int index) const; /* Added for C++3.0 Neela */
	EV_HeaderId* GetArray();

        //Solve of hiding the base class method with the new compiler workshop 6
        EV_HeaderId* GetArray()const {
            return (EV_HeaderId *)IntArray::GetArray(); };
 
};
inline EV_HeaderIdArray::EV_HeaderIdArray (const ev_ShmDebugInfo &debugInfo, int step, int start) : IntArray (debugInfo, EV_HeaderId (), step, start)	{ };
inline EV_HeaderId &EV_HeaderIdArray::operator[] (int index) 		{ return *(EV_HeaderId *)&IntArray::operator[] (index); };
inline const EV_HeaderId &EV_HeaderIdArray::operator[] (int index) 		const { return *(EV_HeaderId *)&IntArray::operator[] (index); }; /* Added for C++3.0  Neela */
inline EV_HeaderId* EV_HeaderIdArray::GetArray () 		{ return (EV_HeaderId *)IntArray::GetArray(); };

/* ***************************************************************************** */

#endif
