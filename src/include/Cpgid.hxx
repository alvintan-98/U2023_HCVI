#ifndef CPGID_HXX
#define CPGID_HXX

#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#else

#include <tr_typedefs.h>
#include <PrimitiveArrays.hxx>
#include <EV_Attr.hxx>
#include <array_typedefs.hxx>

#endif // defined(STAND_ALONE)



class EVP_PatternGroup;
//class PatternLVPtr;

#define EVP_NULL_PGROUP_ID	-1

class EV_Cpgid {
    private:
	int header_id;

    public:
	EV_Cpgid ();
	EV_Cpgid (int id);
	~EV_Cpgid ();

	EV_Cpgid (const EV_Cpgid & other);
	operator int () const;
	EV_Cpgid & operator = (const EV_Cpgid & other);

	EVP_PatternGroup *GetPatternGroup () const;

	operator double () const;
	operator float () const;
	int operator == (const EV_Cpgid & other) const;
	int operator != (const EV_Cpgid & other) const;

	boolean Valid () const;
	void Zap ();

        //-----------------------------------------------------------------------------------------
        // returns the name of the common pattern group
        //-----------------------------------------------------------------------------------------
	const char* GetName() const;


#if !defined(STAND_ALONE)

	EV_Cpgid (const char* group_name, const ev_ShmDebugInfo &debugInfo);
	EV_Cpgid (const EVP_PatternGroup &);

	static EV_Cpgid Find (const EVP_PatternGroup &);
        void  Allocate (const char* group_name, const ev_ShmDebugInfo &debugInfo, boolean DMSD = FALSE);
	void Deallocate ();
	static EVP_PatternGroup *GetPatternGroup (const EV_Cpgid &);

		// This method adds a load variation dependent to the list in the pattern group.
		// This list allows the pattern group a way to notify any of its dependent patterns
		// when something changes. The return value is the number of depenedents.
		//-----------------------------------------------------------------------------------------
	int AddDependent(const PatternLVPtr &Load_var);

#endif // !defined(STAND_ALONE)
    };

inline EV_Cpgid::EV_Cpgid () : header_id (EVP_NULL_PGROUP_ID)	{ };
inline EV_Cpgid::EV_Cpgid (int id) : header_id (id)		{ };
inline EV_Cpgid::EV_Cpgid (const EV_Cpgid &other) : header_id (other.header_id)	{ };
inline EV_Cpgid &EV_Cpgid::operator = (const EV_Cpgid &other)	{ header_id = other.header_id; return *this; };
inline EV_Cpgid::~EV_Cpgid ()					{ header_id = EVP_NULL_PGROUP_ID; };
inline EV_Cpgid::operator double () const 			{ return double (header_id); };
inline EV_Cpgid::operator float () const 			{ return float (header_id); };
inline EV_Cpgid::operator int () const 				{ return header_id; };
inline int EV_Cpgid::operator == (const EV_Cpgid &other) const 	{ return header_id == other.header_id; };
inline int EV_Cpgid::operator != (const EV_Cpgid & other) const { return header_id != other.header_id; };
inline boolean EV_Cpgid::Valid () const 			{ return boolean (header_id >= 0); };
inline void EV_Cpgid::Zap () 					{ header_id = EVP_NULL_PGROUP_ID; };

#if !defined(STAND_ALONE)
inline EV_Cpgid::EV_Cpgid (const char* group_name, const ev_ShmDebugInfo &debugInfo) : header_id (EVP_NULL_PGROUP_ID)	{ Allocate(group_name,debugInfo); };
#endif // !defined(STAND_ALONE)


/* ***************************************************************************** */

class EV_CpgidArray : public IntArray {
    public:
	EV_CpgidArray (const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0);
	EV_Cpgid & operator[] (int index);

        //Solve of hiding the base class method with the new compiler workshop 6
        EV_Cpgid & operator[] (int index) const {
            return *(EV_Cpgid *)&IntArray::operator[] (index); };

        
};
inline EV_CpgidArray::EV_CpgidArray (const ev_ShmDebugInfo &debugInfo, int step, int start) : IntArray (debugInfo, EV_Cpgid (), step, start)	{ };
inline EV_Cpgid &EV_CpgidArray::operator[] (int index) 		{ return *(EV_Cpgid *)&IntArray::operator[] (index); };

/* ***************************************************************************** */

#endif
