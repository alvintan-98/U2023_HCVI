//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Don Organ
// Module: Multisite.cxx
// Created: Sep 26, 1994
// Description:
//

#include <string.h>
#include <TestProg.hxx>

#if defined (PHASE_EV_LIB) || defined (PHASE_EXEC_LIB)
#ifndef EVO_SYNCREFERENCE_HXX
#endif
#endif

#ifdef PHASE_EXEC_LIB
#endif

/***************************************************************************
		ev_SiteNumber
****************************************************************************/
boolean
ValidSite (ev_SiteNumber sn)
{
    return ((sn >= 1) && (sn <= ev_MaxSite)) ? ev_True : ev_False;
}

// added these for Multi_Type_Bodies.hxx to avoid including TestProg.hxx there   -Brune 10/2004
ev_SiteInfo& GetActiveSites()
{
	return EV_CURTP->GetActiveSites();
}
ev_SiteInfo& GetLoadedSites()
{
	return EV_CURTP->GetLoadedSites();
}



/***************************************************************************
		statics
 ***************************************************************************/

struct evS_SiteUpdateT {
    int NumSites;
    int MaxSite;
};
static struct evS_SiteUpdateT evS_SiteUpdate[] = {
    {        0,       ev_NoSite },    /*   0 */
    {        1,        1 },    /*   1 */
    {        1,        2 },    /*   2 */
    {        2,        2 },    /*   3 */
    {        1,        3 },    /*   4 */
    {        2,        3 },    /*   5 */
    {        2,        3 },    /*   6 */
    {        3,        3 },    /*   7 */
    {        1,        4 },    /*   8 */
    {        2,        4 },    /*   9 */
    {        2,        4 },    /*  10 */
    {        3,        4 },    /*  11 */
    {        2,        4 },    /*  12 */
    {        3,        4 },    /*  13 */
    {        3,        4 },    /*  14 */
    {        4,        4 },    /*  15 */
    {        1,        5 },    /*  16 */
    {        2,        5 },    /*  17 */
    {        2,        5 },    /*  18 */
    {        3,        5 },    /*  19 */
    {        2,        5 },    /*  20 */
    {        3,        5 },    /*  21 */
    {        3,        5 },    /*  22 */
    {        4,        5 },    /*  23 */
    {        2,        5 },    /*  24 */
    {        3,        5 },    /*  25 */
    {        3,        5 },    /*  26 */
    {        4,        5 },    /*  27 */
    {        3,        5 },    /*  28 */
    {        4,        5 },    /*  29 */
    {        4,        5 },    /*  30 */
    {        5,        5 },    /*  31 */
    {        1,        6 },    /*  32 */
    {        2,        6 },    /*  33 */
    {        2,        6 },    /*  34 */
    {        3,        6 },    /*  35 */
    {        2,        6 },    /*  36 */
    {        3,        6 },    /*  37 */
    {        3,        6 },    /*  38 */
    {        4,        6 },    /*  39 */
    {        2,        6 },    /*  40 */
    {        3,        6 },    /*  41 */
    {        3,        6 },    /*  42 */
    {        4,        6 },    /*  43 */
    {        3,        6 },    /*  44 */
    {        4,        6 },    /*  45 */
    {        4,        6 },    /*  46 */
    {        5,        6 },    /*  47 */
    {        2,        6 },    /*  48 */
    {        3,        6 },    /*  49 */
    {        3,        6 },    /*  50 */
    {        4,        6 },    /*  51 */
    {        3,        6 },    /*  52 */
    {        4,        6 },    /*  53 */
    {        4,        6 },    /*  54 */
    {        5,        6 },    /*  55 */
    {        3,        6 },    /*  56 */
    {        4,        6 },    /*  57 */
    {        4,        6 },    /*  58 */
    {        5,        6 },    /*  59 */
    {        4,        6 },    /*  60 */
    {        5,        6 },    /*  61 */
    {        5,        6 },    /*  62 */
    {        6,        6 },    /*  63 */
    {        1,        7 },    /*  64 */
    {        2,        7 },    /*  65 */
    {        2,        7 },    /*  66 */
    {        3,        7 },    /*  67 */
    {        2,        7 },    /*  68 */
    {        3,        7 },    /*  69 */
    {        3,        7 },    /*  70 */
    {        4,        7 },    /*  71 */
    {        2,        7 },    /*  72 */
    {        3,        7 },    /*  73 */
    {        3,        7 },    /*  74 */
    {        4,        7 },    /*  75 */
    {        3,        7 },    /*  76 */
    {        4,        7 },    /*  77 */
    {        4,        7 },    /*  78 */
    {        5,        7 },    /*  79 */
    {        2,        7 },    /*  80 */
    {        3,        7 },    /*  81 */
    {        3,        7 },    /*  82 */
    {        4,        7 },    /*  83 */
    {        3,        7 },    /*  84 */
    {        4,        7 },    /*  85 */
    {        4,        7 },    /*  86 */
    {        5,        7 },    /*  87 */
    {        3,        7 },    /*  88 */
    {        4,        7 },    /*  89 */
    {        4,        7 },    /*  90 */
    {        5,        7 },    /*  91 */
    {        4,        7 },    /*  92 */
    {        5,        7 },    /*  93 */
    {        5,        7 },    /*  94 */
    {        6,        7 },    /*  95 */
    {        2,        7 },    /*  96 */
    {        3,        7 },    /*  97 */
    {        3,        7 },    /*  98 */
    {        4,        7 },    /*  99 */
    {        3,        7 },    /* 100 */
    {        4,        7 },    /* 101 */
    {        4,        7 },    /* 102 */
    {        5,        7 },    /* 103 */
    {        3,        7 },    /* 104 */
    {        4,        7 },    /* 105 */
    {        4,        7 },    /* 106 */
    {        5,        7 },    /* 107 */
    {        4,        7 },    /* 108 */
    {        5,        7 },    /* 109 */
    {        5,        7 },    /* 110 */
    {        6,        7 },    /* 111 */
    {        3,        7 },    /* 112 */
    {        4,        7 },    /* 113 */
    {        4,        7 },    /* 114 */
    {        5,        7 },    /* 115 */
    {        4,        7 },    /* 116 */
    {        5,        7 },    /* 117 */
    {        5,        7 },    /* 118 */
    {        6,        7 },    /* 119 */
    {        4,        7 },    /* 120 */
    {        5,        7 },    /* 121 */
    {        5,        7 },    /* 122 */
    {        6,        7 },    /* 123 */
    {        5,        7 },    /* 124 */
    {        6,        7 },    /* 125 */
    {        6,        7 },    /* 126 */
    {        7,        7 },    /* 127 */
    {        1,        8 },    /* 128 */
    {        2,        8 },    /* 129 */
    {        2,        8 },    /* 130 */
    {        3,        8 },    /* 131 */
    {        2,        8 },    /* 132 */
    {        3,        8 },    /* 133 */
    {        3,        8 },    /* 134 */
    {        4,        8 },    /* 135 */
    {        2,        8 },    /* 136 */
    {        3,        8 },    /* 137 */
    {        3,        8 },    /* 138 */
    {        4,        8 },    /* 139 */
    {        3,        8 },    /* 140 */
    {        4,        8 },    /* 141 */
    {        4,        8 },    /* 142 */
    {        5,        8 },    /* 143 */
    {        2,        8 },    /* 144 */
    {        3,        8 },    /* 145 */
    {        3,        8 },    /* 146 */
    {        4,        8 },    /* 147 */
    {        3,        8 },    /* 148 */
    {        4,        8 },    /* 149 */
    {        4,        8 },    /* 150 */
    {        5,        8 },    /* 151 */
    {        3,        8 },    /* 152 */
    {        4,        8 },    /* 153 */
    {        4,        8 },    /* 154 */
    {        5,        8 },    /* 155 */
    {        4,        8 },    /* 156 */
    {        5,        8 },    /* 157 */
    {        5,        8 },    /* 158 */
    {        6,        8 },    /* 159 */
    {        2,        8 },    /* 160 */
    {        3,        8 },    /* 161 */
    {        3,        8 },    /* 162 */
    {        4,        8 },    /* 163 */
    {        3,        8 },    /* 164 */
    {        4,        8 },    /* 165 */
    {        4,        8 },    /* 166 */
    {        5,        8 },    /* 167 */
    {        3,        8 },    /* 168 */
    {        4,        8 },    /* 169 */
    {        4,        8 },    /* 170 */
    {        5,        8 },    /* 171 */
    {        4,        8 },    /* 172 */
    {        5,        8 },    /* 173 */
    {        5,        8 },    /* 174 */
    {        6,        8 },    /* 175 */
    {        3,        8 },    /* 176 */
    {        4,        8 },    /* 177 */
    {        4,        8 },    /* 178 */
    {        5,        8 },    /* 179 */
    {        4,        8 },    /* 180 */
    {        5,        8 },    /* 181 */
    {        5,        8 },    /* 182 */
    {        6,        8 },    /* 183 */
    {        4,        8 },    /* 184 */
    {        5,        8 },    /* 185 */
    {        5,        8 },    /* 186 */
    {        6,        8 },    /* 187 */
    {        5,        8 },    /* 188 */
    {        6,        8 },    /* 189 */
    {        6,        8 },    /* 190 */
    {        7,        8 },    /* 191 */
    {        2,        8 },    /* 192 */
    {        3,        8 },    /* 193 */
    {        3,        8 },    /* 194 */
    {        4,        8 },    /* 195 */
    {        3,        8 },    /* 196 */
    {        4,        8 },    /* 197 */
    {        4,        8 },    /* 198 */
    {        5,        8 },    /* 199 */
    {        3,        8 },    /* 200 */
    {        4,        8 },    /* 201 */
    {        4,        8 },    /* 202 */
    {        5,        8 },    /* 203 */
    {        4,        8 },    /* 204 */
    {        5,        8 },    /* 205 */
    {        5,        8 },    /* 206 */
    {        6,        8 },    /* 207 */
    {        3,        8 },    /* 208 */
    {        4,        8 },    /* 209 */
    {        4,        8 },    /* 210 */
    {        5,        8 },    /* 211 */
    {        4,        8 },    /* 212 */
    {        5,        8 },    /* 213 */
    {        5,        8 },    /* 214 */
    {        6,        8 },    /* 215 */
    {        4,        8 },    /* 216 */
    {        5,        8 },    /* 217 */
    {        5,        8 },    /* 218 */
    {        6,        8 },    /* 219 */
    {        5,        8 },    /* 220 */
    {        6,        8 },    /* 221 */
    {        6,        8 },    /* 222 */
    {        7,        8 },    /* 223 */
    {        3,        8 },    /* 224 */
    {        4,        8 },    /* 225 */
    {        4,        8 },    /* 226 */
    {        5,        8 },    /* 227 */
    {        4,        8 },    /* 228 */
    {        5,        8 },    /* 229 */
    {        5,        8 },    /* 230 */
    {        6,        8 },    /* 231 */
    {        4,        8 },    /* 232 */
    {        5,        8 },    /* 233 */
    {        5,        8 },    /* 234 */
    {        6,        8 },    /* 235 */
    {        5,        8 },    /* 236 */
    {        6,        8 },    /* 237 */
    {        6,        8 },    /* 238 */
    {        7,        8 },    /* 239 */
    {        4,        8 },    /* 240 */
    {        5,        8 },    /* 241 */
    {        5,        8 },    /* 242 */
    {        6,        8 },    /* 243 */
    {        5,        8 },    /* 244 */
    {        6,        8 },    /* 245 */
    {        6,        8 },    /* 246 */
    {        7,        8 },    /* 247 */
    {        5,        8 },    /* 248 */
    {        6,        8 },    /* 249 */
    {        6,        8 },    /* 250 */
    {        7,        8 },    /* 251 */
    {        6,        8 },    /* 252 */
    {        7,        8 },    /* 253 */
    {        7,        8 },    /* 254 */
    {        8,        8 },    /* 255 */
};

/* static unsigned32 BitMasks[] = {
    0x00000001, 0x00000002, 0x00000004, 0x00000008,
    0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800,
    0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000,
    0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000,
    0x10000000, 0x20000000, 0x40000000, 0x80000000
}; */

/* ***************************************************************************** */

ev_SiteInfo::
ev_SiteInfo (bool cascadeSite)
{
    isaCascadeSite = cascadeSite;
    BT.Flags = Initial;
    BT.NumSites = 0;
    BT.MaxSite = ev_NoSite;
    memset (Arr, char (0), sizeof (Arr));
}

/* ***************************************************************************** */

ev_SiteInfo::
ev_SiteInfo (const ev_SiteInfo &other, bool cascadeSite)
{
    isaCascadeSite = cascadeSite;
    BT.Flags = Initial;
    BT.NumSites = other.BT.NumSites;
    BT.MaxSite = other.BT.MaxSite;
    memcpy (Arr, other.Arr, sizeof (Arr));
}

/* ***************************************************************************** */

ev_SiteInfo::
ev_SiteInfo (ev_SBFlags flags) 
{
    isaCascadeSite = true;
    BT.Flags = flags; 
    BT.NumSites = 1;
    BT.MaxSite = 1;
    memset (Arr, char (0), sizeof (Arr));
    Arr[0] = 1; 	/* should default to site 1 enabled */
}

/* ***************************************************************************** */

ev_SiteInfo::
ev_SiteInfo (ev_SiteNumber num)
{ 
    isaCascadeSite = true;
    BT.Flags = Initial;
    BT.NumSites = 1;
    BT.MaxSite = ev_NoSite;
    memset (Arr, char (0), sizeof (Arr));
    if (ValidSite (num)) {
	int xsite = num - 1;
	Arr[xsite / 32] = 1 << (xsite % 32);
	BT.MaxSite = num;
    }
}

/* ***************************************************************************** */

ev_SiteInfo::
ev_SiteInfo (const ev_CascadeSite &other)
{
    *this = *((const ev_SiteInfo *)&other);
}

/* ***************************************************************************** */

#ifdef PHASE_EXEC_LIB
ev_SiteInfo::
ev_SiteInfo (UTL::Sites const & unisonSites)
    : Arr()
    , isaCascadeSite(true)
    , BT()
{
    BT.Flags = Initial;
    int maxSite = ev_NoSite;
    size_t count = 0;
    for (UTL::SiteIter si = unisonSites.Begin(); !si.End(); ++si)
    {
        ev_SiteNumber site { *si };
        if (ValidSite (site))
        {
            int xsite = site - 1;
            Arr[xsite / 32] |= 1 << (xsite % 32);
            if (site > maxSite)
                maxSite = site;
            ++count;
        }
    }
    BT.MaxSite = maxSite;
    BT.NumSites = count;
    Update();
}
#endif

/* ***************************************************************************** */

ev_SiteInfo::
~ev_SiteInfo ()
{
}

/* ***************************************************************************** */

const ev_SiteInfo &ev_SiteInfo::
operator = (const ev_SiteInfo &other)
{
    // Note - intentionally not chaning isaCascadeSite to match other
    // The basic type of this is not changing, only the site content is changing.

    BT.Flags &= TPSite;
    BT.NumSites = other.BT.NumSites;
    BT.MaxSite = other.BT.MaxSite;
    if (Arr != other.Arr)
        memcpy (Arr, other.Arr, sizeof (Arr));

    if (BT.Flags & TPSite) {
	// Ensure my sites are equal or subset of my parent's sites.
	QualifySitesToParentSites();
	Update();
	
        if (isaCascadeSite) {
          for (int ii=0; ii<ev_NumChildCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
	    if (cascade != NULL) {
		cascade -> GetSiteInfo () = other;
	    }
          }
	}
	UpdateGlobals ();
    }
    
    return *this;
}

/* ***************************************************************************** */

const ev_SiteInfo &ev_SiteInfo::
operator=(const ev_CascadeSite &other)
{
    *this = *((const ev_SiteInfo *)&other);
    return *this;
}

/* ***************************************************************************** */

int ev_SiteInfo::
operator == (const ev_SiteInfo &other) const
{
    for (int ii = 0; ii < SiteArrayWords; ii++)
	if (Arr[ii] != other.Arr[ii])
	    return FALSE;
    return TRUE;
}

/* ***************************************************************************** */

int ev_SiteInfo::
operator != (const ev_SiteInfo &other) const
{
    for (int ii = 0; ii < SiteArrayWords; ii++)
	if (Arr[ii] != other.Arr[ii])
	    return TRUE;
    return FALSE;
}

/* ***************************************************************************** */

int ev_SiteInfo::
operator > (const ev_SiteInfo &other) const
{
    for (int ii = 0; ii < SiteArrayWords; ii++)
	if ((Arr[ii] & ~other.Arr[ii]) != 0)
	    return TRUE;
    return FALSE;
}

/* ***************************************************************************** */

int ev_SiteInfo::
operator >= (const ev_SiteInfo &other) const
{
    int ii;
    for (ii = 0; ii < SiteArrayWords; ii++)
	if ((Arr[ii] & ~other.Arr[ii]) != 0)
	    return TRUE;
    for (ii = 0; ii < SiteArrayWords; ii++)
        if (Arr[ii] != other.Arr[ii])
            return FALSE;
    return TRUE;
}

/* ***************************************************************************** */

int ev_SiteInfo::
operator < (const ev_SiteInfo &other) const
{
    for (int ii = 0; ii < SiteArrayWords; ii++)
	if ((~Arr[ii] & other.Arr[ii]) != 0)
	    return TRUE;
    return FALSE;
}

/* ***************************************************************************** */

int ev_SiteInfo::
operator <= (const ev_SiteInfo &other) const
{
    int ii;
    for (ii = 0; ii < SiteArrayWords; ii++)
	if ((~Arr[ii] & other.Arr[ii]) != 0)
	    return TRUE;
    for (ii = 0; ii < SiteArrayWords; ii++)
        if (Arr[ii] != other.Arr[ii])
            return FALSE;
    return TRUE;
}

/* ***************************************************************************** */

const ev_SiteInfo &ev_SiteInfo::
operator &= (const ev_SiteInfo &other)
{
    for (int ii = 0; ii < SiteArrayWords; ii++)
	Arr[ii] &= other.Arr[ii];

    if (BT.Flags & TPSite) {
	// Ensure my sites are equal or subset of my parent's sites.
	QualifySitesToParentSites();
	Update();
	
	for (int ii=0; ii<ev_NumChildCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
	    if (cascade != NULL) {
		cascade -> GetSiteInfo () &= other;
	    }
	}
	UpdateGlobals ();
    }
    else {
	Update();
    }
    
    return *this;
}

/* ***************************************************************************** */

const ev_SiteInfo &ev_SiteInfo::
operator |= (const ev_SiteInfo &other)
{
    for (int ii = 0; ii < SiteArrayWords; ii++)
	Arr[ii] |= other.Arr[ii];

    if (BT.Flags & TPSite) {
	// Ensure my sites are equal or subset of my parent's sites.
	QualifySitesToParentSites();
	Update();
	
	for (int ii=0; ii<ev_NumChildCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
	    if (cascade != NULL) {
		cascade -> GetSiteInfo () |= other;
	    }
	}
	UpdateGlobals ();
    }
    else {
	Update();
    }

    
    return *this;
}

/* ***************************************************************************** */

ev_SiteInfo ev_SiteInfo::
operator ~ () const
{
    ev_SiteInfo temp;
    for (int ii = 0; ii < SiteArrayWords; ii++)
	temp.Arr[ii] = ~Arr[ii];
    temp.Update ();
    return temp;
}

/* ***************************************************************************** */

ev_SiteInfo ev_SiteInfo::
operator | (const ev_SiteInfo &other) const
{
    ev_SiteInfo temp;
    for (int ii = 0; ii < SiteArrayWords; ii++)
	temp.Arr[ii] = Arr[ii] | other.Arr[ii];
    temp.Update ();
    return temp;
}

/* ***************************************************************************** */

ev_SiteInfo ev_SiteInfo::
operator & (const ev_SiteInfo &other) const
{
    ev_SiteInfo temp;
    for (int ii = 0; ii < SiteArrayWords; ii++)
	temp.Arr[ii] = Arr[ii] & other.Arr[ii];
    temp.Update ();
    return temp;
}

/* ***************************************************************************** */

void ev_SiteInfo::
SetSite (ev_SiteNumber num)
{
    memset (Arr, char (0), sizeof (Arr));
    if (ValidSite (num)) {
	int xsite = num - 1;
	Arr[xsite / 32] = 1 << (xsite % 32);
	BT.MaxSite = num;
	BT.NumSites = 1;
    	if (BT.Flags & TPSite) {
	    // Ensure my sites are equal or subset of my parent's sites.
	    QualifySitesToParentSites();
	    Update();
	
	    for (int ii=0; ii<ev_NumChildCascades; ii++) {
		ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
		if (cascade != NULL)
		    cascade -> SetSite (num);
	    }
	    UpdateGlobals ();
	}
    }
}

/* ***************************************************************************** */

void ev_SiteInfo::
QualifySitesToParentSites ()
{
    // Reduce My Arr to my parents.
    if (isaCascadeSite  &&  (BT.Flags & TPSite)) {
	for (int ii=0; ii<ev_NumParentCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetParentCascade (ii); 	/* Dangerous, this is an upcast */
	    if (cascade != NULL) {
		int num_words = 0;
		const unsigned int *parent_arr = cascade->GetAllSiteBits(num_words);
		for (int jj=0; jj<num_words; jj++) {
		    Arr[jj] &= parent_arr[jj];
		}	
	    }
	}
    }
}

/* ***************************************************************************** */

void ev_SiteInfo::
Update ()
{
    // Reset the number of sites
    BT.NumSites = 0;

    // Start with bit offset of 0
    int offset = 0;
    
    // Iterate through the "words" (32bit)
    for (int ii = 0; ii < SiteArrayWords; ii++) {

	// Get the first 32bits from the site array
	unsigned int temp = Arr[ii];

	// Iterate through the bytes
	for (int zz = 0; zz < 4; zz++, offset += 8, temp >>= 8 ) {

	    // Get the lowest 8bits
	    unsigned int index = temp & 0xff;
	    
	    // Get the number of sites from the lookup table
	    BT.NumSites += evS_SiteUpdate[index].NumSites;

	    // Compute the max site by addint the offset (bits before us)
	    int max_site = evS_SiteUpdate[index].MaxSite + offset;

	    // If it is valid, set our max site accordingly
	    if (max_site <= ev_MaxSite)
		BT.MaxSite = max_site;
	}
    }
}

/* ***************************************************************************** */

void ev_SiteInfo::
AddSite (ev_SiteNumber num)
{
    if (ValidSite (num)) {
        int site = num - 1;

        auto & arrVal = Arr[site / 32];
        auto siteVal = (1 << (site % 32));

        // If the site is alredy set, do nothing
        if (arrVal & siteVal)
            return;

        arrVal |= siteVal;

        if (BT.Flags & TPSite) {
            // Ensure my sites are equal or subset of my parent's sites.
            QualifySitesToParentSites();
            Update();

            if (isaCascadeSite) {
                for (int ii=0; ii<ev_NumChildCascades; ii++) {
                    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
                    if (cascade != NULL)
                        cascade -> AddSite (num);
                }
            }
            UpdateGlobals ();
        }
        else {
            // if we added a new max site, or the site list was empty (ie. max site initialized to max site + 2)
            // Set the max site to the added one, preventing the need to call Update
            if (num > BT.MaxSite || !BT.NumSites)
                BT.MaxSite = num;
            BT.NumSites += 1;
        }
    }
}

/* ***************************************************************************** */

void ev_SiteInfo::
RemoveSite (ev_SiteNumber num)
{
    if (ValidSite (num)) {
	int site = num - 1;
	Arr[site / 32] &= ~(1 << (site % 32));

    	if (BT.Flags & TPSite) {
	    // Ensure my sites are equal or subset of my parent's sites.
	    QualifySitesToParentSites();
	    Update();
	
	    for (int ii=0; ii<ev_NumChildCascades; ii++) {
		ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
		if (cascade != NULL)
		    cascade -> RemoveSite (num);
	    }
	    UpdateGlobals ();
	}
	else {
	    Update();
	}
    }
}

/* ***************************************************************************** */
// This routine is the same as RemoveSite with the exception that it first qualifies
// the need to remove the site before doing the action.The action on the Cascadable
// sites starts a dirty system off that in the IMA application we do not want. At this
// time we determined it too risky to change the RemoveSite behavior even though common
// sense indicates that this fix should be applied to RemoveSite. Because the dirty
// notification is involved, it is impossible to rationalize the risk as low. So we
// implemented this routine. 

void ev_SiteInfo::
RemoveSiteCheck (ev_SiteNumber num)
{
    if (ValidSite (num) && IsSiteSet (num)) {
	int site = num - 1;
	Arr[site / 32] &= ~(1 << (site % 32));

    	if (BT.Flags & TPSite) {
	    // Ensure my sites are equal or subset of my parent's sites.
	    QualifySitesToParentSites();
	    Update();
	
	    for (int ii=0; ii<ev_NumChildCascades; ii++) {
		ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
		if (cascade != NULL)
		    cascade -> RemoveSiteCheck (num);
	    }
	    UpdateGlobals ();
	}
	else {
	    Update();
	}
    }
}

/* ***************************************************************************** */

ev_SiteNumber ev_SiteInfo::
GetFirstValidSite () const
{
    ev_SiteNumber first_valid_site = 1; // Defaults to site 1
    bool found = false;
    for (int ii = 0; ((ii < SiteArrayWords) && (found == false)); ii++) {
	if (Arr[ii] != 0) {
	    for (int zz = 0; ((zz < 32) && (found == false)); zz++) {
		if (Arr[ii] & (1 << zz)) {
		    found = true;
		    first_valid_site = ev_SiteNumber ((ii * 32) + zz + 1);
		} // if (Arr[ii] & (1 << zz))
	    } // for (int zz = 0; ...)
	} // if (Arr[ii] != 0)
    } // for (int ii = 0; ...)
    return (first_valid_site);
} // ev_SiteInfo::GetFirstValidSite ()

/* ***************************************************************************** */

boolean ev_SiteInfo::
IsSiteSet (ev_SiteNumber num) const
{
    if (ValidSite (num)) {
	int site = num - 1;
	return boolean ((Arr[site / 32] & (1 << (site % 32))) != 0);
    }
    return FALSE;
}

/* ***************************************************************************** */

boolean ev_SiteInfo::
HasIntersection (const ev_SiteInfo &other) const
{
    for (int ii = 0; ii < SiteArrayWords; ii++)
	if (Arr[ii] & other.Arr[ii])
	    return TRUE;
    return FALSE;
}

/* ***************************************************************************** */

ev_SiteNumber ev_SiteInfo::NextSite(ev_SiteIndexT &index) const
{
    while (index.sect.words < SiteArrayWords)
    {
        unsigned32 data = Arr[index.sect.words] >> index.sect.bits;

        while (data)
        {
            // Sites are indexed from 1, so increment before returning
            ++index.word;

            if (data & 1)
                return index.word;
            else
                data >>= 1;
        }

        // Move to the start of the next word
        index.sect.bits = 0;
        index.sect.words++;
    }

    index.word = 0;
    return ev_NoSite;
}

/* ***************************************************************************** */

ev_SiteNumber ev_SiteInfo::NextSite(int &int_index) const
{
    ev_SiteIndexT index(int_index);
    ev_SiteNumber result = NextSite(index);

    int_index = index;
    return result;
}

/* ***************************************************************************** */
void ev_SiteInfo::
SetSite (const ev_SiteInfo &other)
{
    CopySite(other);

    if (BT.Flags & TPSite) {
	// Ensure my sites are equal or subset of my parent's sites.
	QualifySitesToParentSites();
	Update();
	
	for (int ii=0; ii<ev_NumChildCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
	    if (cascade != NULL)
		cascade -> SetSite (other);
	}
	UpdateGlobals ();
    }
}

void ev_SiteInfo::CopySite(const ev_SiteInfo &other)
{
    memcpy(Arr, other.Arr, sizeof(Arr));
    BT.MaxSite  = other.BT.MaxSite;
    BT.NumSites = other.BT.NumSites;
}

/* ***************************************************************************** */

void ev_SiteInfo::
AddSite (const ev_SiteInfo &other)
{
   for (int ii = 0; ii < SiteArrayWords; ii++)
	Arr[ii] |= other.Arr[ii];

    if (BT.Flags & TPSite) {
	// Ensure my sites are equal or subset of my parent's sites.
	QualifySitesToParentSites();
	Update();
	
	for (int ii=0; ii<ev_NumChildCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
	    if (cascade != NULL)
		cascade -> AddSite (other);
	}
	UpdateGlobals ();
    }
    else {
	Update();
    }
}

/* ***************************************************************************** */

void ev_SiteInfo::
RemoveSite (const ev_SiteInfo &other)
{
    for (int ii = 0; ii < SiteArrayWords; ii++)
	Arr[ii] &= ~other.Arr[ii];

    if (BT.Flags & TPSite) {
	// Ensure my sites are equal or subset of my parent's sites.
	QualifySitesToParentSites();
	Update();
	
	for (int ii=0; ii<ev_NumChildCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
	    if (cascade != NULL)
		cascade -> RemoveSite (other);
	}
	UpdateGlobals ();
    }
    else {
	Update();
    }
}

/* ***************************************************************************** */

boolean ev_SiteInfo::
SiteChanging (ev_SiteNumber num)
{
    if (ValidSite (num)) {
        int site = num - 1;
	int word = site / 32;
	boolean ret = FALSE;
	for (int ii = 0; ii < SiteArrayWords; ii++) {
	    if (ii == word) {
        	if (Arr[word] != (1 << (site % 32))) {
		    ret = TRUE;
		    break;
		}
	    }
	    else if (Arr[ii] != 0) {
		ret = TRUE;
		break;
	    }
	}
	if (ret)
	    SetSite (num);
	return ret;
    }
    return FALSE;
}

/* ***************************************************************************** */

boolean ev_SiteInfo::
SiteChanging (const ev_SiteInfo &other, bool forceActive)
{
    boolean ret = FALSE; 
    for (int ii = 0; ii < SiteArrayWords; ii++) {
	if (Arr[ii] != other.Arr[ii]) {
	    ret = TRUE;
	    break;
	}
    }
    if (ret)
        if (forceActive && BT.Flags == ACSite)
            CopySite(other);
        else
	    SetSite(other);
    return ret;
}

/* ***************************************************************************** */

void ev_SiteInfo::
DebugDump (FILE *fout, unsigned indent, const char*) const
{
    fprintf (fout, "%sev_SiteInfo::DebugDump(), NumSites %d, MaxSite %d, this=%0*tx\n", EV_NS(ev_Indent (indent)), 
		BT.NumSites, BT.MaxSite, int(sizeof(this)<<1), (uintptr_t)this);//32_to_64 porting
	fprintf (fout, "%s  ", EV_NS(ev_Indent (indent)));
	for (int ii = 0; ii < SiteArrayWords; ii++) {
	    for (int zz = 0; zz < 32; zz++) {
		if (Arr[ii] & (1 << zz))
		    fprintf (fout, "T");
		else
		    fprintf (fout, "f");
	    }
	    fprintf (fout, " ");
   	}
	fprintf (fout, "\n");
}

/* ***************************************************************************** */

void ev_SiteInfo::
dbx_DebugDump () const
{
    DebugDump ();
}

/* ***************************************************************************** */


const ev_SiteNumber* ev_SiteInfo::
GetSiteList () const
{
    static const unsigned int WordMask[] = { 0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
                                             0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
                                             0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
                                             0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000 };
    //char buff[(ev_MaxSite+2) * sizeof (ev_SiteNumber)];
    //buff[BT.NumSites * sizeof (ev_SiteNumber)] = '\0';
    ev_SiteNumber *SArr = GetBuff (BT.NumSites);
    int counter = 0;
    int words2check = (BT.MaxSite + 32) >> 5;	// Add 1 for MaxSite and 31 for 32 bit truncate by right shift
    for (int ii = 0; ii < words2check; ii++) {
	if (Arr[ii] != 0) {
	    for (int zz = 0; zz < EV_DIM(WordMask); zz++) 
		if (Arr[ii] & WordMask[zz])
		   SArr[counter++] = ev_SiteNumber ((ii * 32) + zz + 1); 
	}
    }
    return SArr;
}

/* ***************************************************************************** */


void ev_SiteInfo::
UpdateGlobals ()
{
    if (BT.Flags & TPSite) {
	if (BT.Flags & LDSite) {
	    EV_CURTP -> SetChangeFlags (EVG_LOADED_SITE_CHANGE); 
	}
	else if (BT.Flags & OSLSite) {
	    EV_CURTP -> SetNextSerial (-1);
	}
    }
}

/* ***************************************************************************** */


void ev_SiteInfo::
Reset ()
{
    BT.Flags &= TPSite;
    BT.NumSites = 0;
    BT.MaxSite = ev_NoSite;
    memset (Arr, char (0), sizeof (Arr));
    
    if (BT.Flags & TPSite) {
	for (int ii=0; ii<ev_NumChildCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);	/* Dangerous, this is an upcast */
	    if (cascade != NULL) {
		cascade -> Reset();
	    }
	}
	UpdateGlobals ();
    }
    BT.Flags = Initial;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

ev_CascadeSite::
ev_CascadeSite (ev_CascadeSite *child1, ev_CascadeSite *child2, ev_CascadeSite *parent1, ev_CascadeSite *parent2) : 
    ev_SiteInfo ()
{
    ChildCascade[0] = child1;
    ChildCascade[1] = child2;
    ParentCascade[0] = parent1;
    ParentCascade[1] = parent2;
}

/* ***************************************************************************** */

ev_CascadeSite::
ev_CascadeSite (const ev_CascadeSite &other) : 
    ev_SiteInfo (other)
{
    ChildCascade[0] = (ev_CascadeSite*)NULL;
    ChildCascade[1] = (ev_CascadeSite*)NULL;
    ParentCascade[0] = (ev_CascadeSite*)NULL;
    ParentCascade[1] = (ev_CascadeSite*)NULL;
}

/* ***************************************************************************** */

ev_CascadeSite::
ev_CascadeSite (const ev_SiteInfo &other) : 
    ev_SiteInfo (other)
{
    ChildCascade[0] = (ev_CascadeSite*)NULL;
    ChildCascade[1] = (ev_CascadeSite*)NULL;
    ParentCascade[0] = (ev_CascadeSite*)NULL;
    ParentCascade[1] = (ev_CascadeSite*)NULL;
}

/* ***************************************************************************** */

ev_CascadeSite::
~ev_CascadeSite ()
{
}


/* ***************************************************************************** */

ev_CascadeSite *ev_CascadeSite::
GetChildCascade (int which)
{
    if ((which >= ev_NumChildCascades) || (which < 0)) return NULL;
    return  ChildCascade[which].dref ();
}


/* ***************************************************************************** */

ev_CascadeSite *ev_CascadeSite::
GetParentCascade (int which)
{
    if ((which >= ev_NumParentCascades) || (which < 0)) return NULL;
    return  ParentCascade[which].dref ();
}

/* ***************************************************************************** */

ev_CascadeSite::
ev_CascadeSite (ev_SiteInfo::ev_SBFlags flags, ev_CascadeSite *child1, ev_CascadeSite *child2, ev_CascadeSite *parent1, ev_CascadeSite *parent2) : 
    ev_SiteInfo (flags)
{
    ChildCascade[0] = child1;
    ChildCascade[1] = child2;
    ParentCascade[0] = parent1;
    ParentCascade[1] = parent2;
}

/* ***************************************************************************** */

ev_SiteNumber *ev_SiteInfo::
GetBuff (int NumSites)
{
    if ((NumSites >= 0) && (NumSites <= ev_MaxSite)) {
    	if (((IBPtr + NumSites + 1) >= SiteInfoBuffSize) || (IBPtr < 0))
	    IBPtr = 0;
    	ev_SiteNumber *ret = &InfoBuff[IBPtr];
    	IBPtr += (NumSites + 1);
    	InfoBuff[IBPtr - 1] = ev_NoSite;
	return ret;
    }
    return NULL;
}


/* ***************************************************************************** */

void ev_SiteInfo::
SetSiteBitMask(LWORD& sites, int arr_index)
{
    tr_assert(arr_index < SiteArrayWords);
    Arr[arr_index] = (int)sites;
    if (BT.Flags & TPSite) {
	// Ensure my sites are equal or subset of my parent's sites.
	QualifySitesToParentSites();
	Update();
	
	for (int ii=0; ii<ev_NumChildCascades; ii++) {
	    ev_CascadeSite *cascade = ((ev_CascadeSite *) this) -> GetChildCascade (ii);   /* Dangerous, this is an upcast */
	    if (cascade != NULL)
		cascade -> SetSiteBitMask (sites, arr_index);
	}
        UpdateGlobals ();	
    }
}

/* ***************************************************************************** */
