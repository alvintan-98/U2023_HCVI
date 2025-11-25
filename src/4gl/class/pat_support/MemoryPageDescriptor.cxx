//
// Copyright (C) Trillium A Division of LTX 1996-97
//               ALL RIGHTS RESERVED
//
// Author:       Jim Panopulos
// Module:       EV_MemoryPageDescriptor.cxx
// Created:      Dec 02, 2005
// Description:  
//
// History:


#include <stdio.h>
#include <stdlib.h>
#include <MemoryPageDescriptor.hxx>
#include <primitives.h>


/************************************************************************************/

// The translation from XY Addr to log address is given below.
// This is used to create the page definition and to reverse lookup
// XY address.
//
//             B14|B13|B12|B11|B10|B09|B08|B07|B06|B05|B04|B03|B02|B01|B00
//             ===========================================================
//             X14|X13|X12|X11|X10|X09|X08|X07|X06|X05|X04|X03|X02|X01|X00
//             -----------------------------------------------------------
//             Y00|Y01|Y02|Y03|Y04|Y05|Y06|Y07|Y08|Y09|Y10|Y11|Y12|Y13|Y14
//     lgram0   0   0 |      log ram address              | 0   0   0   0 - data bit 0
//     lgram1   0   1 |      B04 is Bit1 of LGPTR         | 0   0   0   1 - data bit 1
//     lgram2   1   0 |                                   | 0   0   1   0 - data bit 2
//     lgram3   1   1 |                                   | 0   0   1   1 - data bit 3
//                                                        | 0   1   0   0 - data bit 4
//                                                        | 0   1   0   1 - data bit 5
//                                                        | 0   1   1   0 - data bit 6
//                                                        | 0   1   1   1 - data bit 7
//                                                        | 1   0   0   0 - data bit 8
//                                                        | 1   0   0   1 - data bit 9
//                                                        | 1   0   1   0 - data bit 10
//                                                        | 1   0   1   1 - data bit 11
//                                                        | 1   1   0   0 - data bit 12
//                                                        | 1   1   0   1 - data bit 13
//                                                        | 1   1   1   0 - data bit 14
//                                                        | 1   1   1   1 - data bit 15
//
//


/************************************************************************************/

static const unsigned32 MSB_LOG_ADDR_BIT = 0x400; // 11 bit log address max.
static const unsigned32 MSB_LOG_DATA_BIT = 0x8;   // 4 bit log data max.
static const unsigned32 MAX_ADDRESS_BITS = 11;    // 11 bits of log address.



/* ***************************************************************************** */

EV_BaseTSCache::
EV_BaseTSCache (int id) : Id (id)
{
}

EV_BaseTSCache::
~EV_BaseTSCache ()
{
}

int EV_BaseTSCache::
GetId () const
{
    return Id;
}


EV_BaseTSCachePtr::
EV_BaseTSCachePtr () : Ptr (NULL)
{
}

EV_BaseTSCachePtr::
EV_BaseTSCachePtr (const EV_BaseTSCachePtr &other) : Ptr (new EV_BaseTSCache(other.Ptr->GetId()))
{
}

EV_BaseTSCachePtr::
~EV_BaseTSCachePtr ()
{
    if (Ptr != NULL)
	delete Ptr;
}

EV_BaseTSCachePtr &EV_BaseTSCachePtr::
operator = (const EV_BaseTSCachePtr &other) 
{   
    if (this==&other) return *this;
    if (Ptr != NULL)
	delete Ptr;
    Ptr = new EV_BaseTSCache(other.Ptr->GetId());
    return *this;
}

boolean EV_BaseTSCachePtr::
DeletePtr ()
{
    if (Ptr != NULL)
    {
	delete Ptr;
	Ptr = NULL;
	return TRUE;
    }
    return FALSE;
}

EV_BaseTSArray::
EV_BaseTSArray (int resize) : Storage (BASE_SHMINFO, 0, resize)
{
}

EV_BaseTSArray::
EV_BaseTSArray (const EV_BaseTSArray &)
{
}

EV_BaseTSArray::
~EV_BaseTSArray ()
{
    int num = Storage.LargestDefined () + 1;
    EV_BaseTSCache **arr = (EV_BaseTSCache **) Storage.GetArray ();
    for (int ii = 0; ii < num; ii++) {
	if (arr[ii] != NULL) {
	    delete arr[ii];
	    arr[ii] = NULL;
	}
    }
}

EV_BaseTSArray &EV_BaseTSArray::
operator = (const EV_BaseTSArray &)
{
    return *this;
}

EV_BaseTSCache &EV_BaseTSArray::
operator [] (int index)
{
    tr_assert (index >= 0);
    Storage.PreSize (index);
    return *(((EV_BaseTSCache **) Storage.GetArray ())[index]);
}

EV_BaseTSCache **EV_BaseTSArray::
GetArray ()
{
    return (EV_BaseTSCache **) Storage.GetArray ();
}

static const EV_BaseTSCache *EV_NULL_MPD_CACHE = NULL;

const EV_BaseTSCache &EV_BaseTSArray::
operator [] (int index) const
{
    if ((index >= 0) && (index < Storage.GetSize ())) {
    	return *(((const EV_BaseTSCache **) Storage.GetArray ())[index]);
    }
    return *EV_NULL_MPD_CACHE;
}

	
/************************************************************************************/
/************************************************************************************/
EV_MemoryPageDescriptor::
EV_MemoryPageDescriptor () :
     MemId (0), TotX (0), TotY (0), TotZ (0),
     PageX (0), PageY (0), NumPageXBits (0), NumPageYBits (0), 
     XPageAddrArray (0), YPageAddrArray (0), XPageDataArray (0), YPageDataArray (0),
     XSelArray (0), YSelArray (0), ZSelArray (0),
     TotalPageSelections (0)
{
}


/************************************************************************************/
EV_MemoryPageDescriptor::
EV_MemoryPageDescriptor (int mem_id, int tot_x, int tot_y, int tot_z, boolean is_dvm) :
    MemId (mem_id), TotX (tot_x), TotY (tot_y), TotZ (tot_z), IsDVM (is_dvm),
    PageX (0), PageY (0), NumPageXBits (0), NumPageYBits (0), 
    XPageAddrArray (0), YPageAddrArray (0), XPageDataArray (0), YPageDataArray (0),
    XSelArray (0), YSelArray (0), ZSelArray (0),
    TotalPageSelections (0)
{
    CreatePageDefinition ();
}


/************************************************************************************/
EV_MemoryPageDescriptor::
~EV_MemoryPageDescriptor () 
{

}


/************************************************************************************/
EV_MemoryPageDescriptor &EV_MemoryPageDescriptor::
operator =  (const EV_MemoryPageDescriptor &other)
{
    MemId = other.MemId;
    TotX = other.TotX;
    TotY = other.TotY;
    TotZ = other.TotZ;
    IsDVM = other.IsDVM;
    PageX = other.PageX;
    PageY = other.PageY;
    NumPageXBits = other.NumPageXBits;
    NumPageYBits = other.NumPageYBits;
    XPageAddrArray = other.XPageAddrArray;
    YPageAddrArray = other.YPageAddrArray;
    XPageDataArray = other.XPageDataArray;
    YPageDataArray = other.YPageDataArray;
    XSelArray = other.XSelArray;
    YSelArray = other.YSelArray;
    ZSelArray = other.ZSelArray;
    TotalPageSelections = other.TotalPageSelections;
    return *this;
}


/************************************************************************************/
static void AddPageBits (unsigned32 &page, unsigned32 start_bit, unsigned32 end_bit)
{
    static const int MAX_PAG_SZ = 16;  // 16 bits max page size
    if (end_bit <= MAX_PAG_SZ) { // make sure the bit will fit in page.
	for (int ii = start_bit; ii < end_bit; ii++) {
	    page |= (1 << ii);
	}
    }	
}


/************************************************************************************/
void EV_MemoryPageDescriptor::
CreatePageDefinition ()
{
    /* Here are the rules for creating a page description.
       15 bits of address are used for a page.
       1a  The page consists of X0 and continuing upward for 7 bits
           until either X6 or all X's have been exhausted.
       1b  The page consists of Y0 and continuing upward for 8 bits
           until either Y7 or all Y's have been exhuasted.
       2   If after rule 1 not all 15 bits are used then fill empty bits
           with X's until all 15 bits are used or until all X's are exhausted.
       3   If after rule 2 not all 15 bits are used then fill empty bits 
           with Y's until all 15 bits are used or until all Y's are exhausted.
       4   If after rule 3 there are still X or Y bits left over, add up the 
           remaining bits and add to it the number of Z bits. Presize the
	   arrays to 2^n size where n is number of bits.  Fill in the arrays
	   starting with X bits being LSB and Z bits being MSB for each unique
	   x,y,z combination.
    */

    static const unsigned32 MAX_PG_X = 7;
    static const unsigned32 MAX_PG_Y = 8;
    static const unsigned32 Y00 = (IsDVM == FALSE) ? 0 : ((TotY > 0) ? 1 : 0);
    static const unsigned32 MAX_PG = MAX_PG_X + MAX_PG_Y - ((IsDVM == FALSE) ? 0 : 1); // if DVM then only 14 bits in page description.
    static const int MAX_SELECTION_BITS = 31; // 48bits of XYZ - 15bits of page. Make it fit in 32bit word.

    XPageAddrArray.Zap (); 
    YPageAddrArray.Zap ();   
    XPageDataArray.Zap ();	
    YPageDataArray.Zap (); 
    XSelArray.Zap ();
    YSelArray.Zap ();	
    ZSelArray.Zap (); 

    // Rule 1a
    if (TotX > MAX_PG_X) {
	NumPageXBits = MAX_PG_X;
	AddPageBits (PageX, 0, NumPageXBits);
    }
    else {
	NumPageXBits = TotX;
	AddPageBits (PageX, 0, NumPageXBits);
    }
    // Rule 1b
    if (TotY > MAX_PG_Y) {
	NumPageYBits = MAX_PG_Y;
	AddPageBits (PageY, 0, NumPageYBits);
    }
    else {
	NumPageYBits = TotY;
	AddPageBits (PageY, 0, NumPageYBits);
    }

    // Rule 2 and Rule 3
    if ((NumPageXBits + NumPageYBits) <= (MAX_PG)) {
	// check if we can add more X
	if ((NumPageYBits < MAX_PG_Y) && (NumPageXBits < TotX)) {
	    unsigned32 num_x_to_add = MAX_PG - NumPageYBits;
	    unsigned32 start_x = NumPageXBits;
	    NumPageXBits = (num_x_to_add > TotX) ? TotX : num_x_to_add;
	    AddPageBits (PageX, start_x, NumPageXBits);
	}
	// check of we can add more Y
	if ((NumPageXBits < MAX_PG_X) && (NumPageYBits < TotY)) {
	    unsigned32 num_y_to_add = MAX_PG - NumPageXBits;
	    unsigned32 start_y = NumPageYBits;
	    NumPageYBits = (num_y_to_add > TotY) ? TotY : num_y_to_add;
	    AddPageBits (PageY, start_y, NumPageYBits);
	}
    }

    // rule 4 make Page Selections
    // This is different than in SVM because Y00 needs to be in Page Selection instead of Log Selection.
    if ((TotX <= 16) && (TotY <= 16) && (TotZ <= 16)) {
	if (((TotX + TotY) > MAX_PG) || (TotZ > 0) || (Y00)) {  // need page selection.
	    int num_x_sel_bits = TotX - NumPageXBits;
	    int num_y_sel_bits = TotY - NumPageYBits;
	    int num_z_sel_bits = TotZ;

	    int remaining_bits = num_x_sel_bits + num_y_sel_bits + num_z_sel_bits + Y00;
	    if (remaining_bits > MAX_SELECTION_BITS) {
		fprintf (stderr, "ERROR EV_MemoryPageDescriptor::CreatePageDefinition remaining_bits=%d\n", remaining_bits);
		remaining_bits = MAX_SELECTION_BITS;
	    }
	    if (remaining_bits > 0) {
		
		unsigned32 num_x_selections = ((num_x_sel_bits > 0) ? (1 << num_x_sel_bits) : 0);
		unsigned32 num_y_selections = ((num_y_sel_bits > 0) ? (1 << num_y_sel_bits) : 0);
		unsigned32 num_z_selections = ((num_z_sel_bits > 0) ? (1 << num_z_sel_bits) : 0);
		unsigned32 num_y00_selections = ((Y00 > 0) ? (1 << Y00) : 0);
		TotalPageSelections = 1 << remaining_bits;

		// Presize the arrays and then fill them.
		XSelArray.PreSize (TotalPageSelections);
		YSelArray.PreSize (TotalPageSelections);
		ZSelArray.PreSize (TotalPageSelections);

		int index = 0;  // index 0 should have all 0's in it so only the page bits are set.
		unsigned32 x_sel = 0;
		unsigned32 y_sel = 0;
		unsigned32 z_sel = 0;
		for (index = 0; index < TotalPageSelections; index++) {
		    if (((index & 1) == 1) && (Y00)) { // for odd indexes OR Y00 bit.
			YSelArray[index] = (YSelArray[index - 1] | Y00);
			XSelArray[index] = XSelArray[index - 1];
			ZSelArray[index] = ZSelArray[index - 1];
		    }
		    else {
			XSelArray[index] = x_sel << NumPageXBits;
			YSelArray[index] = y_sel << NumPageYBits;
			ZSelArray[index] = z_sel;
			if (x_sel <  ((num_x_selections > 0) ? (num_x_selections - 1) : 0)) {
			    x_sel++;
			}
			else if (y_sel < ((num_y_selections > 0) ? (num_y_selections - 1) : 0)) {
			    y_sel++;
			    x_sel = 0;
			}
			else if (z_sel < ((num_z_selections > 0) ? (num_z_selections - 1) : 0)) {
			    z_sel++;
			    y_sel = 0;
			    x_sel = 0;
			}
		    }
		}
		if (TR_DEBUG (TR_APG_SELECT, BIT_23, 0)) {
		    fprintf(stderr, "EV_MemoryPageDescriptor::CreatePageDefinition TotalPageSelections=%d index=%d remaining_bits=%d\n",
			    TotalPageSelections, index, remaining_bits);
		    fprintf (stderr, "EV_MemoryPageDescriptor::CreatePageDefinition num_x_selections=%d num_y_selections=%d num_z_selections=%d, num_y00_selections=%d\n",
			     num_x_selections, num_y_selections, num_z_selections, num_y00_selections);
		}	
	    }
	}
    }
    else { // TotX or TotY or TotZ greater than 16 bits.
	fprintf (stderr, "ERROR EV_MemoryPageDescriptor::CreatePageDefinition TotX=%d TotY=%d TotZ=%d\n", 
		 TotX, TotY, TotZ);
    }

    // create Y Page bits with Y0 being MSB.
    PageY = 0;
    for (int yy = 0; yy < NumPageYBits; yy++) {
	PageY |= (MSB_LOG_ADDR_BIT << 4) >> yy; // bit14 is MSB
    }
    unsigned32 y_page_addr = PageY >> 4; // lower 4 bits are set by data.
    unsigned32 x_page_addr = PageX >> 4; // lower 4 bits are set by data.

    // create X,Y Page arrays for easy lookup of XY address indexed by 11 bits of log address.
    unsigned32 TOT_PAGE_ARRAY_SIZE =0x800; // 11 bits of address
    XPageAddrArray.PreSize (TOT_PAGE_ARRAY_SIZE);
    YPageAddrArray.PreSize (TOT_PAGE_ARRAY_SIZE);
    int index = 0;
    for (index = 0; index < TOT_PAGE_ARRAY_SIZE; index++) {
	unsigned32 page_y_swap = 0;
	if ((y_page_addr & index) != 0) {
	    for (int yy = 0; yy < MAX_ADDRESS_BITS; yy++) { // swap y bits so Y0 is LSB
		unsigned32 y_bit = 1 << yy;
		if ((y_page_addr & index & y_bit) == y_bit) {
		    page_y_swap |= MSB_LOG_ADDR_BIT >> yy;
		}
	    }
	}
	XPageAddrArray[index] = x_page_addr & index;
	YPageAddrArray[index] = page_y_swap;
    }

    // create X,Y Page arrays for easy lookup of XY addrress indexed by 4 bits of log data.
    unsigned32 TOT_PAGE_DATA_SIZE = 0x10; // 4 bits of data
    XPageDataArray.PreSize (TOT_PAGE_DATA_SIZE);
    YPageDataArray.PreSize (TOT_PAGE_DATA_SIZE);
    for (index = 0; index < TOT_PAGE_DATA_SIZE; index++) {
	unsigned32 MAX_DATA_BITS = 4;  // 4 bits of data
	unsigned32 page_y_swap = 0;
	if ((PageY & index) != 0) {
	    for (int yy = 0; yy < MAX_DATA_BITS; yy++) { // swap y bits Y11 is in LSB
		unsigned32 y_bit = 1 << yy;
		if ((PageY & index & y_bit) == y_bit) {
		    page_y_swap |= MSB_LOG_DATA_BIT >> yy;
		}
	    }
	}
	XPageDataArray[index] = PageX & index;
	YPageDataArray[index] = page_y_swap;
    } 
    TR_DEBUG7 (TR_APG_SELECT, BIT_23, 0, "EV_MemoryPageDescriptor::CreatePageDefinition TotX=%d TotY=%d TotZ=%d PageX=0x%04X PageY=0x%04X NumPageXBits=%d NumPageYBits=%d",
	     TotX, TotY, TotZ, PageX, PageY, NumPageXBits, NumPageYBits); 
}

    







