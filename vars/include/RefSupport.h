#ifndef REF_SUPPORT_H
#define REF_SUPPORT_H
// ****************************** Unison ***************************************
// RefSupport.h
// Internal structured variable reference definitions
// ****************************** Unison ***************************************

#include <VarSupport.h>
#include <list>
#include <string>
#include <sstream>

// ***************************************************************************** 

enum UTL_SVREF_CONFIG {
    SVREF_RWITER_1D,				// Read/Write iterator on 1D configuration
    SVREF_RITER_1D,				// Read iterator on 1D configuration
    SVREF_RWITER_2D,				// Read/Write iterator on 2D configuration
    SVREF_RITER_2D,				// Read iterator on 2D configuration
    SVREF_RWITER_3D,				// Read/Write iterator on 3D configuration
    SVREF_RITER_3D,				// Read iterator on 3D configuration
    SVREF_RWITER_L,				// Read/Write iterator on std::list configuration
    SVREF_RITER_L,				// Read iterator on std::list configuration
    SVREF_RWITER_AO,				// Read/Write iterator on ArrayOf configuration
    SVREF_RITER_AO,				// Read iterator on ArrayOf configuration
    SVREF_RWITER_PIN,				// Read/Write iterator on UTL::PinML configuration
    SVREF_RITER_PIN				// Read iterator on UTL::PinML configuration

};

// ***************************************************************************** 
// utl_SVRHdr union is used to store the handle to the internal variables that
// is kept in the user variables. 

class utl_BasicRef;			// forward reference


union utl_SVRHdr {
    UTL::hdr_handle HD;					// actual handle as stored in user variables
    struct {
        utl_BasicRef *Ptr;			// pointer to internal variable
        UTL::SV_TYPE Type	: 6;		// variable type
        UTL_SVREF_CONFIG Cfg	: 4;		// variable configuration
	bool ReadOnly		: 1;		// is the reference read only?

        utl_BasicRef *& GetPtr()
        {
            return Ptr;
        }

        const utl_BasicRef * GetPtr() const
        {
            return Ptr;
        }
    } RD;

    struct IterType
    {
        utl_BasicVar * Ptr;
        UTL::Iter1DDataBase * Next, * Prev;
    } __attribute__((aligned));

    IterType Iter;

    utl_SVRHdr() : HD()
    {
    }

    utl_SVRHdr(UTL::SV_TYPE type, UTL_SVREF_CONFIG cfg, utl_BasicRef *ptr) : HD() 
    { 
	RD.Ptr = ptr; 
	RD.Type = type; 
	RD.Cfg = cfg; 
    }
    utl_SVRHdr(UTL::SV_TYPE type, UTL_SVREF_CONFIG cfg, const utl_BasicRef *ptr) : HD()
    { 
	RD.Ptr = (utl_BasicRef *)ptr; 
	RD.Type = type; 
	RD.Cfg = cfg; 
    }
    utl_SVRHdr(const UTL::hdr_handle & v1) : HD(v1)                         { }     
    static const utl_SVRHdr &GetHdr(const UTL::hdr_handle &hd)	{ return *((const utl_SVRHdr *)&hd); };
    static utl_SVRHdr &GetHdr(UTL::hdr_handle &hd)		{ return *((utl_SVRHdr *)&hd); };
};

template<class T> void InvalidateIterators(T & var);



template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG, class T> void ResetIterator(T & iter, bool forward, bool invalidate = false);
//template<class T> void DestroyIterator(T & iter);
template<class IT, class T> void SetupIterator(IT & iter, T & var, bool forward);

template<class T> inline utl_SVRHdr & GetRefHdr(T & ot) { return reinterpret_cast<utl_SVRHdr&>(ot); }
template<class T> inline const utl_SVRHdr & GetRefHdr(const T & ot) { return reinterpret_cast<const utl_SVRHdr&>(ot); }

// ***************************************************************************** 
// The utl_BasicRef is the base class used for all the internal references of
// structured variable.

class utl_BasicRef {
    public:
	utl_BasicRef(UTL::SV_TYPE type, UTL_SVREF_CONFIG config) : Type(type), Config(config), NCopys(1) { }
	utl_BasicRef(const utl_BasicRef &ot) : Type(ot.Type), Config(ot.Config), NCopys(1) { }
	virtual ~utl_BasicRef() 		{ }

	UTL::SV_TYPE GetType() const 		{ return Type; }
	UTL_SVREF_CONFIG GetConfig() const 	{ return Config; }
	virtual const UTL::StringS GetText() const = 0;
	virtual void Print() const  = 0;
	virtual void ParentChange() = 0;
	virtual void ParentDelete() = 0;

	int GetNumRCopys() const		{ return NCopys; }
	int IncCopys()				{ return ++NCopys; }
	int DecCopys()				{ if (NCopys == 1) { --NCopys; Reclaim(); return 0;} else return (NCopys > 0) ? --NCopys : 0; }
	void InitRefs()				{ NCopys = 1; }

	UTL::hdr_handle GetHandle(UTL::SV_TYPE type, UTL_SVREF_CONFIG cfg) const		{ utl_SVRHdr hd(type, cfg, this); return hd.HD; }
    protected:
	virtual void Reclaim() = 0;		// puts variable in save stack
	UTL::SV_TYPE Type;
	UTL_SVREF_CONFIG Config;
	int NCopys;				// number of smart copy variables pointing to me

	utl_BasicRef();				// disable default constructor
	utl_BasicRef &operator = (const utl_BasicRef &ot);
};

#endif		/* #ifndef REF_SUPPORT_H */
