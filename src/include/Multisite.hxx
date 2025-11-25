//
//	Copyright (C) Trillium A Division of LTX 1994. All rights reserved.
//
//	Module: Multisite.hxx
//
//	Created: Don Organ  September 26, 1994
//
#ifndef MULTISITE_HXX
#define MULTISITE_HXX

#if !PHASE_SA_TOOLS

#include <stdio.h>
#include <tr_typedefs.h>
#ifndef TPA
#include <array_typedefs.hxx>
#endif

#include <primitives.h>
#include <include/ltx_std.h>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>


namespace UTL { class Sites; }

//
// ev_SiteNumber
//

typedef int ev_SiteNumber;
                        // Site numbers start at 1
const ev_SiteNumber ev_MaxSite = 1024;
const ev_SiteNumber ev_MaxLegacySite = 16;

extern ev_SiteNumber ev_MaxLoadedSite;

boolean ValidSite(ev_SiteNumber);
                        // True if between 1 and ev_MaxSite (inclusive)


                        // Use the following as symbolic values for
                        // ev_SiteNumbers 
const ev_SiteNumber ev_NoSite = (ev_MaxSite + 2);
                        // No site has been identified. Also indicates the
                        // end of a list of ev_SiteNumbers
const ev_SiteNumber ev_AllSites = (ev_MaxSite + 3);
const ev_SiteNumber ev_DisplayableSite = (ev_MaxSite + 4);
// At present ev_ActiveSites is used by PinAttr filter services only to represent all active sites.
const ev_SiteNumber ev_ActiveSites = (ev_MaxSite + 5);

class ev_CascadeSite;
class VIntArray;

union ev_SiteIndexT {
    int word;
    struct {
	BITFIELD2(
	    unsigned int words	: 27,
	    unsigned int bits	: 5
	)
    } sect;

    ev_SiteIndexT (int ival = 0) : word (ival) 	{ };
    operator int () const			{ return word; };
};

#define SiteArrayWords 		((ev_MaxSite + 31) / 32)         /* 32 bits per word */
#define SiteArrayBytes 		(SiteArrayWords * sizeof (int))
#define SiteInfoBuffSize	8192

#define ev_NumChildCascades	2
#define ev_NumParentCascades	2

class ev_SiteInfo {
    public:
	enum ev_SBFlags {
	    Initial 	= 0,
	    InIter 	= 0x1,			/* Site iterator active */
	    LDSite 	= 0x2,			/* Is this the TestProg Loaded site? */
	    SLSite 	= 0x4,			/* Is this the TestProg Selected site? */
	    ENSite 	= 0x8,			/* Is this the TestProg Enabled site? */
	    ACSite 	= 0x10,			/* Is this the TestProg Active site? */
	    OLDSite 	= 0x20,			/* Is this the TestProg Overall Loaded site? */
	    OSLSite 	= 0x40,			/* Is this the TestProg Overall Selected site? */
 	    TPSite 	= 0x7E			/* All of the previous four */
	};

	ev_SiteInfo (bool cascadeSite = true);
	ev_SiteInfo (const ev_SiteInfo &, bool cascadeSite = true);
	ev_SiteInfo (ev_SiteNumber);
	ev_SiteInfo (const ev_CascadeSite &);
    #ifdef PHASE_EXEC_LIB
    ev_SiteInfo (UTL::Sites const & unisonSites);
    #endif
	~ev_SiteInfo ();

	const ev_SiteInfo &operator=(const ev_SiteInfo &);
	const ev_SiteInfo &operator=(const ev_CascadeSite &);

    	int operator == (const ev_SiteInfo &) const;
    	int operator != (const ev_SiteInfo &) const;
        int operator > (const ev_SiteInfo &) const;
        int operator >= (const ev_SiteInfo &) const;
        int operator < (const ev_SiteInfo &) const;
        int operator <= (const ev_SiteInfo &) const;

    	const ev_SiteInfo &operator &= (const ev_SiteInfo &other);
    	const ev_SiteInfo &operator |= (const ev_SiteInfo &other);

    	ev_SiteInfo operator ~ () const;
    	ev_SiteInfo operator | (const ev_SiteInfo&) const;
    	ev_SiteInfo operator & (const ev_SiteInfo&) const;

	void SetSite (ev_SiteNumber); 		/* Resets all other sites. */
	void AddSite (ev_SiteNumber); 		/* No affect on other sites. */
	void RemoveSite (ev_SiteNumber); 	/* No affect on other sites. */
	void RemoveSiteCheck (ev_SiteNumber); 	/* Qualifies to current setting */

        // SetSite and return TRUE if it's changing
        // forceActive to set active sites regardless of loaded/selected/enabled sites
	boolean SiteChanging (ev_SiteNumber);
	boolean SiteChanging (const ev_SiteInfo &, bool forceActive = false);

	int NumberOfSites () const { return BT.NumSites; }
    	ev_SiteNumber GetMaxSite () const { return BT.MaxSite; }
    	ev_SiteNumber GetFirstValidSite () const;
    	boolean IsSiteSet (ev_SiteNumber) const;
    	boolean HasIntersection (const ev_SiteInfo &other) const;
    	ev_SiteNumber NextSite(ev_SiteIndexT &index) const; 	/* Get the next site number */
    	ev_SiteNumber NextSite(int &index) const; 		/* Get the next site number */
    	void SetSite (const ev_SiteInfo &); 	/* Resets all other sites. */
    	void AddSite (const ev_SiteInfo &); 	/* No affect on other sites (merges). */
	void RemoveSite (const ev_SiteInfo &); 	/* No affect on other sites. */

    	void DebugDump (FILE *fout = stderr, unsigned int indent = 0, const char* section = NULL) const;
	void dbx_DebugDump () const;
#if !TPA
    	const ev_SiteNumber* GetSiteList () const; 	/* terminated with ev_NoSite. */
#endif

	ev_SBFlags GetFlags () const;
	void Update ();

        void GetSiteBitMask(LWORD& sites, int arr_index = 0) const;
        void SetSiteBitMask(LWORD& sites, int arr_index = 0);

	const unsigned int *GetAllSiteBits(int &nwords) const;
	unsigned int GetSiteBits(int index = 0) const;
	void SetSiteBits(unsigned int val, int index = 0);
	void Reset();

    // tasatrya, SPR158552, 7/3/2015
    // ObjectArray needs for compilation
    int destroy( void ){ return 0; }

	friend class ev_CascadeSite;
    private:
    	unsigned int Arr[SiteArrayWords];	
	struct {
	    unsigned short Flags : 	10;
	    unsigned short NumSites :	11;
	    unsigned short MaxSite :	11;
	} BT;

        // SPR146034 - FlowNode SyncPoints support
        // New code in NewFlow_TRIL.cxx to support SyncPoints uses an ev_siteInfo
        // and need to call AddSite as well as make use of the copy ctor and operator=
        // There is code in these ev_SiteInfo functions that assumes it is an
        // ev_CascadeSite, casts it, and examines its parents/children.  So I added
        // this boolean and updated those functions to use it. Note that I was
        // concerned about changing existing behavior so the default in the
        // ctors of ev_SiteInfo is true and only my new consumer passes in false.
        bool isaCascadeSite;

#if !TPA
	static ev_SiteNumber InfoBuff[SiteInfoBuffSize];
	static int IBPtr;
	static ev_SiteNumber *GetBuff (int NumSites);		/* Will add space for and program terminating ev_NoSite */
#endif
    	void UpdateGlobals ();
    	void QualifySitesToParentSites();		// reduce sites to equal or subset of parent's sites.

    	void CopySite(const ev_SiteInfo &); // set sites without subset checking

    protected:
	ev_SiteInfo (ev_SBFlags);		/* Used by test program object */
};

extern ev_SiteInfo& GetActiveSites();
extern ev_SiteInfo& GetLoadedSites();

/* ***************************************************************************** */

class EV_TestProg;

class ev_CascadeSite : public ev_SiteInfo {
    public:
	ev_CascadeSite (ev_CascadeSite *child1 = NULL, ev_CascadeSite *child2 = NULL, ev_CascadeSite *parent1 = NULL, ev_CascadeSite *parent2 = NULL);
	ev_CascadeSite (const ev_CascadeSite &);
	ev_CascadeSite (const ev_SiteInfo &);
	~ev_CascadeSite ();

	ev_SiteInfo &GetSiteInfo ()		{ return *((ev_SiteInfo *) this); };

	friend class EV_TestProg;
	friend class ev_SiteInfo;
    private:
#ifdef TPA
    	ev_CascadeSite *ChildCascade[ev_NumChildCascades];	// dpendent
    	ev_CascadeSite *ParentCascade[ev_NumParentCascades];	// ancsetor
#else
    	ev_CascadeSitePtr ChildCascade[ev_NumChildCascades];	// dpendent
    	ev_CascadeSitePtr ParentCascade[ev_NumParentCascades];	// ancsetor
#endif
    
    ev_CascadeSite *GetChildCascade (int which);
    ev_CascadeSite *GetParentCascade (int which);
    ev_CascadeSite (ev_SBFlags, ev_CascadeSite *child1 = NULL, ev_CascadeSite *child2 = NULL, ev_CascadeSite *parent1 = NULL, ev_CascadeSite *parent2 = NULL);
};

class ev_SiteIterator	/* iterate a ev_SiteInfo to get the next site */
{
    public:
    	ev_SiteIterator (ev_SiteInfo *site);
    	ev_SiteIterator (const ev_SiteInfo& info);
    	~ev_SiteIterator ();
    
    	ev_SiteNumber Next ();
    	ev_SiteNumber Site () const;
    	ev_SiteNumber  Start ();
    	boolean Done () const;
        void Reset () ;    /* functions added to reset the iterator SPR 88245 */
        void Reset (const ev_SiteInfo &other);
#if !TPA
    	void DebugDump (FILE* file = stderr, unsigned int indent = 0);
#endif
    private:
	ev_SiteIndexT SiteIndex;
    	ev_SiteNumber site;
    	ev_SiteInfo SiteInfo;
};


typedef ev_SiteInfo ev_PackedSiteInfo;
typedef ev_SiteIterator ev_PackedSiteIterator;

inline void ev_SiteInfo::
GetSiteBitMask(LWORD& sites, int arr_index) const
{
    if (arr_index < SiteArrayWords)
    	sites = (LWORD)Arr[arr_index];
}

inline const unsigned int *ev_SiteInfo::
GetAllSiteBits(int &nwords) const
{
    nwords = SiteArrayWords;
    return Arr;
}

inline unsigned int ev_SiteInfo::
GetSiteBits(int index) const
{
    return ((index >= 0) && (index < SiteArrayWords)) ? Arr[index] : 0;
}

inline void ev_SiteInfo::
SetSiteBits(unsigned int val, int index)
{
    if ((index >= 0) && (index < SiteArrayWords)) {
	Arr[index] = val;
	Update();
    }
}

inline ev_SiteNumber ev_SiteIterator::
Next()
{
    site = SiteInfo.NextSite(SiteIndex);
    return site;
}

inline ev_SiteNumber ev_SiteIterator::
Start()
{
    SiteIndex.word = 0;
    return Next ();
}

inline boolean ev_SiteIterator::
Done() const
{
    return((boolean) (site == ev_NoSite));
}

inline ev_SiteNumber ev_SiteIterator::
Site() const
{
    return site;
}

#if !TPA && !defined(STAND_ALONE)
inline void ev_SiteIterator::
DebugDump(FILE* file, unsigned int indent)
{
    fprintf(file, "%sSiteIndex=%d, Site=%d\n", EV_NS(ev_Indent(indent)),
	    (int)SiteIndex,  (int)site);
    fprintf(file, "%sSiteInfo=\n", EV_NS(ev_Indent(indent)));
    SiteInfo.DebugDump(file, indent+2);
}
#endif

inline ev_SiteIterator::
ev_SiteIterator(ev_SiteInfo *info)
  : SiteIndex(0),
    site(ev_NoSite),
    SiteInfo(*info)
{
}

inline ev_SiteIterator::
ev_SiteIterator(const ev_SiteInfo& info)
  : SiteIndex(0),
    site(ev_NoSite),
    SiteInfo(info)
{
}

inline ev_SiteIterator::
~ev_SiteIterator()
{
    SiteIndex.word = 0;
    site      = ev_NoSite;
}

inline void ev_SiteIterator::
Reset()
{
     site      = ev_NoSite;
     SiteIndex.word = 0;
}

inline void ev_SiteIterator::
Reset(const ev_SiteInfo &other)
{
     site      = ev_NoSite;
     SiteIndex.word = 0;
     SiteInfo = other;
}

/* ***************************************************************************** */

#endif /* !PHASE_SA_TOOLS */


#ifndef UTL_COMMON_PAT_TYPES_h
#include <dev/UTLCommonPatTypes.h>
#endif



#endif

//
// Local Variables:
// c-file-style: "envision"
// End:
//
