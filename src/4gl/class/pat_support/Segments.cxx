/* *****************************************************************************
   File:	        Segments.cxx
   Created:	        04-15-2003  Henk Zantman
   Purpose:	        Source file for Segment related objects

   ***************************************************************************** */

#ifndef EV_SEGMENT_HXX
#endif

#if defined (PHASE_EV_COM)

#ifndef TESTPROG_HXX
#endif

#ifndef TESTPROG_TRIL_HXX
#include <TestProg_TRIL.hxx>
#endif

#endif // #if defined (PHASE_EV_COM)

/* ***************************************************************************** */
/* ***************************************************************************** */

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Class : ev_SegmentConfig (Non-tester specific method implementation) definitions
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

ev_SegmentConfig::
ev_SegmentConfig () : 
    VSegmentId (EVr_PT_SINGLE_SEGMENT_VSEGID),
    Site (0),
    ContainsMsd(FALSE)
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] = 0;
}

/* ***************************************************************************** */

ev_SegmentConfig::
ev_SegmentConfig (unsigned32 other_data[ev_NumSegmentWords], int id) :
    VSegmentId (id),
    Site (0),
    ContainsMsd(FALSE)
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] = other_data[ii];
}

/* ***************************************************************************** */

ev_SegmentConfig::
ev_SegmentConfig (const ev_SegmentConfig &other) : 
    VSegmentId (other.VSegmentId),
    Site (other.Site),
    ContainsMsd(other.ContainsMsd)
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] = other.data[ii];
}

/* ***************************************************************************** */

ev_SegmentConfig::
~ev_SegmentConfig ()
{
    VSegmentId = EVr_PT_SINGLE_SEGMENT_VSEGID;
    Site = 0;
    ContainsMsd = FALSE;
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] = 0;
}

/* ***************************************************************************** */

ev_SegmentConfig &ev_SegmentConfig::
operator = (const ev_SegmentConfig &other)
{
    VSegmentId = other.VSegmentId;
    Site = other.Site;
    ContainsMsd = other.ContainsMsd;
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] = other.data[ii];
    return (*this);
}

/* ***************************************************************************** */

ev_SegmentConfig ev_SegmentConfig::
operator | (const ev_SegmentConfig &other)
{
    unsigned32 tmp[ev_NumSegmentWords];
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	tmp[ii] = data[ii] | other.data[ii];
    return ev_SegmentConfig (tmp);
}

/* ***************************************************************************** */

ev_SegmentConfig ev_SegmentConfig::
operator ^ (const ev_SegmentConfig &other)
{
    unsigned32 tmp[ev_NumSegmentWords];
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	tmp[ii] = data[ii] ^ other.data[ii];
    return ev_SegmentConfig (tmp);
}

/* ***************************************************************************** */

ev_SegmentConfig ev_SegmentConfig::
operator & (const ev_SegmentConfig &other)
{
    unsigned32 tmp[ev_NumSegmentWords];
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	tmp[ii] = data[ii] & other.data[ii];
    return ev_SegmentConfig (tmp);
}

/* ***************************************************************************** */

ev_SegmentConfig &ev_SegmentConfig::
operator |= (const ev_SegmentConfig &other)
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] |= other.data[ii]; 
    return *this;
}

/* ***************************************************************************** */

ev_SegmentConfig &ev_SegmentConfig::
operator &= (const ev_SegmentConfig &other)
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] &= other.data[ii]; 
    return *this;
}

/* ***************************************************************************** */

ev_SegmentConfig &ev_SegmentConfig::
operator ^= (const ev_SegmentConfig &other)
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] ^= other.data[ii]; 
    return *this;
}


/* ***************************************************************************** */

void ev_SegmentConfig::
SetVirtualSegmentID (int vseg_id)
{
    VSegmentId = vseg_id;
}

/* ***************************************************************************** */

int ev_SegmentConfig::
GetVirtualSegmentID () const
{
    return (VSegmentId);
}

/* ***************************************************************************** */

void ev_SegmentConfig::
SetSite (int site)
{
    if ((site < 0) || (site > ev_MaxSite)) {
	// site < 0 or > ev_MaxSite, would mean invalid site context. Change them to 0 to indicate all sites context.
	// Note : Valid sites start at 1.
	site = 0;
    } // if ((site < 0) || ...)
    Site = site;
}

/* ***************************************************************************** */

int ev_SegmentConfig::
GetSite () const
{
    return (Site);
}

/* ***************************************************************************** */

boolean ev_SegmentConfig::
operator == (const ev_SegmentConfig &other) const
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++) {
	if (data[ii] != other.data[ii]) {
	    return FALSE;
	}
    }
    return TRUE;
}

/* ***************************************************************************** */

boolean ev_SegmentConfig::
operator != (const ev_SegmentConfig &other) const
{
    return ((*this == other) ? FALSE : TRUE);
}

/* ***************************************************************************** */

boolean ev_SegmentConfig::
operator && (const ev_SegmentConfig &other) const
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++) {
	if ((data[ii] & other.data[ii]) != 0) {		// means overlap of board bits
	    return TRUE;
	}
    }
    return FALSE;
}

/* ***************************************************************************** */

boolean ev_SegmentConfig::
operator || (const ev_SegmentConfig &other) const
{
    for (int ii=0; ii<ev_NumSegmentWords; ii++) {
	if ((data[ii] != 0) || (other.data[ii] != 0)) {
	    return TRUE;
	}
    }
    return FALSE;
}

/* ***************************************************************************** */

void ev_SegmentConfig::
GetCards (int *cards, int &num_cards) const
{
    num_cards = 0;
    if (cards != NULL) {
	int card = 0;
	for (int ii=0; ii<ev_NumSegmentWords; ii++) {
	    int lword = data[ii];
	    if (lword != 0) {
		card = ev_NumBitsPerWord * ii;
		for (int jj=0; jj<ev_NumBitsPerWord; jj++) {
		    if (lword & (1<<jj)) {
			cards[num_cards++] = (card+jj) * MIN_PINS_PER_SEGMENT;
		    }
		}
	    }
	}
    }
}

/* ***************************************************************************** */

void ev_SegmentConfig::
GetNumSegmentBits (int *bits_array, int &num_bits) const
{
    num_bits = 0;
    if (bits_array != NULL) {
	for (int ii=0; ii<ev_NumSegmentWords; ii++) {
	    int lword = data[ii];
	    if (lword != 0) {
		int starting_bit_number = ev_NumBitsPerWord * ii;
		for (int jj=0; jj<ev_NumBitsPerWord; jj++) {
		    if (lword & (1<<jj)) {
			bits_array[num_bits++] = starting_bit_number + jj;
		    }
		}
	    }
	}
    }
}

/* ***************************************************************************** */

void ev_SegmentConfig::
Clear ()
{ 
    for (int ii=0; ii<ev_NumSegmentWords; ii++) 
	data[ii] = 0; 
    VSegmentId = EVr_PT_SINGLE_SEGMENT_VSEGID;
    Site = 0;
}

/* ***************************************************************************** */

void ev_SegmentConfig::
Set (int bit)
{
    if ((bit >= 0) && (bit < ev_MaxSegmentBits)) {
	data[bit / ev_NumBitsPerWord] |= (0x1 << (bit % ev_NumBitsPerWord));
    } // if ((bit >= 0) && ...)
}

/* ***************************************************************************** */

boolean ev_SegmentConfig::
Get (int bit) const
{
    if ((bit >= 0) && (bit < ev_MaxSegmentBits)) {
	return ((data[bit / ev_NumBitsPerWord] & (0x1 << (bit % ev_NumBitsPerWord))) ? TRUE : FALSE);
    } // if ((bit >= 0) && ...)
    return FALSE;
}

/* ***************************************************************************** */

void ev_SegmentConfig::
DebugDump (FILE *fout, unsigned int indent) const 
{
    fprintf (fout, "%sev_SegmentConfig::DebugDump() %08X:%08X, VirtualSegmentID: %d, Site: %d\n", 
	     EV_NS(ev_Indent (indent)), data[1], data[0], 
	     VSegmentId, Site);
    fprintf (fout, "%s  666655555555554444444444333333333322222222221111111111           \n", EV_NS(ev_Indent (indent)));
    fprintf (fout, "%s  3210987654321098765432109876543210987654321098765432109876543210 \n", EV_NS(ev_Indent (indent)));
    fprintf (fout, "%s  ", EV_NS(ev_Indent (indent)));

    for (int ii=(ev_MaxSegmentBits-1); ii>=0; ii--)
	if (Get(ii))
	    fprintf (fout, "|");
	else
	    fprintf (fout, ".");

    fprintf (fout, "\n");
}

/* ***************************************************************************** */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* ev_VSegmentInfo_struct definitions
 * ***************************************************************************** */

ev_VSegmentInfo_struct::
ev_VSegmentInfo_struct () :
    NumSegments (0),
    HardwareMultisiteFlag (false)
{
    Clear ();
} // ev_VSegmentInfo_struct::ev_VSegmentInfo_struct ()

/* ***************************************************************************** */

void ev_VSegmentInfo_struct::
Clear ()
{
    HardwareMultisiteFlag = false;
    NumSegments = 0;
    for (int index = 0; index < ev_MaxSegment; index++) {
	VSegmentIds[index] = EVr_PT_INVALID_VSEGID;
    } // for (int index = 0; ...)
} // ev_VSegmentInfo_struct::Clear ()

/* ***************************************************************************** */

int32 ev_VSegmentInfo_struct::
NumVSegmentIds () const
{
    return (NumSegments);
} // ev_VSegmentInfo_struct::NumVSegmentIds ()

/* ***************************************************************************** */

int32 ev_VSegmentInfo_struct::
operator[] (int index) const
{
    if ((index >= 0) && (index < NumSegments)) {
	return (VSegmentIds[index]);
    } // if ((index >= 0) && ...)
    return (EVr_PT_INVALID_VSEGID);
} // ev_VSegmentInfo_struct::operator[]

/* ***************************************************************************** */

bool ev_VSegmentInfo_struct::
HasHardwareMultisite () const
{
    return (HardwareMultisiteFlag);
} // ev_VSegmentInfo_struct::HasHardwareMultisite () 

/* ***************************************************************************** */

bool ev_VSegmentInfo_struct::
operator== (const ev_VSegmentInfo_struct &other) const
{
    bool return_value = true;
    if ((HardwareMultisiteFlag == other.HardwareMultisiteFlag) && (NumSegments == other.NumSegments)) {
	for (int ii = 0; ii < NumSegments; ii++) {
	    if (VSegmentIds[ii] != other.VSegmentIds[ii]) {
		return_value = false;
		break;
	    } // if (VSegmentIds[ii] != other.VSegmentIds[ii])
	} // for (int ii = 0; ...)
    } // if ((HardwareMultisiteFlag == other.HardwareMultisiteFlag) && ...)
    else {
	return_value = false;
    } // else part of if (HardwareMultisiteFlag == other.HardwareMultisiteFlag)
    return (return_value);
} // ev_VSegmentInfo_struct::operator== ()

/* ***************************************************************************** */

void ev_VSegmentInfo_struct::
SetSegment (int vseg)
{ 
    if (vseg >= 0) {
	bool found = false;
	for (int ii = 0; ii < NumSegments; ii++) {
	    if (VSegmentIds[ii] == vseg) {
		found = true;
		break; // out of for (int ii = 0; ...)
	    } // if (VSegmentIds[ii] == vseg)
	} // for (int ii = 0; ...)
	if (found == false) {
	    if (NumSegments < ev_MaxSegment) {
		VSegmentIds[NumSegments++] = vseg;
	    } // if (NumSegments < ev_MaxSegment)
	} // if (found == false)
    } // if (vseg >= 0)
} // ev_VSegmentInfo_struct::SetSegment ()


/* ***************************************************************************** */

void ev_VSegmentInfo_struct::
DebugDump (FILE *fout, unsigned int indent) const
{
    fprintf (fout, "%sVSegs: ", EV_NS(ev_Indent (indent)));
#if !defined(TPA)
    ev_VSegmentIterator iter (*this);
    for (int seg=iter.Start(); !iter.Done(); seg=iter.Next()) {
	fprintf (fout, "%3d ", seg);
    }
#else
    for (int ii = 0; ii < ev_MaxSegment; ii++) {
	if (VSegmentIds[ii] != EVr_PT_INVALID_VSEGID) {
	    fprintf (fout, "%3d ", VSegmentIds[ii]);
	}
    }
#endif
    fprintf (fout, " NumSegments %d, HardwareMultisiteFlag: %s\n", NumVSegmentIds (), ((HardwareMultisiteFlag == true) ? "True" : "False"));   
} // ev_VSegmentInfo_struct::DebugDump ()

/* ***************************************************************************** */
/* Class : ev_TestSectionInfo definitions
 * ***************************************************************************** */

ev_TestSectionInfo::
ev_TestSectionInfo ()
{
    Zap ();
}

/* ***************************************************************************** */

ev_TestSectionInfo::
ev_TestSectionInfo (const ev_TestSectionInfo &other)
{
    (*this) = other;
}

/* ***************************************************************************** */

ev_TestSectionInfo &ev_TestSectionInfo::
operator= (const ev_TestSectionInfo &other)
{
    NumSections = other.NumSections;
    for (int index = 0; index < ev_MaxSegment; index++) {
	SectionIds[index] = other.SectionIds[index];
    }
    return (*this);
}

/* ***************************************************************************** */

void ev_TestSectionInfo::
Zap ()
{
    NumSections = 0;
    for (int index = 0; index < ev_MaxSegment; index++) {
	SectionIds[index] = 0;
    }
}

/* ***************************************************************************** */

int32 ev_TestSectionInfo::
NumSectionIds () const
{
    return (NumSections);
}

/* ***************************************************************************** */

void ev_TestSectionInfo::
AddSectionId (int section_id)
{
    if (NumSections < ev_MaxSegment) {
	boolean lFound = FALSE;
	for (int index = 0; index < NumSections; index++) {
	    if (SectionIds[index] == section_id) {
		lFound = TRUE;
		break;	// out of for (int index = 0; ...) loop
	    }
	}
	if (lFound == FALSE) {
	    SectionIds[NumSections++] = section_id;
	}
    }
}

/* ***************************************************************************** */

boolean ev_TestSectionInfo::
AddMasterSectionId (int section_id)
{
    if (NumSections < ev_MaxSegment) {
	boolean lFound = FALSE;
	for (int index = 0; index < NumSections; index++) {
	    if (SectionIds[index] == section_id) {
		lFound = TRUE;
		if (index != 0) {
		    // Found same section_id used by previous section and its not defined as master segment
		    return FALSE;
		}
		break;	// out of for (int index = 0; ...) loop
	    }
	}
	if (lFound == FALSE) {
	    // Insert the current master section_id at index 0, shifting all other up by one
	    for (int ii = NumSections; ii > 0; ii--) {
		SectionIds[ii] = SectionIds[ii - 1];
	    }
	    SectionIds[0] = section_id;
	    NumSections++;
	}
	return TRUE;
    }
    return FALSE;
}

/* ***************************************************************************** */

int32 ev_TestSectionInfo::
operator[] (int index) const
{
    if ((index >= 0) && (index < ev_MaxSegment)) {
	return (SectionIds[index]);
    }
    return (0);
}

/* ***************************************************************************** */

boolean ev_TestSectionInfo::
operator== (const ev_TestSectionInfo &other) const
{
    if (NumSections != other.NumSections) {
	return FALSE;
    }
    for (int index = 0; index < NumSections; index++) {
	if (SectionIds[index] != other.SectionIds[index]) {
	    return FALSE;
	}
    }
    return TRUE;
}

/* ***************************************************************************** */

void ev_TestSectionInfo::
DebugDump (FILE *fout, unsigned int indent) const
{
    fprintf (fout, "%sDebugDump of ev_TestSectionInfo : NumSections = %d\n", EV_NS(ev_Indent (indent)), NumSections);
    for (int ii = 0; ii < NumSections; ii++) {
	fprintf (fout, "%sSectionIds[%2d] = %d\n", EV_NS(ev_Indent (indent + 1)), ii, SectionIds[ii]);
    }
}

/* ***************************************************************************** */

#if !defined(TPA)

ev_VSegmentInfo::
ev_VSegmentInfo (const ev_ShmDebugInfo &debugInfo) : 
    IntArray (debugInfo, 0, 8, 8),
    NumSegments (0)
{
}

/* ***************************************************************************** */

ev_VSegmentInfo::
ev_VSegmentInfo (const ev_ShmDebugInfo &debugInfo, int vseg) : 
    IntArray (debugInfo, 0, 8, 8),
    NumSegments (0)
{
    SetSegment (vseg);
}

/* ***************************************************************************** */

ev_VSegmentInfo::
ev_VSegmentInfo (const ev_ShmDebugInfo &debugInfo, int *segment_array, int num_segments) : 
    IntArray (debugInfo, 0, 8, 8),
    NumSegments (0)
{
    if (segment_array != NULL) {
	for (int ii=0; ii<num_segments; ii++) {
	    SetSegment (segment_array[ii]);
	}
    }
}

/* ***************************************************************************** */

ev_VSegmentInfo::
ev_VSegmentInfo (const ev_VSegmentInfo & other, const ev_ShmDebugInfo &debugInfo) : 
    IntArray (other, debugInfo),
    NumSegments (other.NumSegments)
{
}

/* ***************************************************************************** */

ev_VSegmentInfo::
ev_VSegmentInfo (const ev_VSegmentInfo_struct &other_struct, const ev_ShmDebugInfo &debugInfo) :
    IntArray (debugInfo, 0, 8, 8),
    NumSegments (0)
{
    NumSegments = other_struct.NumVSegmentIds ();
    for (int ii = 0; ii < NumSegments; ii++) {
	SetSegment (other_struct[ii]);
    } // for (int ii = 0; ...)
} // ev_VSegmentInfo::ev_VSegmentInfo (ev_VSegmentInfo_struct)

/* ***************************************************************************** */

ev_VSegmentInfo::
~ev_VSegmentInfo ()
{
    Zap();
    NumSegments = 0;
}

/* ***************************************************************************** */

int ev_VSegmentInfo::
operator==(const ev_VSegmentInfo &other) const
{
    if (NumSegments == other.NumSegments)
	return (IntArray::operator==(other));
    return 0;
	
}

/* ***************************************************************************** */

void ev_VSegmentInfo::
SetSegment (int vseg)   
{ 
    if (vseg >= 0) {
	int mask = 1 << (vseg % ev_NumBitsPerWord);
	int array_index = vseg / ev_NumBitsPerWord;
	if (!((*this)[array_index] & mask)) {
	    (*this)[array_index] |= mask;
	    NumSegments++;
	}
    }
}

/* ***************************************************************************** */

void ev_VSegmentInfo::
DebugDump (FILE *fout, int indent) const {
    ev_VSegmentIterator iter (*this);
    fprintf (fout, "%sVSegs: ", EV_NS(ev_Indent (indent)));
    for (int seg=iter.Start(); !iter.Done(); seg=iter.Next()) {
	fprintf (fout, "%3d ", seg);
    }
    fprintf (fout, " NumSegments %d\n", GetNumSegments());   
}

/* ***************************************************************************** */

ev_VSegmentContext::
ev_VSegmentContext (const ev_ShmDebugInfo &debugInfo) : 
    ev_VSegmentInfoArray (debugInfo, 32) 
{ 
    Top = 0; 
    (*this)[Top++].Clear();
}

/* ***************************************************************************** */

ev_VSegmentInfo & ev_VSegmentContext::
operator[](int ii) 
{
    ev_VSegmentInfo *ptr = ev_VSegmentInfoArray::operator[](ii).dref();
    if (ptr == NULL) {
	ptr = new(BASE_SHARED_SHMINFO) ev_VSegmentInfo (BASE_SHARED_SHMINFO);
	(ev_VSegmentInfoArray::operator[](ii)) = *ptr;
    }
    return *ptr;
}

/* ***************************************************************************** */

const ev_VSegmentInfo & ev_VSegmentContext::
operator[](int ii) const
{
    ev_VSegmentInfo *ptr = ev_VSegmentInfoArray::operator[](ii).dref();
    if (ptr == NULL) {
	ptr = new(BASE_SHARED_SHMINFO) ev_VSegmentInfo (BASE_SHARED_SHMINFO);
	(((ev_VSegmentContext*)this)->ev_VSegmentInfoArray::operator[](ii)) = *ptr;
    }
    return *ptr;
}

/* ***************************************************************************** */

int ev_VSegmentContext::
Push (int vsegid) 
{ 
    (*this)[Top].Clear();
    (*this)[Top++].SetSegment(vsegid);
    // Update the ExecutionContext to have vsegid as Active VSegmentId
    EV_CURTP -> SetVSegmentActive (vsegid);
    return Top;
}

/* ***************************************************************************** */

ev_VSegmentInfo &ev_VSegmentContext::
Pop ()  
{
    int NewTopVSegId = -1;	// Default to reset the Active VSegmentId
    if (Top > 2) {
	// Note : When we Pop(), if new global VSegmentContext has only one
	//        Virtual Segment, make it active VSegment
	ev_VSegmentInfo &NewTopVSegmentInfo = (*this)[Top - 2];
	if (NewTopVSegmentInfo.GetNumSegments () == 1) {
	    ev_VSegmentIterator iter (NewTopVSegmentInfo);
	    NewTopVSegId = iter.Start ();	/* expect only one segment to be set */
	}
    }
    // Update the ExecutionContext to have NewTopVSegId as Active VSegmentId
    EV_CURTP -> SetVSegmentActive (NewTopVSegId);
    return (Top == 0 ? (EV_CURTP -> Empty_VSegmentInfo) : (*this)[--Top]);
}

/* ***************************************************************************** */

ev_VSegmentInfo &ev_VSegmentContext::
Peep () 
{ 
    return (Top == 0 ? (EV_CURTP -> Empty_VSegmentInfo) : (*this)[Top-1]); 
}

/* ***************************************************************************** */

ev_VSegmentIterator::
ev_VSegmentIterator (const ev_VSegmentInfo &vseg) :
    VSegInfo_or_Struct (true),
    RefVSegmentInfoPtr (&vseg),
    RefVSegmentInfoStructPtr (NULL),
    word_index(0),
    bit_index(0),
    vsegment(0)
{ 
    num_words = vseg.LargestDefined()+1; 
}

/* ***************************************************************************** */

ev_VSegmentIterator::
ev_VSegmentIterator (const ev_VSegmentInfo_struct &vseg_struct) : 
    VSegInfo_or_Struct (false),
    RefVSegmentInfoPtr (NULL), 
    RefVSegmentInfoStructPtr (&vseg_struct),
    bit_index(0),
    word_index(0),
    vsegment(0),
    num_words(0)
{ 
    // Intentionally left blank
}

/* ***************************************************************************** */

ev_VSegmentIterator::
~ev_VSegmentIterator()
{
}

/* ***************************************************************************** */

int ev_VSegmentIterator::
Next()
{
    if ((VSegInfo_or_Struct == true) && (RefVSegmentInfoPtr != NULL)) {
	unsigned32 *VSegmentInfoArray = (unsigned32 *)(RefVSegmentInfoPtr -> GetArray ());
	for (; word_index < num_words; word_index++) {
	    if (VSegmentInfoArray[word_index] != 0) {
		for (; bit_index < ev_NumBitsPerWord; bit_index++) {
		    unsigned32 mask = 0x1 << bit_index;
		    if (VSegmentInfoArray[word_index] & mask) {
			vsegment = word_index * ev_NumBitsPerWord + bit_index++;
			return (vsegment);
		    }
		}
		bit_index = 0;
	    }
	}
    }
    else if (RefVSegmentInfoStructPtr != NULL) {
	while (word_index < ev_MaxSegment) {
	    vsegment = (*RefVSegmentInfoStructPtr)[word_index];
	    word_index++;
	    if (vsegment == EVr_PT_INVALID_VSEGID) {
		vsegment = ev_NoVSegment;
	    } // if (vsegment == EVr_PT_INVALID_VSEGID)
	    return (vsegment);
	} // while (word_index < ev_MaxSegment)
    }
    vsegment = ev_NoVSegment;
    return vsegment;
}

#endif /* !defined(TPA) */

/* ***************************************************************************** */
/* ***************************************************************************** */
