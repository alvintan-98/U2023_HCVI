#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <alloca.h>
#include <memory>
#include <MemoryBitMap.hxx>
#if !defined(TPA)
#include <TestProg_TRIL.hxx>
#include <contextStack.hxx>
#endif

using namespace std;


/* ***************************************************************************** */

#if !defined(TPA)

const char *EV_BitMapFlipRuleToName (EV_BitMapFlipRule rule)
{
    switch (rule) {
        case EVM_NoFlipping:		return "NoFlipping";
        case EVM_FlipHorizontal:	return "Horizontal";
        case EVM_FlipVertical:		return "Vertical";
        case EVM_FullFlip:		return "Complete";
        case EVM_MaxFlipRule:
	default:
	    break;
    }
    return "Unknown";
}

const char *EV_BitMapRotateRuleToName (EV_BitMapRotateRule rule)
{
    switch (rule) {
        case EVM_NoRotation:		return "NoRotation";
        case EVM_Rotate90:		return "Right90";
        case EVM_Rotate180:		return "Right180";
        case EVM_Rotate270:		return "Left90";
        case EVM_MaxRotateRule:
	default:
	    break;
    }
    return "Unknown";
}

#endif		/* #if !defined(TPA) */

/* ***************************************************************************** */

static unsigned32 evM_GetEncodedValue (unsigned32 decoded)
{
    for (int ii = 0; ii < 32; ii++)
        if ((1 << ii) >= decoded)
            return ii;
    return 32;
}

EV_VMFlmyInfoArray::
EV_VMFlmyInfoArray (int) : Data (NULL), NData (0), Default ()
{
    Default.Init ();
}

EV_VMFlmyInfoArray::
EV_VMFlmyInfoArray (const EV_FlmyInfo &def) : Data (NULL), NData (0), Default ()
{
    Default = def;
}

EV_VMFlmyInfoArray::
EV_VMFlmyInfoArray (EVM_FlmyInfoConfig conf) : Data (NULL), NData (0), Default ()
{
    Default.Init ();
    Default.SparseFail.SetConfig (conf);
    Default.SparseFail.Reset ();
}

EV_VMFlmyInfoArray::
EV_VMFlmyInfoArray (const EV_VMFlmyInfoArray &other) : Data (NULL), NData (0), Default ()
{
    Default = other.Default;
    Resize (other.NData);
    if ((Data != NULL) && (other.Data != NULL) && (other.NData > 0))
	memcpy (reinterpret_cast<void*>(Data), other.Data, other.NData * sizeof (EV_FlmyInfo));
}

EV_VMFlmyInfoArray::
~EV_VMFlmyInfoArray ()
{
    if (Data != NULL) {
	delete[] Data;
	Data = NULL;
	NData = 0;
    }
}

EV_VMFlmyInfoArray &EV_VMFlmyInfoArray::
operator = (const EV_VMFlmyInfoArray &other)
{
    Default = other.Default;
    Resize (other.NData);
    if ((Data != NULL) && (other.Data != NULL) && (other.NData > 0))
	memcpy (reinterpret_cast<void*>(Data), other.Data, other.NData * sizeof (EV_FlmyInfo));
    
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.    
    for (int counter = NData; counter > other.NData; counter--) {
    	(*this)[counter] = Default;
    }
    return *this;
}

EV_FlmyInfo &EV_VMFlmyInfoArray::
operator[] (int which)
{
    Resize (which);
    return Data[which];
}

const EV_FlmyInfo &EV_VMFlmyInfoArray::
operator[] (int which) const
{
    ((EV_VMFlmyInfoArray *) this) -> Resize (which);
    return Data[which];
}

EV_FlmyInfo *EV_VMFlmyInfoArray::
GetArray ()
{
    return Data;
}

int EV_VMFlmyInfoArray::
Find(const EV_FlmyInfo &ref) const
{
    for (int ii = 0; ii < NData; ii++)
	if (Data[ii] == ref)
	    return ii;
    return -1;
}

void EV_VMFlmyInfoArray::
PreSize (int which)
{
    Resize (which);
}

int EV_VMFlmyInfoArray::
LargestDefined () const
{
    for (int ii = NData - 1; ii >= 0; ii--)
	if (Data[ii] != Default)
	    return ii;
    return -1;
}

void EV_VMFlmyInfoArray::
Zap ()
{
    for (int ii = 0; ii < NData; ii++)
	Data[ii] = Default;
}

void EV_VMFlmyInfoArray::
Reset ()
{
    for (int ii = 0; ii < NData; ii++) {
	Data[ii].word[0] = Default.word[0];
	Data[ii].word[1] = Default.word[1];
    }
}

void EV_VMFlmyInfoArray::
Resize (int which)
{
    if ((which >= 0) && (which >= NData)) {		/* carefull comparing int to unsigned */
	int modulo = (which & 0x7FFF0000) ? 16384 : (which & 0xFF00) ? 128 : 16;
	int nsize = ((which + modulo) & ~(modulo - 1));
	EV_FlmyInfo *arr = new EV_FlmyInfo [nsize];
	tr_assert (arr != NULL);
	if (NData > 0)
	    memcpy (reinterpret_cast<void*>(arr), Data, NData * sizeof (EV_FlmyInfo));
	for (int ii = NData; ii < nsize; ii++)
	    arr[ii] = Default;
	NData = nsize;
	if (Data != NULL)
	    delete[] Data;
	Data = arr;
    }
}

void EV_VMFlmyInfoArray::
SetDefault (const EV_FlmyInfo &def)
{
    if (def != Default) {
	for (int ii = 0; ii < NData; ii++)
	    if (Data[ii] == Default)
		Data[ii] = def;
	Default = def;
    }
}

void EV_VMFlmyInfoArray::
SetDefault (EVM_FlmyInfoConfig conf)
{
    EV_FlmyInfo def;
    def.Init ();
    def.SparseFail.SetConfig (conf);
    def.SparseFail.Reset ();
    SetDefault (def); 
}

#if !defined(TPA)
/* ***************************************************************************** */

void ev_MemDConfig::
Config(int numd, int numz)
{
    Word = -1;
    int nd = ((numd >= 0) && (numd <= Bits.NumD)) ? numd : 0;
    int nz = ((numz >= 0) && (numz <= Bits.NumZ)) ? numz : 0;
    Word = 0;
    Bits.NumD = nd;
    Bits.NumZ = nz;
    if (Bits.NumD > 0)
	Bits.NumBits = Bits.NumD * (1 << Bits.NumZ);
    else if (Bits.NumZ > 0)
	Bits.NumBits = 1 << Bits.NumZ;
}

ev_MemDNumber ev_MemDConfig::
GetDNumber (int bit_num) const
{
    ev_MemDNumber ret;
    if ((bit_num >= 0) && (bit_num < Bits.NumBits)) {
	if ((Bits.NumD > 0) && (Bits.NumZ > 0))
	    ret.Set(bit_num >> Bits.NumZ, bit_num & ((1 << Bits.NumZ) - 1));
	else if (Bits.NumD > 0)
	    ret.Set(bit_num, 0);
	else if (Bits.NumZ > 0)
	    ret.Set(0, bit_num);
    }
    return ret;
}

/* ***************************************************************************** */

static struct {
    int NPW;			/* number per word */
    int Shift;			/* shift for divide */
    unsigned32 LSB;		/* LSBs for 32 bits */
    unsigned32 Mask;		/* Mask for LSB bits */
    int RNB;			/* Real number bits */
} evWordConfig[] = {
{  32,  5,  0xFFFFFFFF, 0x80000000, 1 },		/* 0 = 1 bit */
{  32,  5,  0xFFFFFFFF, 0xC0000000, 1 },		/* 1 = 1 bit */
{  16,  4,  0xAAAAAAAA, 0xC0000000, 2 },		/* 2 = 2 bits */
{   8,  3,  0x88888888, 0xF0000000, 4 },		/* 3 = 4 bits */
{   8,  3,  0x88888888, 0xF0000000, 4 },		/* 4 = 4 bits */
{   4,  2,  0x80808080, 0xFF000000, 8 },		/* 5 = 8 bits */
{   4,  2,  0x80808080, 0xFF000000, 8 },		/* 6 = 8 bits */
{   4,  2,  0x80808080, 0xFF000000, 8 },		/* 7 = 8 bits */
{   4,  2,  0x80808080, 0xFF000000, 8 },		/* 8 = 8 bits */
{   2,  1,  0x80008000, 0xFFFF0000, 16 },		/* 9 = 16 bits */
{   2,  1,  0x80008000, 0xFFFF0000, 16 },		/* 10 = 16 bits */
{   2,  1,  0x80008000, 0xFFFF0000, 16 },		/* 11 = 16 bits */
{   2,  1,  0x80008000, 0xFFFF0000, 16 },		/* 12 = 16 bits */
{   2,  1,  0x80008000, 0xFFFF0000, 16 },		/* 13 = 16 bits */
{   2,  1,  0x80008000, 0xFFFF0000, 16 },		/* 14 = 16 bits */
{   2,  1,  0x80008000, 0xFFFF0000, 16 },		/* 15 = 16 bits */
{   2,  1,  0x80008000, 0xFFFF0000, 16 },		/* 16 = 16 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 17 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 18 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 19 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 20 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 21 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 22 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 23 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 24 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 25 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 26 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 27 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 28 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 29 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 },		/* 30 = 32 bits */
{   1,  0,  0x80000000, 0xFFFFFFFF, 32 }		/* 31 = 32 bits */
};

/* ***************************************************************************** */
/* With SPR 110140, the ev_MemCacheElement was folded into the ev_MemCacheData. This
was done for performance reasons. But at this time there are custom methods at our
customer sites that still use the ev_MemCacheElement to dig into the data within
the ev_MemCacheData. So I created this version of the ev_MemCacheData which is
configured by the ev_MemCacheData but points into the ev_MemCacheData to accomplish
the desired operations. We plan to work through the customer's custom methods to
replace this functionality over time. */

ev_MemCacheElement::
ev_MemCacheElement() : Data(NULL), XY(EV_XAddress), Elem(0)
{
}

ev_MemCacheElement::
ev_MemCacheElement (const ev_MemCacheElement &other) : Data(other.Data), XY(other.XY), Elem(other.Elem)
{
}

ev_MemCacheElement::
~ev_MemCacheElement ()
{
    for (int ii = 0; ii < EV_NUM_CACHES; ii++) {
	if (ev_MemCacheData::ElemCache[ii] == this) {
	    ev_MemCacheData::ElemCache[ii] = NULL;
	    break;
	}
    }
    Data = NULL;
}

ev_MemCacheElement &ev_MemCacheElement::
operator = (const ev_MemCacheElement &other)
{
    Data = other.Data;
    XY = other.XY;
    Elem = other.Elem;
    return *this;
}

void ev_MemCacheElement::
Config(ev_MemCacheData *parent, EV_FailRecordStatus xy, int elem)
{
    Data = parent;
    XY = xy;
    Elem = elem;
}

int ev_MemCacheElement::
NumFails () const
{
    if (Data != NULL)
	return (XY == EV_XAddress) ? Data -> XCnt[Elem] : Data -> YCnt[Elem];
    return 0;
}

unsigned32 ev_MemCacheElement::
GetWord (int num) const
{
    if (Data != NULL) {
	if (XY == EV_XAddress) {
	    if (Data -> NumY < 32) {
		if (num < 1) {
		    int NPW = evWordConfig[Data -> NumY].NPW;
		    int RNB = evWordConfig[Data -> NumY].RNB;
		    int word = Elem / NPW;
		    unsigned32 ret = (Data -> XData[word] << ((Elem & (NPW - 1)) * RNB)) & evWordConfig[Data -> NumY].Mask;
		    return ret;
		}
	    }
	    else {
		int NWPY = (Data -> NumY) >> 5;
		if ((num >= 0) && (num < NWPY)) {
		    int word = (Elem * NWPY) + num;
		    return Data -> XData[word];
		}
	    }
	}
	else {
	    if (Data -> NumX < 32) {
		if (num < 1) {
		    int NPW = evWordConfig[Data -> NumX].NPW;
		    int RNB = evWordConfig[Data -> NumX].RNB;
		    int word = Elem / NPW;
		    unsigned32 ret = (Data -> YData[word] << ((Elem & (NPW - 1)) * RNB)) & evWordConfig[Data -> NumX].Mask;
		    return ret;
		}
	    }
	    else {
		int NWPX = (Data -> NumX) >> 5;
		if ((num >= 0) && (num < NWPX)) {
		    int word = (Elem * NWPX) + num;
		    return Data -> YData[word];
		}
	    }
	}
    }
    return 0;
}

/* ***************************************************************************** */
/* With SPR 110140, the ev_MemCacheAxis was folded into the ev_MemCacheData. This
was done for performance reasons. But at this time there are custom methods at our
customer sites that still use the ev_MemCacheAxis to dig into the data within
the ev_MemCacheData. So I created this version of the ev_MemCacheData which is
configured by the ev_MemCacheData but points into the ev_MemCacheData to accomplish
the desired operations. We plan to work through the customer's custom methods to
resolve this over time. */

ev_MemCacheAxis::
ev_MemCacheAxis() : Data(NULL), XY(EV_XAddress)
{
}

ev_MemCacheAxis::
ev_MemCacheAxis(const ev_MemCacheAxis &other) : Data(other.Data), XY(other.XY)
{
}

ev_MemCacheAxis::
~ev_MemCacheAxis ()
{
    for (int ii = 0; ii < EV_NUM_CACHES; ii++) {
	if (ev_MemCacheData::AxisCache[ii] == this) {
	    ev_MemCacheData::AxisCache[ii] = NULL;
	    break;
	}
    }
    Data = NULL;
}

ev_MemCacheAxis &ev_MemCacheAxis::
operator = (const ev_MemCacheAxis &other)
{
    Data = other.Data;
    XY = other.XY;
    return *this;
}

void ev_MemCacheAxis::
Config(ev_MemCacheData *parent, EV_FailRecordStatus xy)
{
    Data = parent;
    XY = xy;
}

ev_MemCacheElement *ev_MemCacheAxis::
GetElem (int elem)
{
    if (Data != NULL) {
	int nelem = (XY == EV_XAddress) ? Data -> NumX : Data -> NumY;
   	if ((elem >= 0) && (elem < nelem)) {
    	    ev_MemCacheElement &ret = ev_MemCacheData::GetNextElement();
	    ret.Config(Data, XY, elem);
	    return &ret;
	}
    }
    return NULL;
}

/* ***************************************************************************** */
extern "C" {
static int SortNumFails (const void *from, const void *to)
{
    if (((EV_SortFailRec *) to) -> S.NFails == ((EV_SortFailRec *) from) -> S.NFails)
	return ((EV_SortFailRec *) from) -> S.Sort - ((EV_SortFailRec *) to) -> S.Sort;
    return ((EV_SortFailRec *) to) -> S.NFails - ((EV_SortFailRec *) from) -> S.NFails;
}


static int RevertSortNumFails (const void *from, const void *to)
{
    EV_SortFailRec &From = *((EV_SortFailRec *) from);
    EV_SortFailRec &To = *((EV_SortFailRec *) to);

    if (To.S.NFails == From.S.NFails) {
	if (To.F.Elem == From.F.Elem)
	    return From.F.Type - To.F.Type;
	return From.F.Elem - To.F.Elem;
    }
    return To.S.NFails - From.S.NFails;
}
} //extern "C"

/* ***************************************************************************** */
/* ev_MemCacheBaseData class */

ev_MemCacheBaseData::
ev_MemCacheBaseData(EV_BitMapDataConfig cfg) : Cfg(cfg), DNum(), NFails(0), NWords(0)
{
}

ev_MemCacheBaseData::
~ev_MemCacheBaseData()
{
}

/* ***************************************************************************** */
/* ev_MemCacheXData class */

ev_MemCacheXData::
ev_MemCacheXData() : 	ev_MemCacheBaseData(EVM_XDataBit),
			NumX(0), NumY(0), XData(NULL), XCnt(NULL), NXF(0), XFList(NULL)
{
}

ev_MemCacheXData::
~ev_MemCacheXData()
{
    Zap();
}

int ev_MemCacheXData::
AccumFails(const ev_MemCacheBaseData &other)
{
    if ((other.GetConfig() == EVM_XDataBit) && (other.NumFails() > 0))
	return AccumulateFails(*((const ev_MemCacheXData *)&other));
    return NFails;
}

int ev_MemCacheXData::
AccumulateFails(const ev_MemCacheXData &other)
{
    if (other.NFails > 0) {
	VIntArray XA, YA;
	int max = other.NFails * 2;
	int num = other.FetchFails(0, max, XA, YA, EVM_FailSortDefault);
	int *xlocs = XA.GetArray();
	int *ylocs = YA.GetArray();
	for (int ii = 0; ii < num; ii++)
	    AddFail(xlocs[ii], ylocs[ii]);
    }
    return NFails;
}

boolean ev_MemCacheXData::
AddFail (int Xloc, int Yloc)
{
    if ((Xloc >= 0) && (Xloc < NumX) && (Yloc >= 0) && (Yloc < NumY)) {
	unsigned32 bit = (Xloc * NumY) + Yloc;		/* Y is inside of X */
	int word = bit >> 5;
	unsigned32 mbit = 0x80000000 >> (bit & 0x1F);
	if ((XData[word] & mbit) == 0) {		/* presently not a fail */
	    XData[word] |= mbit;
	    if (XCnt[Xloc] == 0)
		XFList[NXF++] = Xloc;
	    XCnt[Xloc]++;

	    NFails++;
	    DNum.SetDirty();

	    return TRUE;
	}
    }
    return FALSE;
}

void ev_MemCacheXData::
Reset ()
{
    if (NFails > 0) {
    	int ii = 0;
	if (NumY < 32) {
	    int NYP = evWordConfig[NumY].NPW;
	    for (ii = 0; ii < NXF; ii++) {
	    	int elem = XFList[ii];
	    	XData[elem / NYP] = 0;			/* just get the whole data */
	    	XCnt[elem] = 0;
	    }
	}
	else {
	    int WPE = NumY >> 5;
	    for (ii = 0; ii < NXF; ii++) {
	    	int elem = XFList[ii];
	    	memset(&(XData[elem * WPE]), char(0), WPE * sizeof(unsigned32));
	    	XCnt[elem] = 0;
	    }
	}
	NXF = 0;
    	NFails = 0;
	DNum.SetDirty();
    }
}

static int evGetRealAddress(int addr)
{
    if (addr <= 1)
	return 1;
    if (addr <= 2)
	return 2;
    if (addr <= 4)
	return 4;
    if (addr <= 8)
	return 8;
    if (addr <= 16)
	return 16;
    return (addr + 31) & 0xFFFFFFE0;
}

void ev_MemCacheXData::
Config (int numx, int numy, int , ev_MemDNumber dnum)
{
    int rnx = evGetRealAddress(numx);
    int rny = evGetRealAddress(numy);
    if ((rnx != NumX) || (rny != NumY)) {
	Zap();
	NWords = (rnx * rny) >> 5;
	if (NWords > 0) {
				/* Configure X perspective */
	    XData = new unsigned32[NWords];
	    memset(XData, char(0), NWords * sizeof(unsigned32));
	    XCnt = new unsigned32[rnx];
	    memset(XCnt, char(0), rnx * sizeof(unsigned32));
	    XFList = new unsigned32[rnx];
	    memset(XFList, char(0), rnx * sizeof(unsigned32));
	}
    	NumX = rnx;
    	NumY = rny;
    }
    else
    	Reset();
    DNum = dnum;
    DNum.SetDirty();
}

void ev_MemCacheXData::
Config (int numx, int numy, int numd, int dnum)
{
    DNum.Set(dnum);
    Config(numx, numy, numd, DNum);
}

int ev_MemCacheXData::
MemoryUsed () const
{
    int size = sizeof (*this) + (NWords * sizeof(unsigned32)) + (NumX * 2 * sizeof(unsigned32));
    return size;
}

void ev_MemCacheXData::
Zap()
{
    if (XData != NULL) {
	delete[] XData;
	XData = NULL;
    }
    if (XCnt != NULL) {
	delete[] XCnt;
	XCnt = NULL;
    }
    if (XFList != NULL) {
	delete[] XFList;
	XFList = NULL;
    }
    NWords = 0;
    NXF = NumX = NumY = 0;
    NFails = 0;
}

int32 ev_MemCacheXData::
FetchXFails(int32 start, int32 max, VIntArray &XArr, VIntArray &YArr) const
{
    int ret = 0;
    if ((start < max) && (NFails > 0)) {
	int rmax = max - start;
	int NF = (NFails < rmax) ? NFails : rmax;
	XArr.PreSize(start + NF - 1);
	int *xa = XArr.GetArray();
	YArr.PreSize(start + NF - 1);
	int *ya = YArr.GetArray();
	if (NumY < 32) {
	    int word = 0;
	    int NPW = evWordConfig[NumY].NPW;
	    for (int xv = 0; xv < NumX; xv += NPW) {
		if (XData[word] != 0) {
		    unsigned32 mask = 0x80000000;
		    unsigned32 WD = XData[word];
		    for (int xadd = 0; xadd < NPW; xadd++) {
			for (int yv = 0; yv < NumY; yv++) {
			    if (WD & mask) {
				xa[start + ret] = xv + xadd;
				ya[start + ret] = yv;
				ret++;
				if (ret >= rmax)
				    return ret;
			    }
			    mask >>= 1;
			}
		    }
		}
		word++;
	    }
	}
	else {
	    int word = 0;
	    int NWPY = NumY >> 5;
	    for (int xv = 0; xv < NumX; xv++) {
		if (XCnt[xv] > 0) {
		    for (int yw = 0; yw < NWPY; yw++) {
	    	    	if (XData[word] != 0) {
			    unsigned32 WD = XData[word];
			    int yv = yw * 32;
			    for (int ii = 0; ii < 32; ii++) {
			    	if (WD & (0x80000000 >> ii)) {
				    xa[start + ret] = xv;
				    ya[start + ret] = yv;
				    ret++;
				    if (ret >= rmax)
				    	return ret;
			    	}
			    	yv++;
			    }
		    	}
		    	word++;
		    }
		}
		else
		    word += NWPY;
	    }
	}
    }
    return ret;
}

int32 ev_MemCacheXData::
FetchFails (int32 start, int32 max, VIntArray &XArr, VIntArray &YArr, VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection) const
{
    int ret = FetchXFails(start, max, XArr, YArr);
    if (ret > 0) {
    	int dnum = DNum.GetD();
    	int zloc = DNum.GetZ();
	ZArr.PreSize(start + ret);
	int *zdata = ZArr.GetArray();
	DArr.PreSize(start + ret);
	int *ddata = DArr.GetArray();
	for (int ii = 0; ii < ret; ii++) {
	    zdata[start + ii] = zloc;
	    ddata[start + ii] = dnum;
	}
    }
    return ret;
}

int32 ev_MemCacheXData::
FetchFails (int32 start, int32 max, VIntArray &RowArr, VIntArray &ColArr, EVM_FailsSortSelection) const
{
    int ret = FetchXFails(start, max, RowArr, ColArr);
    return ret;
}

boolean ev_MemCacheXData::
RemoveFail (int Xloc, int Yloc)
{
    if ((Xloc >= 0) && (Xloc < NumX) && (Yloc >= 0) && (Yloc < NumY)) {
	unsigned32 bit = (Xloc * NumY) + Yloc;		/* Y is inside of X */
	int word = bit >> 5;
	unsigned32 mbit = 0x80000000 >> (bit & 0x1F);
	if (XData[word] & mbit) {			/* presently a fail */
	    XData[word] &= ~mbit;
	    XCnt[Xloc]--;
	    if (XCnt[Xloc] == 0) {			/* remove element from XFList */
		for (int ii = 0; ii < NXF; ii++) {
		    if (XFList[ii] == Xloc) {
			XFList[ii] = XFList[NXF - 1];	/* last one will be a copy, no bit deal */
			NXF--;
			break;
		    }
		}
	    }

	    NFails--;
	    DNum.SetDirty();
	    return TRUE;
	}
    }
    return FALSE;
}

unsigned32 ev_MemCacheXData::
GetXWord (int num) const
{
    if ((num >= 0) && (num < NWords))
	return XData[num];
    return 0;
}

/* ***************************************************************************** */
/* ev_MemCacheXData class */

ev_MemCacheYData::
ev_MemCacheYData() :	ev_MemCacheBaseData(EVM_YDataBit),
			NumX(0), NumY(0), YData(NULL), YCnt(NULL), NYF(0), YFList(NULL)
{
}

ev_MemCacheYData::
~ev_MemCacheYData()
{
    Zap();
}

int ev_MemCacheYData::
AccumFails(const ev_MemCacheBaseData &other)
{
    if ((other.GetConfig() == EVM_YDataBit) && (other.NumFails() > 0))
	return AccumulateFails(*((const ev_MemCacheYData *)&other));
    return NFails;
}

int ev_MemCacheYData::
AccumulateFails(const ev_MemCacheYData &other)
{
    if (other.NFails > 0) {
	VIntArray XA, YA;
	int max = other.NFails * 2;
	int num = other.FetchFails(0, max, XA, YA, EVM_FailSortDefault);
	int *xlocs = XA.GetArray();
	int *ylocs = YA.GetArray();
	for (int ii = 0; ii < num; ii++)
	    AddFail(xlocs[ii], ylocs[ii]);
    }
    return NFails;
}

boolean ev_MemCacheYData::
AddFail (int Xloc, int Yloc)
{
    if ((Xloc >= 0) && (Xloc < NumX) && (Yloc >= 0) && (Yloc < NumY)) {
	unsigned32 bit = (Yloc * NumX) + Xloc;		/* X is inside of Y */
	int word = bit >> 5;
	unsigned32 mbit = 0x80000000 >> (bit & 0x1F);
	if ((YData[word] & mbit) == 0) {		/* presently not a fail */
	    YData[word] |= mbit;
	    if (YCnt[Yloc] == 0)
		YFList[NYF++] = Yloc;
	    YCnt[Yloc]++;
	    NFails++;
	    DNum.SetDirty();

	    return TRUE;
	}
    }
    return FALSE;
}

void ev_MemCacheYData::
Reset ()
{
    if (NFails > 0) {
    	int ii = 0;
	if (NumX < 32) {
	    int NXP = evWordConfig[NumX].NPW;
	    for (ii = 0; ii < NYF; ii++) {
	    	int elem = YFList[ii];
	    	YData[elem / NXP] = 0;			/* just get the whole data */
	    	YCnt[elem] = 0;
	    }
	}
	else {
	    int WPE = NumX >> 5;
	    for (ii = 0; ii < NYF; ii++) {
	    	int elem = YFList[ii];
	    	memset(&(YData[elem * WPE]), char(0), WPE * sizeof(unsigned32));
	    	YCnt[elem] = 0;
	    }
	}
	NYF = 0;
    	NFails = 0;
	DNum.SetDirty();
    }
}

void ev_MemCacheYData::
Config (int numx, int numy, int , ev_MemDNumber dnum)
{
    int rnx = evGetRealAddress(numx);
    int rny = evGetRealAddress(numy);
    if ((rnx != NumX) || (rny != NumY)) {
	Zap();
	NWords = (rnx * rny) >> 5;
	if (NWords > 0) {
				/* Configure Y perspective */
	    YData = new unsigned32[NWords];
	    memset(YData, char(0), NWords * sizeof(unsigned32));
	    YCnt = new unsigned32[rny];
	    memset(YCnt, char(0), rny * sizeof(unsigned32));
	    YFList = new unsigned32[rny];
	    memset(YFList, char(0), rny * sizeof(unsigned32));
	}
    	NumX = rnx;
    	NumY = rny;
    }
    else
    	Reset();
    DNum = dnum;
    DNum.SetDirty();
}

void ev_MemCacheYData::
Config (int numx, int numy, int numd, int dnum)
{
    DNum.Set(dnum);
    Config(numx, numy, numd, DNum);
}

int ev_MemCacheYData::
MemoryUsed () const
{
    int size = sizeof (*this) + (NWords * sizeof(unsigned32)) + (NumY * 2 * sizeof(unsigned32));
    return size;
}

void ev_MemCacheYData::
Zap()
{
    if (YData != NULL) {
	delete[] YData;
	YData = NULL;
    }
    if (YCnt != NULL) {
	delete[] YCnt;
	YCnt = NULL;
    }
    if (YFList != NULL) {
	delete[] YFList;
	YFList = NULL;
    }
    NWords = 0;
    NYF = NumX = NumY = 0;
    NFails = 0;
}

int32 ev_MemCacheYData::
FetchYFails(int32 start, int32 max, VIntArray &XArr, VIntArray &YArr) const
{
    int ret = 0;
    if ((start < max) && (NFails > 0)) {
	int rmax = max - start;
	int NF = (NFails < rmax) ? NFails : rmax;
	YArr.PreSize(start + NF - 1);
	int *ya = YArr.GetArray();
	XArr.PreSize(start + NF - 1);
	int *xa = XArr.GetArray();
	if (NumX < 32) {
	    int word = 0;
	    int NPW = evWordConfig[NumX].NPW;
	    for (int yv = 0; yv < NumY; yv += NPW) {
		if (YData[word] != 0) {
		    unsigned32 mask = 0x80000000;
		    unsigned32 WD = YData[word];
		    for (int yadd = 0; yadd < NPW; yadd++) {
			for (int xv = 0; xv < NumX; xv++) {
			    if (WD & mask) {
				ya[start + ret] = yv + yadd;
				xa[start + ret] = xv;
				ret++;
				if (ret >= rmax)
				    return ret;
			    }
			    mask >>= 1;
			}
		    }
		}
		word++;
	    }
	}
	else {
	    int word = 0;
	    int NWPX = NumX >> 5;
	    for (int yv = 0; yv < NumY; yv++) {
		if (YCnt[yv] > 0) {
		    for (int xw = 0; xw < NWPX; xw++) {
	    	    	if (YData[word] != 0) {
			    unsigned32 WD = YData[word];
			    int xv = xw * 32;
			    for (int ii = 0; ii < 32; ii++) {
			    	if (WD & (0x80000000 >> ii)) {
				    ya[start + ret] = yv;
				    xa[start + ret] = xv;
				    ret++;
				    if (ret >= rmax)
				    	return ret;
			    	}
			    	xv++;
			    }
		    	}
		    	word++;
		    }
		}
		else
		    word += NWPX;
	    }
	}
    }
    return ret;
}
int32 ev_MemCacheYData::
FetchFails (int32 start, int32 max, VIntArray &XArr, VIntArray &YArr, VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection) const
{
    int ret = FetchYFails(start, max, XArr, YArr);
    if (ret > 0) {
    	int dnum = DNum.GetD();
    	int zloc = DNum.GetZ();
	ZArr.PreSize(start + ret);
	int *zdata = ZArr.GetArray();
	DArr.PreSize(start + ret);
	int *ddata = DArr.GetArray();
	for (int ii = 0; ii < ret; ii++) {
	    zdata[start + ii] = zloc;
	    ddata[start + ii] = dnum;
	}
    }
    return ret;
}

int32 ev_MemCacheYData::
FetchFails (int32 start, int32 max, VIntArray &RowArr, VIntArray &ColArr, EVM_FailsSortSelection) const
{
    int ret = FetchYFails(start, max, RowArr, ColArr);
    return ret;
}

boolean ev_MemCacheYData::
RemoveFail (int Xloc, int Yloc)
{
    if ((Xloc >= 0) && (Xloc < NumX) && (Yloc >= 0) && (Yloc < NumY)) {
	unsigned32 bit = (Yloc * NumX) + Xloc;		/* X is inside of Y */
	int word = bit >> 5;
	unsigned32 mbit = 0x80000000 >> (bit & 0x1F);
	if (YData[word] & mbit) {			/* presently a fail */
	    YData[word] &= ~mbit;
	    YCnt[Yloc]--;
	    if (YCnt[Yloc] == 0) {
		for (int ii = 0; ii < NYF; ii++) {
		    if (YFList[ii] == Yloc) {
			YFList[ii] = YFList[NYF - 1];	/* last one will be a copy, no bit deal */
			NYF--;
			break;
		    }
		}
	    }
	    NFails--;
	    DNum.SetDirty();
	    return TRUE;
	}
    }
    return FALSE;
}

unsigned32 ev_MemCacheYData::
GetYWord (int num) const
{
    if ((num >= 0) && (num < NWords))
	return YData[num];
    return 0;
}

/* ***************************************************************************** */
/* In SPR 110140, I effectively removed the ev_MemCacheAxis and ev_MemCacheElement
classes and folded their functionality directly into the ev_MemCacheData class. The
reason was that the performance profile showed that the layers were taking the
majority of the compute cycles. We had already changed the design to disable one
of the two ev_MemCacheAxis objects in extreme configurations due to memory use
issues. But those configurations have started to become the norm. So I determined
that in order to save both memory and performance, I had to remove the layered
approach and I had to come up with a memory efficient approach to configurations
where either the X or Y axis is less than 32 bits. The following is the result
of that change which reduced the normal time to execute ProcessFails (now called
LazyProcessFails) to one third the time of the previous. The change also resulted
in a significant reduction of the memory in unbalanced configurations.
   This design approach for the ev_MemCacheData is to store two perspectives of
the fails. In both cases, one bit per memory position is kept. The difference
between the two perspectives is which address (X or Y), making the two structures
90 degrees off each other. The class stores two basic arrays, one for the X
perspective and one for the Y perspective. For each perspective the following
members and functionality is maintained (given the term '#' identifying X or Y):

Num# 		: Number of address locations on this axis. Each address location
		  is also called an element and used to be stored in an 
		  ev_MemCacheElement.
#Data		: Array of 32 bit unsigned integers storing the fails. The perspective
		  is kept on the outside and the opposing on the inside. If the
		  perspective is X and it has 7 bits (128 address values) and the
		  opposing is Y and it has 6 bits (64 address values), then this
		  array would be 256 words long ((128 x 64 bits) / 32 bits per word).
		  The first two words would be all 64 Y bits for X = 0, the second
		  two words would be all 64 Y bits for X = 1, etc.
#Cnt		: For each address location, the number of opposing address locations
		  that are failing. 
N#F		: Number of failing address locations. Will represent the number of
		  #Cnt locations that are greater than zero.
#FList		: Failing address list. An arbitrary list of the address values that
		  are failing. This is sized to the maximum number of addresses in
		  the Config method but only the N#F number of them are valid at any
		  given time.

    You will find that many of the methods look redundant and linear. This is 
intentional due to the overhead. To layer it would reduce the performane due
to the millions of times that each routine is executed. If you find a bug in
one of these routines, keep in mind that for every action there is four
configurations, each with it's own code. There will be an X perspective routine
for Y less than 32 bits, an X perspective routine for Y greater than or equal
to 32 bits, a Y perspective routine for X less than 32 bits, and a Y perspective
routine for X greater than or equal to 32 bits.

    There is an ART test (MemoryBitMap.as_ghost) that shakes out most of this
functionality but it does not measure performance. But the ART test does run
in Quantify on the SPARC cpus.
*/

ev_MemCacheData::
ev_MemCacheData () : 	ev_MemCacheBaseData(EVM_FullDataBit),
			NumX(0), XData(NULL), XCnt(NULL), NXF(0), XFList(NULL),
			NumY(0), YData(NULL), YCnt(NULL), NYF(0), YFList(NULL)
{
}

ev_MemCacheData::
ev_MemCacheData (const ev_MemCacheData &other) :  ev_MemCacheBaseData(EVM_FullDataBit),
			NumX(0), XData(NULL), XCnt(NULL), NXF(0), XFList(NULL),
			NumY(0), YData(NULL), YCnt(NULL), NYF(0), YFList(NULL)
{
    *this = other;
}

ev_MemCacheData::
~ev_MemCacheData ()
{
    Zap();
}

void ev_MemCacheData::
Zap()
{
    if (XData != NULL) {
	delete[] XData;
	XData = NULL;
    }
    if (XCnt != NULL) {
	delete[] XCnt;
	XCnt = NULL;
    }
    if (XFList != NULL) {
	delete[] XFList;
	XFList = NULL;
    }
    if (YData != NULL) {
	delete[] YData;
	YData = NULL;
    }
    if (YCnt != NULL) {
	delete[] YCnt;
	YCnt = NULL;
    }
    if (YFList != NULL) {
	delete[] YFList;
	YFList = NULL;
    }
    NWords = 0;
    NXF = NYF = NumX = NumY = 0;
    NFails = 0;
}

ev_MemCacheData &ev_MemCacheData::
operator = (const ev_MemCacheData &other)
{
    if ((NumX != other.NumX) || (NumY != other.NumY) || (NWords != other.NWords))
	Config(other.NumX, other.NumY, 0, DNum);
    NFails = other.NFails;
    DNum.SetDirty();
    NXF = other.NXF;
    NYF = other.NYF;
    if (other.XData != NULL)
	memcpy(XData, other.XData, NWords * sizeof(unsigned32));
    if (other.XCnt != NULL)
	memcpy(XCnt, other.XCnt, NumX * sizeof(unsigned32));
    if ((other.XFList != NULL) && (other.NXF > 0))
	memcpy(XFList, other.XFList, other.NXF * sizeof(unsigned32));
    if (other.YData != NULL)
	memcpy(YData, other.YData, NWords * sizeof(unsigned32));
    if (other.YCnt != NULL)
	memcpy(YCnt, other.YCnt, NumY * sizeof(unsigned32));
    if ((other.YFList != NULL) && (other.NYF > 0))
	memcpy(YFList, other.YFList, other.NYF * sizeof(unsigned32));
    return *this;
}

void ev_MemCacheData::
CopyWorkingData(const ev_MemCacheBaseData &other)
{
    switch(other.GetConfig()) {
	case EVM_FullDataBit:
	    CopyWork(*((const ev_MemCacheData *)&other));
	    break;
	case EVM_XDataBit:
	    CopyWork(*((const ev_MemCacheXData *)&other));
	    break;
	case EVM_YDataBit:
	    CopyWork(*((const ev_MemCacheYData *)&other));
	    break;
	default:
	    break;
    }
}

void ev_MemCacheData::
CopyWork(const ev_MemCacheXData &other)
{
    if ((NumX != other.NumX) || (NumY != other.NumY) || (NWords != other.NWords))
	Config(other.NumX, other.NumY, 0, other.DNum);
    else
    	Reset();
    DNum = other.DNum;
    DNum.SetDirty();
    NFails = other.NFails;
    if (NFails > 0) {
	VIntArray XA, YA;
    	int max = other.NFails * 2;
	int num = other.FetchXFails(0, max, XA, YA);
	int *xlocs = XA.GetArray();
	int *ylocs = YA.GetArray();
	for (int ii = 0; ii < num; ii++) {
	    int Xloc = xlocs[ii];
	    int Yloc = ylocs[ii];
	    unsigned32 bit = (Xloc * NumY) + Yloc;		/* Y is inside of X */
	    int word = bit >> 5;
	    unsigned32 mbit = 0x80000000 >> (bit & 0x1F);

	    XData[word] |= mbit;
	    if (XCnt[Xloc] == 0)
		XFList[NXF++] = Xloc;
	    XCnt[Xloc]++;

	    bit = (Yloc * NumX) + Xloc;			/* X is inside of Y */
	    word = bit >> 5;
	    YData[word] |= (0x80000000 >> (bit & 0x1F));
	    if (YCnt[Yloc] == 0)
		YFList[NYF++] = Yloc;
	    YCnt[Yloc]++;
	}
    }
}

void ev_MemCacheData::
CopyWork(const ev_MemCacheYData &other)
{
    if ((NumX != other.NumX) || (NumY != other.NumY) || (NWords != other.NWords))
	Config(other.NumX, other.NumY, 0, other.DNum);
    else
    	Reset();
    DNum = other.DNum;
    DNum.SetDirty();
    NFails = other.NFails;
    if (NFails > 0) {
	VIntArray XA, YA;
    	int max = other.NFails * 2;
	int num = other.FetchYFails(0, max, XA, YA);
	int *xlocs = XA.GetArray();
	int *ylocs = YA.GetArray();
	for (int ii = 0; ii < num; ii++) {
	    int Xloc = xlocs[ii];
	    int Yloc = ylocs[ii];
	    unsigned32 bit = (Xloc * NumY) + Yloc;		/* Y is inside of X */
	    int word = bit >> 5;
	    unsigned32 mbit = 0x80000000 >> (bit & 0x1F);

	    XData[word] |= mbit;
	    if (XCnt[Xloc] == 0)
		XFList[NXF++] = Xloc;
	    XCnt[Xloc]++;

	    bit = (Yloc * NumX) + Xloc;			/* X is inside of Y */
	    word = bit >> 5;
	    YData[word] |= (0x80000000 >> (bit & 0x1F));
	    if (YCnt[Yloc] == 0)
		YFList[NYF++] = Yloc;
	    YCnt[Yloc]++;
	}
    }
}

void ev_MemCacheData::
CopyWork(const ev_MemCacheData &other)
{
    if ((NumX != other.NumX) || (NumY != other.NumY) || (NWords != other.NWords))
	Config(other.NumX, other.NumY, 0, other.DNum);
    else
    	Reset();
    DNum = other.DNum;
    NFails = other.NFails;
    int ii = 0;
    if ((other.NWords > 4096) || (other.NFails <= 64)) {	/* compromise for performance */
					/* copy X information */
	if (other.NumY < 32) {
	    int NPW = evWordConfig[other.NumY].NPW;
    	    for (ii = 0; ii < other.NXF; ii++) {
	        int elem = other.XFList[ii];
		int word = elem / NPW;
		XData[word] = other.XData[word];
		XCnt[elem] = other.XCnt[elem];
		XFList[NXF++] = elem;
	    }
	}
	else {
	    int NWP = NumY >> 5;
    	    for (ii = 0; ii < other.NXF; ii++) {
	        int elem = other.XFList[ii];
		int word = elem * NWP;
		memcpy(&(XData[word]), &(other.XData[word]), NWP * sizeof(unsigned32));
		XCnt[elem] = other.XCnt[elem];
		XFList[NXF++] = elem;
	    }
	}
					/* copy Y information */
	if (other.NumX < 32) {
	    int NPW = evWordConfig[other.NumX].NPW;
    	    for (ii = 0; ii < other.NYF; ii++) {
	        int elem = other.YFList[ii];
		int word = elem / NPW;
		YData[word] = other.YData[word];
		YCnt[elem] = other.YCnt[elem];
		YFList[NYF++] = elem;
	    }
	}
	else {
	    int NWP = NumX >> 5;
    	    for (ii = 0; ii < other.NYF; ii++) {
	        int elem = other.YFList[ii];
		int word = elem * NWP;
		memcpy(&(YData[word]), &(other.YData[word]), NWP * sizeof(unsigned32));
		YCnt[elem] = other.YCnt[elem];
		YFList[NYF++] = elem;
	    }
	}
    }
    else {
    	NXF = other.NXF;
    	NYF = other.NYF;
    	if (other.XData != NULL)
	    memcpy(XData, other.XData, NWords * sizeof(unsigned32));
    	if (other.XCnt != NULL)
	    memcpy(XCnt, other.XCnt, NumX * sizeof(unsigned32));
    	if ((other.XFList != NULL) && (other.NXF > 0))
	    memcpy(XFList, other.XFList, other.NXF * sizeof(unsigned32));
    	if (other.YData != NULL)
	    memcpy(YData, other.YData, NWords * sizeof(unsigned32));
    	if (other.YCnt != NULL)
	    memcpy(YCnt, other.YCnt, NumY * sizeof(unsigned32));
        if ((other.YFList != NULL) && (other.NYF > 0))
	    memcpy(YFList, other.YFList, other.NYF * sizeof(unsigned32));
    }
}

int ev_MemCacheData::
AccumFails(const ev_MemCacheBaseData &other)
{
    if (other.GetConfig() == EVM_FullDataBit)
	return AccumulateFails(*((const ev_MemCacheData *)&other));
    return NFails;
}

int ev_MemCacheData::
AccumulateFails(const ev_MemCacheData &other)
{
    if (other.NFails > 0) {
	VIntArray XA, YA;
	int max = other.NFails * 2;
	int num = (NYF < NXF) ? other.FetchYFails(0, max, XA, YA) : other.FetchXFails(0, max, XA, YA);
	int *xlocs = XA.GetArray();
	int *ylocs = YA.GetArray();
	for (int ii = 0; ii < num; ii++)
	    AddFail(xlocs[ii], ylocs[ii]);
    }
    return NFails;
}

boolean ev_MemCacheData::
AddFail (int Xloc, int Yloc)
{   
    if ((Xloc >= 0) && (Xloc < NumX) && (Yloc >= 0) && (Yloc < NumY)) {
	unsigned32 bit = (Xloc * NumY) + Yloc;		/* Y is inside of X */
	int word = bit >> 5;
	unsigned32 mbit = 0x80000000 >> (bit & 0x1F);
	if ((XData[word] & mbit) == 0) {		/* presently not a fail */
	    XData[word] |= mbit;
	    if (XCnt[Xloc] == 0)
		XFList[NXF++] = Xloc;
	    XCnt[Xloc]++;

	    bit = (Yloc * NumX) + Xloc;			/* X is inside of Y */
	    word = bit >> 5;
	    YData[word] |= (0x80000000 >> (bit & 0x1F));
	    if (YCnt[Yloc] == 0)
		YFList[NYF++] = Yloc;
	    YCnt[Yloc]++;
	    NFails++;
	    DNum.SetDirty();

	    return TRUE;
	}
    }
    return FALSE;
}

boolean ev_MemCacheData::
RemoveFail (int Xloc, int Yloc)
{
    if ((Xloc >= 0) && (Xloc < NumX) && (Yloc >= 0) && (Yloc < NumY)) {
	unsigned32 bit = (Xloc * NumY) + Yloc;		/* Y is inside of X */
	int word = bit >> 5;
	unsigned32 mbit = 0x80000000 >> (bit & 0x1F);
	if (XData[word] & mbit) {			/* presently a fail */
	    XData[word] &= ~mbit;
	    XCnt[Xloc]--;
	    if (XCnt[Xloc] == 0) {			/* remove element from XFList */
		for (int ii = 0; ii < NXF; ii++) {
		    if (XFList[ii] == Xloc) {
			XFList[ii] = XFList[NXF - 1];	/* last one will be a copy, no bit deal */
			NXF--;
			break;
		    }
		}
	    }

	    bit = (Yloc * NumX) + Xloc;			/* X is inside of Y */
	    word = bit >> 5;
	    YData[word] &= ~(0x80000000 >> (bit & 0x1F));
	    YCnt[Yloc]--;
	    if (YCnt[Yloc] == 0) {
		for (int ii = 0; ii < NYF; ii++) {
		    if (YFList[ii] == Yloc) {
			YFList[ii] = YFList[NYF - 1];	/* last one will be a copy, no bit deal */
			NYF--;
			break;
		    }
		}
	    }
	    NFails--;
	    DNum.SetDirty();
	    return TRUE;
	}
    }
    return FALSE;
}

unsigned32 evMask16[2] = {
    0xFFFF,
    0xFFFF0000
};

unsigned32 evMask8[4] = {
    0xFF,
    0xFF00,
    0xFF0000,
    0xFF000000
};

int ev_MemCacheData::
RemoveFails (EV_FailRecordStatus type, int elem) {
    int ret = 0, ii = 0;
    if (type == EV_XAddress) {
	if ((elem >= 0) && (elem < NumX)) {		/* if valid input */
	    ret = XCnt[elem];				/* get return value */
	    if (ret > 0) {				/* and there is failures */
						/* clear out X first */
						/* Y is inside of X in XData */
		if (NumY < 32) {			/* less than a word */
		    int NPW = evWordConfig[NumY].NPW;
		    int word = elem / NPW;
		    int WOff = elem & (NPW - 1);
		    unsigned32 mbit = evWordConfig[NumY].Mask >> (WOff * evWordConfig[NumY].RNB);
		    XData[word] &= ~mbit;
		}
		else {					/* Y is 32 or greater */
		   int NWPY = NumY >> 5;
		   int word = (elem * NumY) >> 5;
		   for (int yw = 0; yw < NWPY; yw++)
			XData[word++] = 0;
		}
		for (ii = 0; ii < NXF; ii++) {
		    if (XFList[ii] == elem) {
			XFList[ii] = XFList[NXF - 1];	/* last one will be a copy, no bit deal */
			NXF--;
			break;
		    }
		}
		XCnt[elem] = 0;
						/* clear out Y second */
						/* X is inside of Y in YData */
		if (NumX < 32) {			/* less than a word */
		    for (int yn = NYF - 1; yn >= 0; yn--) {
			int yloc = YFList[yn];
			int bit = (yloc * NumX) + elem;
			int word = (bit >> 5);
			unsigned32 rmask = 0x80000000 >> (bit & 0x1F);
			if (YData[word] & rmask) {
			    YData[word] &= ~rmask;
			    YCnt[yloc]--;
			    if (YCnt[yloc] == 0) {
				YFList[yn] = YFList[NYF - 1];
				NYF--;
			    }
			}
		    }
		}
		else {					/* X is 32 or greater */
		   int NWPX = NumX >> 5;
		   int WOff = elem >> 5;
		   int mbit = 0x80000000 >> (elem & 0x1F);
		    for (int yn = NYF - 1; yn >= 0; yn--) {
			int yloc = YFList[yn];
			int word = (yloc * NWPX) + WOff;
			if (YData[word] & mbit) {
			    YData[word] &= ~mbit;
			    YCnt[yloc]--;
			    if (YCnt[yloc] == 0) {
				YFList[yn] = YFList[NYF - 1];
				NYF--;
			    }
			}
		    }
		}
		NFails -= ret;
		DNum.SetDirty();
	    }
	}
    }
    else if (type == EV_YAddress) {
	if ((elem >= 0) && (elem < NumY)) {		/* if valid input */
	    ret = YCnt[elem];				/* get return value */
	    if (ret > 0) {				/* and there is failures */
						/* clear out Y first */
						/* X is inside of Y in YData */
		if (NumX < 32) {			/* less than a word */
		    int NPW = evWordConfig[NumX].NPW;
		    int word = elem / NPW;
		    int WOff = elem & (NPW - 1);
		    unsigned32 mbit = evWordConfig[NumX].Mask >> (WOff * evWordConfig[NumX].RNB);
		    YData[word] &= ~mbit;
		}
		else {					/* X is 32 or greater */
		   int NWPX = NumX >> 5;
		   int word = (elem * NumX) >> 5;
		   for (int yw = 0; yw < NWPX; yw++)
			YData[word++] = 0;
		}
		for (ii = 0; ii < NYF; ii++) {
		    if (YFList[ii] == elem) {
			YFList[ii] = YFList[NYF - 1];	/* last one will be a copy, no bit deal */
			NYF--;
			break;
		    }
		}
		YCnt[elem] = 0;
						/* clear out X second */
						/* Y is inside of X in XData */
		if (NumY < 32) {			/* less than a word */
		    for (int xn = NXF - 1; xn >= 0; xn--) {
			int xloc = XFList[xn];
			int bit = (xloc * NumY) + elem;
			int word = (bit >> 5);
			unsigned32 rmask = 0x80000000 >> (bit & 0x1F);
			if (XData[word] & rmask) {
			    XData[word] &= ~rmask;
			    XCnt[xloc]--;
			    if (XCnt[xloc] == 0) {
				XFList[xn] = XFList[NXF - 1];
				NXF--;
			    }
			}
		    }
		}
		else {					/* Y is 32 or greater */
		   int NWPY = NumY >> 5;
		   int WOff = elem >> 5;
		   int mbit = 0x80000000 >> (elem & 0x1F);
		    for (int xn = NXF - 1; xn >= 0; xn--) {
			int xloc = XFList[xn];
			int word = (xloc * NWPY) + WOff;
			if (XData[word] & mbit) {
			    XData[word] &= ~mbit;
			    XCnt[xloc]--;
			    if (XCnt[xloc] == 0) {
				XFList[xn] = XFList[NXF - 1];
				NXF--;
			    }
			}
		    }
		}
		NFails -= ret;
		DNum.SetDirty();
	    }
	}
    }
    return ret;
}
          
void ev_MemCacheData::
Reset ()
{
    if (NFails > 0) {
    	int ii = 0;
	if (NumY < 32) {
	    int NYP = evWordConfig[NumY].NPW;
	    for (ii = 0; ii < NXF; ii++) {
	    	int elem = XFList[ii];
	    	XData[elem / NYP] = 0;			/* just get the whole data */
	    	XCnt[elem] = 0;
	    }
	}
	else {
	    int WPE = NumY >> 5;
	    for (ii = 0; ii < NXF; ii++) {
	    	int elem = XFList[ii];
	    	memset(&(XData[elem * WPE]), char(0), WPE * sizeof(unsigned32));
	    	XCnt[elem] = 0;
	    }
	}
	NXF = 0;
	if (NumX < 32) {
	    int NXP = evWordConfig[NumX].NPW;
	    for (ii = 0; ii < NYF; ii++) {
	    	int elem = YFList[ii];
	    	YData[elem / NXP] = 0;			/* just get the whole data */
	    	YCnt[elem] = 0;
	    }
	}
	else {
	    int WPE = NumX >> 5;
	    for (ii = 0; ii < NYF; ii++) {
	    	int elem = YFList[ii];
	    	memset(&(YData[elem * WPE]), char(0), WPE * sizeof(unsigned32));
	    	YCnt[elem] = 0;
	    }
	}
	NYF = 0;
    	NFails = 0;
	DNum.SetDirty();
    }
}

static void evDumpFails (int max, EV_SortFailRec *FData, int nfailing, int DNum)
{
    fprintf (stdout, "Data %d: nfailing = %d\n", DNum, nfailing);
    for (int zz = 0; zz < max; zz += 2) {
	if (zz >= nfailing)
	    break;
	fprintf (stdout, "NFails[%2d] = %d:%04d:%04d, NumFails[%2d] = %d:%04d:%04d\n", zz * 2, FData[zz].F.Type,
		FData[zz].F.Elem, FData[zz].F.NFails, zz + 1, FData[zz+1].F.Type, FData[zz+1].F.Elem, 
		FData[zz+1].F.NFails);
    }
}


int ev_MemCacheData::
ProcessSparseFails (EV_VMFlmyInfoArray &Sparse, int num)
{
    int NSparse = num;
    if (NFails > 0) {
	Sparse.PreSize(num + NFails);
	int ii = 0;
        int dnum = DNum.GetD();
        int znum = DNum.GetZ();
	int NXFailWords = (NXF * NumY) >> 5;
	int NYFailWords = (NYF * NumX) >> 5;
	if (NXFailWords < NYFailWords) {
						/* XData and XFList */
	    if (NumY < 32) {
	    	int NYP = evWordConfig[NumY].NPW;
	    	for (ii = 0; ii < NXF; ii++) {
		    int elem = XFList[ii];
		    unsigned32 mask = 0x80000000 >> ((elem & (NYP - 1)) * NumY);;
		    unsigned32 data = XData[elem / NYP];
		    for (int yb = 0; yb < NumY; yb++) {
			if (data & mask) {
                            EV_FlmyInfo &Rec = Sparse[NSparse++];
                            Rec.SparseFail.SetFields (elem, yb, znum, dnum);
			}
			mask >>= 1;
		    }
		}
	    }
	    else {
		int NYW = NumY >> 5;
	    	for (ii = 0; ii < NXF; ii++) {
		    int elem = XFList[ii];
		    int offs = elem * NYW;
		    for (int yw = 0; yw < NYW; yw++) {
			if (XData[offs + yw] != 0) {
			    unsigned32 data = XData[offs + yw];
			    int ystart = yw * 32;
		    	    for (int yb = 0; yb < 32; yb++) {
				if (data & (0x80000000 >> yb)) {
                            	    EV_FlmyInfo &Rec = Sparse[NSparse++];
                            	    Rec.SparseFail.SetFields (elem, ystart + yb, znum, dnum);
				}
			    }
			}
		    }
		}
	    }
	}
	else {
						/* YData and YFList */
	    if (NumX < 32) {
	    	int NXP = evWordConfig[NumX].NPW;
	    	for (ii = 0; ii < NYF; ii++) {
		    int elem = YFList[ii];
		    unsigned32 mask = 0x80000000 >> ((elem & (NXP - 1)) * NumX);;
		    unsigned32 data = YData[elem / NXP];
		    for (int xb = 0; xb < NumX; xb++) {
			if (data & mask) {
                            EV_FlmyInfo &Rec = Sparse[NSparse++];
                            Rec.SparseFail.SetFields (xb, elem, znum, dnum);
			}
			mask >>= 1;
		    }
		}
	    }
	    else {
		int NXW = NumX >> 5;
	    	for (ii = 0; ii < NYF; ii++) {
		    int elem = YFList[ii];
		    int offs = elem * NXW;
		    for (int xw = 0; xw < NXW; xw++) {
			if (YData[offs + xw] != 0) {
			    unsigned32 data = YData[offs + xw];
			    int xstart = xw * 32;
		    	    for (int xb = 0; xb < 32; xb++) {
				if (data & (0x80000000 >> xb)) {
                            	    EV_FlmyInfo &Rec = Sparse[NSparse++];
                            	    Rec.SparseFail.SetFields (xstart + xb, elem, znum, dnum);
				}
			    }
			}
		    }
		}
	    }
	}
    }
    return NSparse;
}

boolean ev_MemCacheData::
BuildStuckFailure(EV_FailRecordStatus type, EV_VMFlmyInfoArray &RowCol, int &NStuck, int elem, int zloc, int dnum)
{
    boolean ret = FALSE;
    int ii = 0;
    if (type == EV_XAddress) {			/* this X address for every Y address */
	if ((elem >= 0) && (elem < NumX)) {		/* if valid input */
	    if (XCnt[elem] > 1) { 		/* and there is remaining failures */
						/* Y is inside of X in XData */
		if (NumY < 32) {			/* less than a word */
		    int NPW = evWordConfig[NumY].NPW;
		    unsigned32 &data = XData[elem / NPW];
		    int WOff = elem & (NPW - 1);
		    unsigned32 mbit = 0x80000000 >> (WOff * evWordConfig[NumY].RNB);
		    int start = -1;
		    for (int yloc = 0; yloc <= NumY; yloc++) {
			if ((yloc < NumY) && (data & mbit)) {
			    if (start < 0)
				start = yloc;
			}
			else {
			    if (start >= 0) {
				if ((yloc - start) > 1) {
				    EV_FlmyInfo &Rec = RowCol[NStuck++];
				    Rec.RowColFail.Set (type, elem, start, yloc - 1, zloc, dnum);
						/* now clear out the failures */
				    unsigned32 ombit = mbit << 1;
				    for (int yb = yloc - 1; yb >= start; yb--) {
					data &= ~ombit;
					XCnt[elem]--;
            				int bit = (yb * NumX) + elem;                 /* X is inside of Y */
            				YData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            				YCnt[yb]--;
					NFails--;
				    	ombit <<= 1;
				    }
				    ret = TRUE;
				}
				start = -1;
			    }
			}
			mbit >>= 1;
		    }
		}
		else {					/* Y is 32 or greater */
		    int NWPY = NumY >> 5;
		    int word = (elem * NumY) >> 5;
		    int start = -1;
		    for (int yw = 0; yw < NWPY; yw++) {
			unsigned32 WD = XData[word];
			if (start >= 0) {
				/* if window is open and one of these bits are low, then process data */
			    if ((WD & 0xFFFFFFFF) != 0xFFFFFFFF) {
				for (ii = 0; ii < 32; ii++) {
				    if (WD & (0x80000000 >> ii)) {
					if (start < 0)
					    start = (yw * 32) + ii;
				    } else if (start >= 0) {
					int yloc = (yw * 32) + ii;
					if ((yloc - start) > 1) {
				    	    EV_FlmyInfo &Rec = RowCol[NStuck++];
				    	    Rec.RowColFail.Set (type, elem, start, yloc - 1, zloc, dnum);
						/* now clear out the failures */
						/* first do this word */
					    int yb = 0;
					    int rw = start >> 5;
					    int stbit = (rw == yw) ? start & 0x1F : 0;
				    	    for (yb = ii - 1; yb >= stbit; yb--) {
						XData[word] &= ~(0x80000000 >> yb);
						XCnt[elem]--;
						int yloc2 = (yloc & 0xFFFFFFE0) + yb;
            					int bit = (yloc2 * NumX) + elem; 	/* X is inside of Y */
            					YData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            					YCnt[yloc2]--;
						NFails--;
				    	    }
						/* now do any remaining words */
					    int rword = ((elem * NumY) >> 5) + rw;
					    for (int remw = rw; remw < yw; remw++) {
						if (remw > rw) {
						    XData[rword] = 0;
						    XCnt[elem] -= 32;
						    int yoff = remw * 32;
						    for (yb = 0; yb < 32; yb++) {
							int bit = (yoff * NumX) + elem;
            						YData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
							YCnt[yoff++]--;
						    }
						    NFails -= 32;
						}
						else {
				    	    	    for (yb = start & 0x1F; yb < 32; yb++) {
							XData[rword] &= ~(0x80000000 >> yb);
							XCnt[elem]--;
							int yloc2 = (remw * 32) + yb;
            						int bit = (yloc2 * NumX) + elem; 	/* X is inside of Y */
            						YData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            						YCnt[yloc2]--;
							NFails--;
				    	    	    }
						}
						rword++;
					    }
				    	    ret = TRUE;
					}
					start = -1;
				    }
				}
			    }
			}
			else {
				/* if window is closed and there is contiguous bits. */
			    if (((WD & 0xAAAAAAAA) != 0) && ((WD & 0x55555555) != 0)) {
				for (ii = 0; ii < 32; ii++) {
				    if (WD & (0x80000000 >> ii)) {
					if (start < 0)
					    start = (yw * 32) + ii;
				    } else if (start >= 0) {
					int yloc = (yw * 32) + ii;
					if ((yloc - start) > 1) {
							/* assume just this word if we get in here */
				    	    EV_FlmyInfo &Rec = RowCol[NStuck++];
				    	    Rec.RowColFail.Set (type, elem, start, yloc - 1, zloc, dnum);
						/* now clear out the failures */
				    	    for (int yb = ii - 1; yb >= (start & 0x1F); yb--) {
						XData[word] &= ~(0x80000000 >> yb);
						XCnt[elem]--;
						int yloc2 = (yloc & 0xFFFFFFE0) + yb;
            					int bit = (yloc2 * NumX) + elem; 	/* X is inside of Y */
            					YData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            					YCnt[yloc2]--;
						NFails--;
				    	    }
				    	    ret = TRUE;
					}
					start = -1;
				    }
				}
			    }
			    else if ((WD & 1) && (yw < (NWPY - 1)) && (XData[word + 1] & 0x80000000))
				start = (yw * 32) + 31;
			}
			word++;
		    }
		    if (start >= 0) {			/* clean up closing window */
			int yloc = (NWPY * 32);
			if ((yloc - start) > 1) {
		    	    EV_FlmyInfo &Rec = RowCol[NStuck++];
		    	    Rec.RowColFail.Set (type, elem, start, yloc - 1, zloc, dnum);
						/* now clear out the failures */
			    int yb = 0;
			    int rw = start >> 5;
			    int rword = ((elem * NumY) >> 5) + rw;
			    for (int remw = rw; remw < NWPY; remw++) {
				if (remw > rw) {
				    XData[rword] = 0;
				    XCnt[elem] -= 32;
				    int yoff = remw * 32;
				    for (yb = 0; yb < 32; yb++) {
					int bit = (yoff * NumX) + elem;
            				YData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
					YCnt[yoff++]--;
				    }
				    NFails -= 32;
				}
				else {
		    	    	    for (yb = start & 0x1F; yb < 32; yb++) {
					XData[rword] &= ~(0x80000000 >> yb);
					XCnt[elem]--;
					int yloc2 = (remw * 32) + yb;
        				int bit = (yloc2 * NumX) + elem; 	/* X is inside of Y */
            				YData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            				YCnt[yloc2]--;
					NFails--;
		    	    	    }
				}
				rword++;
			    }
		    	    ret = TRUE;
			}
		    }
		}
	    }
	}
    }
    else if (type == EV_YAddress) {
	if ((elem >= 0) && (elem < NumY)) {		/* if valid input */
	    if (YCnt[elem] > 1) { 		/* and there is remaining failures */
						/* X is inside of Y in YData */
		if (NumX < 32) {			/* less than a word */
		    int NPW = evWordConfig[NumX].NPW;
		    unsigned32 &data = YData[elem / NPW];
		    int WOff = elem & (NPW - 1);
		    unsigned32 mbit = 0x80000000 >> (WOff * evWordConfig[NumX].RNB);
		    int start = -1;
		    for (int xloc = 0; xloc <= NumX; xloc++) {
			if ((xloc < NumX) && (data & mbit)) {
			    if (start < 0)
				start = xloc;
			}
			else {
			    if (start >= 0) {
				if ((xloc - start) > 1) {
				    EV_FlmyInfo &Rec = RowCol[NStuck++];
				    Rec.RowColFail.Set (type, elem, start, xloc - 1, zloc, dnum);
						/* now clear out the failures */
				    unsigned32 ombit = mbit << 1;
				    for (int xb = xloc - 1; xb >= start; xb--) {
					data &= ~ombit;
					YCnt[elem]--;
            				int bit = (xb * NumY) + elem;                 /* Y is inside of X */
            				XData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            				XCnt[xb]--;
					NFails--;
				    	ombit <<= 1;
				    }
				    ret = TRUE;
				}
				start = -1;
			    }
			}
			mbit >>= 1;
		    }
		}
		else {					/* X is 32 or greater */
		    int NWPX = NumX >> 5;
		    int word = (elem * NumX) >> 5;
		    int start = -1;
		    for (int xw = 0; xw < NWPX; xw++) {
			unsigned32 WD = YData[word];
			if (start >= 0) {
				/* if window is open and one of these bits are low, then process data */
			    if ((WD & 0xFFFFFFFF) != 0xFFFFFFFF) {
				for (ii = 0; ii < 32; ii++) {
				    if (WD & (0x80000000 >> ii)) {
					if (start < 0)
					    start = (xw * 32) + ii;
				    } else if (start >= 0) {
					int xloc = (xw * 32) + ii;
					if ((xloc - start) > 1) {
				    	    EV_FlmyInfo &Rec = RowCol[NStuck++];
				    	    Rec.RowColFail.Set (type, elem, start, xloc - 1, zloc, dnum);
						/* now clear out the failures */
						/* first do this word */
					    int xb = 0;
					    int rw = start >> 5;
					    int stbit = (rw == xw) ? start & 0x1F : 0;
				    	    for (xb = ii - 1; xb >= stbit; xb--) {
						YData[word] &= ~(0x80000000 >> xb);
						YCnt[elem]--;
						int xloc2 = (xloc & 0xFFFFFFE0) + xb;
            					int bit = (xloc2 * NumY) + elem; 	/* Y is inside of X */
            					XData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            					XCnt[xloc2]--;
						NFails--;
				    	    }
						/* now do any remaining words */
					    int rword = ((elem * NumX) >> 5) + rw;
					    for (int remw = rw; remw < xw; remw++) {
						if (remw > rw) {
						    YData[rword] = 0;
						    YCnt[elem] -= 32;
						    int xoff = remw * 32;
						    for (xb = 0; xb < 32; xb++) {
							int bit = (xoff * NumY) + elem;
            						XData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
							XCnt[xoff++]--;
						    }
						    NFails -= 32;
						}
						else {
				    	    	    for (xb = start & 0x1F; xb < 32; xb++) {
							YData[rword] &= ~(0x80000000 >> xb);
							YCnt[elem]--;
							int xloc2 = (remw * 32) + xb;
            						int bit = (xloc2 * NumY) + elem; 	/* Y is inside of X */
            						XData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            						XCnt[xloc2]--;
							NFails--;
				    	    	    }
						}
						rword++;
					    }
				    	    ret = TRUE;
					}
					start = -1;
				    }
				}
			    }
			}
			else {
				/* if window is closed and there is contiguous bits. */
			    if (((WD & 0xAAAAAAAA) != 0) && ((WD & 0x55555555) != 0)) {
				for (ii = 0; ii < 32; ii++) {
				    if (WD & (0x80000000 >> ii)) {
					if (start < 0)
					    start = (xw * 32) + ii;
				    } else if (start >= 0) {
					int xloc = (xw * 32) + ii;
					if ((xloc - start) > 1) {
							/* assume just this word if we get in here */
				    	    EV_FlmyInfo &Rec = RowCol[NStuck++];
				    	    Rec.RowColFail.Set (type, elem, start, xloc - 1, zloc, dnum);
						/* now clear out the failures */
				    	    for (int xb = ii - 1; xb >= (start & 0x1F); xb--) {
						YData[word] &= ~(0x80000000 >> xb);
						YCnt[elem]--;
						int xloc2 = (xloc & 0xFFFFFFE0) + xb;
            					int bit = (xloc2 * NumY) + elem; 	/* Y is inside of X */
            					XData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            					XCnt[xloc2]--;
						NFails--;
				    	    }
				    	    ret = TRUE;
					}
					start = -1;
				    }
				}
			    }
			    else if ((WD & 1) && (xw < (NWPX - 1)) && (YData[word + 1] & 0x80000000))
				start = (xw * 32) + 31;
			}
			word++;
		    }
		    if (start >= 0) {			/* clean up closing window */
			int xloc = (NWPX * 32);
			if ((xloc - start) > 1) {
		    	    EV_FlmyInfo &Rec = RowCol[NStuck++];
		    	    Rec.RowColFail.Set (type, elem, start, xloc - 1, zloc, dnum);
						/* now clear out the failures */
			    int xb = 0;
			    int rw = start >> 5;
			    int rword = ((elem * NumX) >> 5) + rw;
			    for (int remw = rw; remw < NWPX; remw++) {
				if (remw > rw) {
				    YData[rword] = 0;
				    YCnt[elem] -= 32;
				    int xoff = remw * 32;
				    for (xb = 0; xb < 32; xb++) {
					int bit = (xoff * NumY) + elem;
            				XData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
					XCnt[xoff++]--;
				    }
				    NFails -= 32;
				}
				else {
		    	    	    for (xb = start & 0x1F; xb < 32; xb++) {
					YData[rword] &= ~(0x80000000 >> xb);
					YCnt[elem]--;
					int xloc2 = (remw * 32) + xb;
         				int bit = (xloc2 * NumY) + elem; 	/* Y is inside of X */
            				XData[bit >> 5] &= ~(0x80000000 >> (bit & 0x1F));
            				XCnt[xloc2]--;
					NFails--;
		    	    	    }
				}
				rword++;
			    }
		    	    ret = TRUE;
			}
		    }
		}
	    }
	}
    }
    return ret;
}

/* A stuck fail is considered two adjacent bits or more on a given perspective. This
routine looks at the addresses with the most failures first, converts any stucks
found, then removes those failures from both perspectives. This continues until each
failing address on both perspectives are processed or until all there are no more
than one fail on any address. The remaining fails are processed by ProcessSparseFails. */

int ev_MemCacheData::
ProcessStuckFails (EV_VMFlmyInfoArray &RowCol, int num)
{
    int nfailing = 0;
    int NumStuck = num;
    if (NFails > 1) {
	int nrecs = NXF + NYF;
	EV_SortFailRec *FData = (EV_SortFailRec *)alloca((nrecs + 1) * sizeof(EV_SortFailRec));
	if (NXF < NYF) {
	    nfailing = BuildXFails(FData, nrecs, 1, nfailing);
	    int Ystart = nfailing;
	    nfailing = BuildYFails(FData, nrecs, 1, nfailing);
	    if ((nfailing > 256) && (Ystart < (nfailing >> 2))) {
			/* process X first then come back and do Y if needed. This is an
			   optimization to reduce the order 'n' nature of the qsort routine. */
		NumStuck = ProcessStuckFails(FData, Ystart, RowCol, NumStuck);
		if (NFails < 2)
		    return NumStuck;
		return ProcessStuckFails(&(FData[Ystart]), nfailing - Ystart, RowCol, NumStuck);
	    }
	}
	else {
	    nfailing = BuildYFails(FData, nrecs, 1, nfailing);
	    int Xstart = nfailing;
	    nfailing = BuildXFails(FData, nrecs, 1, nfailing);
	    if ((nfailing > 256) && (Xstart < (nfailing >> 2))) {
			/* process Y first then come back and do X if needed. This is an
			   optimization to reduce the order 'n' nature of the qsort routine. */
		NumStuck = ProcessStuckFails(FData, Xstart, RowCol, NumStuck);
		if (NFails < 2)
		    return NumStuck;
		return ProcessStuckFails(&(FData[Xstart]), nfailing - Xstart, RowCol, NumStuck);
	    }
	}
	if (nfailing < 1)
	    return NumStuck;
	return ProcessStuckFails(FData, nfailing, RowCol, NumStuck);
    }
    return NumStuck;
}

int ev_MemCacheData::
ProcessStuckFails(EV_SortFailRec *FData, int nfailing, EV_VMFlmyInfoArray &RowCol, int num)
{
    int NumStuck = num;
    if ((NFails > 1) && (FData != NULL) && (nfailing > 0)) {
    	int dnum = DNum.GetD();
    	int zloc = DNum.GetZ();
        boolean revert_sort = ((EV_CURTP->Stage2()->GetControlFlags() & EVt_RevertMtoSort) != 0) ? TRUE : FALSE;
				/* first sort the failures by order of number of failures */
        qsort(FData, nfailing, sizeof(EV_SortFailRec), (revert_sort) ? RevertSortNumFails : SortNumFails);

	if (TR_DEBUG (TR_APG_SELECT, BIT_24, 0))
		evDumpFails ((NXF + NYF > 20) ? 20 : NXF + NYF, FData, nfailing, DNum.GetD());
	RowCol.PreSize(num + nfailing);

                /* second, process any fully stuck rows or columns and post clear the other array */
	int num_full_stuck = 0;
	int ii = 0;
	unsigned32 MinFull = (NumX < NumY) ? NumX : NumY;
	for (ii = 0; ii < nfailing; ii++) {
            if (FData[ii].F.Type == EV_XAddress) {
		if (FData[ii].S.NFails == NumY) {
                    EV_FlmyInfo &Rec = RowCol[NumStuck++];
		    Rec.RowColFail.Set (EV_XAddress, FData[ii].F.Elem, 0, NumY - 1, zloc, dnum);
		    RemoveFails(EV_XAddress, FData[ii].F.Elem);
		    FData[ii].F.Valid = FALSE;
		}
	    }
	    else {						/* Y address */
		if (FData[ii].S.NFails == NumX) {
                    EV_FlmyInfo &Rec = RowCol[NumStuck++];
		    Rec.RowColFail.Set (EV_YAddress, FData[ii].F.Elem, 0, NumX - 1, zloc, dnum);
		    RemoveFails(EV_YAddress, FData[ii].F.Elem);
		    FData[ii].F.Valid = FALSE;
		}
	    }
	    if (NFails < 2)
		break;
	    if (FData[ii].S.NFails < MinFull)
		break;
	}
		/* get the remaining stuck failures */
        int SaveNumStuck = NumStuck;
	if (NFails > 1) {
            for (ii = 0; ii < nfailing; ii++) {
	    	if (FData[ii].F.Valid) {
		    if (BuildStuckFailure(FData[ii].F.Type, RowCol, NumStuck, FData[ii].F.Elem, zloc, dnum))
		    	FData[ii].F.Valid = FALSE;
		    if (NFails < 2)
		    	break;
		}
	    }
        }
	if (NumStuck > SaveNumStuck) {				/* clear out the fail lists */
	    for (ii = NXF - 1; ii >= 0; ii--) {
		if (XCnt[XFList[ii]] < 1) {
		    XFList[ii] = XFList[NXF - 1];
		    NXF--;
		}
	    }
	    for (ii = NYF - 1; ii >= 0; ii--) {
		if (YCnt[YFList[ii]] < 1) {
		    YFList[ii] = YFList[NYF - 1];
		    NYF--;
		}
	    }
	}
    }
    return NumStuck;
}

void ev_MemCacheData::
Config (int numx, int numy, int , ev_MemDNumber dnum)
{
    int rnx = evGetRealAddress(numx);
    int rny = evGetRealAddress(numy);
    if ((rnx != NumX) || (rny != NumY)) {
	Zap();
	NWords = ((rnx * rny) >> 5) ? ((rnx * rny) >> 5) : 1;
	if (NWords > 0) {
				/* Configure X perspective */
	    XData = new unsigned32[NWords];
	    memset(XData, char(0), NWords * sizeof(unsigned32));
	    XCnt = new unsigned32[rnx];
	    memset(XCnt, char(0), rnx * sizeof(unsigned32));
	    XFList = new unsigned32[rnx];
	    memset(XFList, char(0), rnx * sizeof(unsigned32));
				/* Configure Y perspective */
	    YData = new unsigned32[NWords];
	    memset(YData, char(0), NWords * sizeof(unsigned32));
	    YCnt = new unsigned32[rny];
	    memset(YCnt, char(0), rny * sizeof(unsigned32));
	    YFList = new unsigned32[rny];
	    memset(YFList, char(0), rny * sizeof(unsigned32));
	}
    	NumX = rnx;
    	NumY = rny;
    }
    else
    	Reset();
    DNum = dnum;
    DNum.SetDirty();
}

void ev_MemCacheData::
Config (int numx, int numy, int numd, int dnum)
{
    DNum.Set(dnum);
    Config(numx, numy, numd, DNum);
}

int ev_MemCacheData::
BuildXFails (EV_SortFailRec *data, int data_size, unsigned32 threshold, int start_at) const
{
    int num = start_at;
    if (data == NULL)
        data_size = 0;
    for (int ii = 0; ii < NXF; ii++) {
        if (num >= data_size)
            break;
        unsigned32 elem = XFList[ii];
        unsigned32 nfails = XCnt[elem];
        if (nfails > threshold)
            data[num++].Set(EV_XAddress, elem, nfails);
    }
    return num;
}

int ev_MemCacheData::
BuildYFails (EV_SortFailRec *data, int data_size, unsigned32 threshold, int start_at) const
{
    int num = start_at;
    if (data == NULL)
        data_size = 0;
    for (int ii = 0; ii < NYF; ii++) {
        if (num >= data_size)
            break;
        unsigned32 elem = YFList[ii];
        unsigned32 nfails = YCnt[elem];
        if (nfails > threshold)
            data[num++].Set(EV_YAddress, elem, nfails);
    }
    return num;
}

ev_MemCacheElement *ev_MemCacheData::
GetElement (EV_FailRecordStatus type, int elem)
{
    if ((elem >= 0) && (((type == EV_XAddress) && (elem < NumX)) || ((type == EV_YAddress) && (elem < NumY)))) {
    	ev_MemCacheElement &ret = GetNextElement();
	ret.Config(this, type, elem);
	return &ret;
    }
    return NULL;
}

ev_MemCacheAxis *ev_MemCacheData::
GetAxis (EV_FailRecordStatus type)
{
    ev_MemCacheAxis &ret = GetNextAxis();
    ret.Config(this, type);
    return &ret;
}

unsigned32 ev_MemCacheData::
GetXWord (int num) const
{
    if ((num >= 0) && (num < NWords))
	return XData[num];
    return 0;
}

unsigned32 ev_MemCacheData::
GetYWord (int num) const
{
    if ((num >= 0) && (num < NWords))
	return YData[num];
    return 0;
}

int ev_MemCacheData::
MemoryUsed () const
{
    int size = sizeof (*this) + (NWords * 2 * sizeof(unsigned32)) + (NumX * 2 * sizeof(unsigned32)) +
			(NumY * 2 * sizeof(unsigned32));
    return size;
}

int32 ev_MemCacheData::
FetchXFails(int32 start, int32 max, VIntArray &XArr, VIntArray &YArr) const
{
    int ret = 0;
    if ((start < max) && (NFails > 0)) {
	int rmax = max - start;
	int NF = (NFails < rmax) ? NFails : rmax;
	XArr.PreSize(start + NF - 1);
	int *xa = XArr.GetArray();
	YArr.PreSize(start + NF - 1);
	int *ya = YArr.GetArray();
	if (NumY < 32) {
	    int word = 0;
	    int NPW = evWordConfig[NumY].NPW;
	    for (int xv = 0; xv < NumX; xv += NPW) {
		if (XData[word] != 0) {
		    unsigned32 mask = 0x80000000;
		    unsigned32 WD = XData[word];
		    for (int xadd = 0; xadd < NPW; xadd++) {
			for (int yv = 0; yv < NumY; yv++) {
			    if (WD & mask) {
				xa[start + ret] = xv + xadd;
				ya[start + ret] = yv;
				ret++;
				if (ret >= rmax)
				    return ret;
			    }
			    mask >>= 1;
			}
		    }
		}
		word++;
	    }
	}
	else {
	    int word = 0;
	    int NWPY = NumY >> 5;
	    for (int xv = 0; xv < NumX; xv++) {
		if (XCnt[xv] > 0) {
		    for (int yw = 0; yw < NWPY; yw++) {
	    	    	if (XData[word] != 0) {
			    unsigned32 WD = XData[word];
			    int yv = yw * 32;
			    for (int ii = 0; ii < 32; ii++) {
			    	if (WD & (0x80000000 >> ii)) {
				    xa[start + ret] = xv;
				    ya[start + ret] = yv;
				    ret++;
				    if (ret >= rmax)
				    	return ret;
			    	}
			    	yv++;
			    }
		    	}
		    	word++;
		    }
		}
		else
		    word += NWPY;
	    }
	}
    }
    return ret;
}

int32 ev_MemCacheData::
FetchYFails(int32 start, int32 max, VIntArray &XArr, VIntArray &YArr) const
{
    int ret = 0;
    if ((start < max) && (NFails > 0)) {
	int rmax = max - start;
	int NF = (NFails < rmax) ? NFails : rmax;
	YArr.PreSize(start + NF - 1);
	int *ya = YArr.GetArray();
	XArr.PreSize(start + NF - 1);
	int *xa = XArr.GetArray();
	if (NumX < 32) {
	    int word = 0;
	    int NPW = evWordConfig[NumX].NPW;
	    for (int yv = 0; yv < NumY; yv += NPW) {
		if (YData[word] != 0) {
		    unsigned32 mask = 0x80000000;
		    unsigned32 WD = YData[word];
		    for (int yadd = 0; yadd < NPW; yadd++) {
			for (int xv = 0; xv < NumX; xv++) {
			    if (WD & mask) {
				ya[start + ret] = yv + yadd;
				xa[start + ret] = xv;
				ret++;
				if (ret >= rmax)
				    return ret;
			    }
			    mask >>= 1;
			}
		    }
		}
		word++;
	    }
	}
	else {
	    int word = 0;
	    int NWPX = NumX >> 5;
	    for (int yv = 0; yv < NumY; yv++) {
		if (YCnt[yv] > 0) {
		    for (int xw = 0; xw < NWPX; xw++) {
	    	    	if (YData[word] != 0) {
			    unsigned32 WD = YData[word];
			    int xv = xw * 32;
			    for (int ii = 0; ii < 32; ii++) {
			    	if (WD & (0x80000000 >> ii)) {
				    ya[start + ret] = yv;
				    xa[start + ret] = xv;
				    ret++;
				    if (ret >= rmax)
				    	return ret;
			    	}
			    	xv++;
			    }
		    	}
		    	word++;
		    }
		}
		else
		    word += NWPX;
	    }
	}
    }
    return ret;
}

int32 ev_MemCacheData::
FetchFails (int32 start, int32 max, VIntArray &XArr, VIntArray &YArr, VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection sort) const
{
    int ret = start;
    switch (sort) {
    	case EVM_XDominantFailSort:
	    ret = FetchXFails(start, max, XArr, YArr);
	    break;
    	case EVM_YDominantFailSort:
	    ret = FetchYFails(start, max, XArr, YArr);
	    break;
    	default:
	    ret = (NYF < NXF) ? FetchYFails(start, max, XArr, YArr) : FetchXFails(start, max, XArr, YArr);
	    break;
    }
    if (ret > 0) {
    	int dnum = DNum.GetD();
    	int zloc = DNum.GetZ();
	ZArr.PreSize(start + ret);
	int *zdata = ZArr.GetArray();
	DArr.PreSize(start + ret);
	int *ddata = DArr.GetArray();
	for (int ii = 0; ii < ret; ii++) {
	    zdata[start + ii] = zloc;
	    ddata[start + ii] = dnum;
	}
    }
    return ret;
}


int32 ev_MemCacheData::
FetchFails (int32 start, int32 max, VIntArray &RowArr, VIntArray &ColArr, EVM_FailsSortSelection sort) const
{
    int ret = start;
    switch (sort) {
    	case EVM_XDominantFailSort:
	    ret = FetchXFails(start, max, RowArr, ColArr);
	    break;
    	case EVM_YDominantFailSort:
	    ret = FetchYFails(start, max, RowArr, ColArr);
	    break;
    	default:
	    ret = (NYF < NXF) ? FetchYFails(start, max, RowArr, ColArr) : FetchXFails(start, max, RowArr, ColArr);
	    break;
    }
    return ret;
}

int ev_MemCacheData::NextElement = 0;
ev_MemCacheElement *ev_MemCacheData::ElemCache[EV_NUM_CACHES] = { NULL };

ev_MemCacheElement &ev_MemCacheData::
GetNextElement()
{
    int next = NextElement++ & (EV_NUM_CACHES - 1);
    if (ElemCache[next] == NULL)
	ElemCache[next] = new ev_MemCacheElement();
    return *(ElemCache[next]);  
}

int ev_MemCacheData::NextAxis = 0; 
ev_MemCacheAxis *ev_MemCacheData::AxisCache[EV_NUM_CACHES] = { NULL };

ev_MemCacheAxis &ev_MemCacheData::
GetNextAxis()
{
    int next = NextAxis++ & (EV_NUM_CACHES - 1);
    if (AxisCache[next] == NULL)
	AxisCache[next] = new ev_MemCacheAxis();
    return *(AxisCache[next]);  
}

/* ***************************************************************************** */

ev_MemCacheSite::
ev_MemCacheSite () : Data (NULL), Conf (), PhyData (NULL), NumD (0),
			SparseFails (64), RowColFails (32), Work (), NumFails (0),
			TermStatus (EVMD_NoEarlyTermination)
{
}

ev_MemCacheSite::
ev_MemCacheSite (const ev_MemCacheSite &other) : Data (NULL), Conf (other.Conf), NumD (0),
			SparseFails (64), RowColFails (32), Work (), NumFails (0),
			TermStatus (EVMD_NoEarlyTermination)
{
    Config (other.Conf);
}

ev_MemCacheSite::
~ev_MemCacheSite ()
{
    if (Data != NULL) {
    	int numd = (int) NumD;
    	for (int ii = 0; ii < numd; ii++) {
	    if (Data[ii] != NULL) {
		delete Data[ii];
		Data[ii] = NULL;
	    }
	}
	delete[] Data;
  	Data = NULL;
    }
    if (PhyData != NULL) {
	delete PhyData; 
	PhyData = NULL;
    }
}

ev_MemCacheSite &ev_MemCacheSite::
operator = (const ev_MemCacheSite &other)
{
    Config (other.Conf);
    return *this;
}

int ev_MemCacheSite::
AccumulateFails(const ev_MemCacheSite &other)
{
    int num_fails = 0;
    if ((other.NumFails > 0) && (Conf == other.Conf)) {
    	int numd = (int) NumD;
    	for (int ii = 0; ii < numd; ii++)
	    num_fails += Data[ii] -> AccumFails(*other.Data[ii]);
        NumFails = num_fails;
    }
    if ((PhyData != NULL) && (other.PhyData != NULL))
	return PhyData -> AccumulateFails(*other.PhyData);

    return NumFails;
}

int ev_MemCacheSite::
AddFail (int dnum, int Xloc, int Yloc, const EV_MemoryDescriptor *MD)
{
    if ((dnum >= 0) && (dnum < (int) NumD)) {
	if (Data[dnum] -> AddFail (Xloc, Yloc)) {
	    NumFails++;
	    if ((MD != NULL) && (PhyData != NULL)) {
		int rloc=0, cloc=0;
		if (MD -> GetPhysical (Xloc, Yloc, 0, dnum, rloc, cloc))
		    PhyData -> AddFail (0, rloc, cloc);
	    }
	}
    }
    return NumFails;
}

int ev_MemCacheSite::
AddFail (int Dnum, int Xloc, int Yloc, int Zloc, const EV_MemoryDescriptor *MD)
{
    int dnum = NumD.GetBitNum(Dnum, Zloc);
    if ((dnum >= 0) && (dnum < (int) NumD)) {
	if (Data[dnum] -> AddFail (Xloc, Yloc)) {
	    NumFails++;
	    if ((MD != NULL) && (PhyData != NULL)) {
		int rloc=0, cloc=0;
		if (MD -> GetPhysical (Xloc, Yloc, Zloc, Dnum, rloc, cloc))
		    PhyData -> AddFail (0, rloc, cloc);
	    }
	}
    }
    return NumFails;
}

int ev_MemCacheSite::
RemoveFail (int dnum, int Xloc, int Yloc, const EV_MemoryDescriptor *MD)
{
    if ((dnum >= 0) && (dnum < (int) NumD)) {
	if (Data[dnum] -> RemoveFail (Xloc, Yloc)) {
	    NumFails--;
	    if ((MD != NULL) && (PhyData != NULL)) {
		int rloc=0, cloc=0;
		if (MD -> GetPhysical (Xloc, Yloc, 0, dnum, rloc, cloc))
		    PhyData -> RemoveFail (0, rloc, cloc);
	    }
	}
    }
    return NumFails;
}

int ev_MemCacheSite::
NumberFails () const
{
    return NumFails;
}

//------------------------------------------------------------------------------
int EV_VMFlmyInfoArray::NumFails() const
{
   int total = 0;
   for( int ii = NData - 1; ii >= 0; --ii )
      if( Data[ii] != Default )
         total += Data[ii].NumFails();
   return total;
}

//------------------------------------------------------------------------------
int ev_MemCacheSite::NumberFails( EV_BitMapViewType the_view ) const
{
   switch( the_view )
   {
      case EVM_Logical:
         return NumFails;

      case EVM_Physical:
         return ( PhyData ? PhyData->NumberFails() : 0 );

      case EVM_AsDefined:
         return ( PhyData ? PhyData->NumberFails() : NumFails );
   }

   return 0;
}

//------------------------------------------------------------------------------
int ev_MemCacheSite::NumberOfSparseFails() const
{
   return GetSparseFails().NumFails();
}

//------------------------------------------------------------------------------
int ev_MemCacheSite::NumberOfSparseFails( EV_BitMapViewType the_view ) const
{
   switch( the_view )
   {
      case EVM_Logical:
         return NumberOfSparseFails();

      case EVM_Physical:
         return ( PhyData ? PhyData->NumberOfSparseFails() : 0 );

      case EVM_AsDefined:
         return ( PhyData
                  ? PhyData->NumberOfSparseFails()
                  : NumberOfSparseFails() );
   }

   return 0;
}

//------------------------------------------------------------------------------
int ev_MemCacheSite::NumberOfStuckFails() const
{
   return GetRowColFails().NumFails();
}

//------------------------------------------------------------------------------
int ev_MemCacheSite::NumberOfStuckFails( EV_BitMapViewType the_view ) const
{
   switch( the_view )
   {
      case EVM_Logical:
         return NumberOfStuckFails();

      case EVM_Physical:
         return ( PhyData ? PhyData->NumberOfStuckFails() : 0 );

      case EVM_AsDefined:
         return ( PhyData
                  ? PhyData->NumberOfStuckFails()
                  : NumberOfStuckFails() );
   }

   return 0;
}

//------------------------------------------------------------------------------
int ev_VMBitMap::NumberOfFails( EV_BitMapViewType the_view, int the_site ) const
{
   if(( 0 <= the_site ) && ( the_site < NSites ))
      return Data[the_site].NumberFails( the_view );
   return 0;
}

//------------------------------------------------------------------------------
int ev_VMBitMap::NumberOfSparseFails( EV_BitMapViewType the_view, int the_site ) const
{
   if(( 0 <= the_site ) && ( the_site < NSites ))
      return Data[the_site].NumberOfSparseFails( the_view );
   return 0;
}

//------------------------------------------------------------------------------
int ev_VMBitMap::NumberOfStuckFails( EV_BitMapViewType the_view, int the_site ) const
{
   if(( 0 <= the_site ) && ( the_site < NSites ))
      return Data[the_site].NumberOfStuckFails( the_view );
   return 0;
}

//------------------------------------------------------------------------------
ev_MemCacheSite* ev_VMBitMap::GetSiteData( EV_BitMapViewType the_view,
                                           int               the_site ) const
{
   if( !(( 0 <= the_site ) && ( the_site < NSites ))) // not within
      return NULL;

   switch( the_view )
   {
      case EVM_Logical:
         return &Data[the_site];

      case EVM_Physical:
         return Data[the_site].GetPhysicalData();

      case EVM_AsDefined:
         return( ( Data[the_site].GetPhysicalData() )
                 ? Data[the_site].GetPhysicalData()
                 : &Data[the_site] );
   }

   return 0;
}

//==============================================================================
ev_MemCacheSite *ev_MemCacheSite::
GetPhysicalData ()
{
    return PhyData;
}

const ev_MemCacheSite *ev_MemCacheSite::
GetPhysicalData () const
{
    return PhyData;
}


EVMD_EarlyTermination ev_MemCacheSite::
GetTermStatus () const
{
    return TermStatus;
}

void ev_MemCacheSite::
Reset ()
{
    int numd = (int) NumD;
    for (int ii = 0; ii < numd; ii++)
	Data[ii] -> Reset ();
    NumFails = 0;
    SparseFails.Reset ();
    RowColFails.Reset ();
    if (PhyData != NULL)
	PhyData -> Reset ();
    TermStatus = EVMD_NoEarlyTermination;
}

int ev_MemCacheSite::
GetNumData () const
{
    return NumD.GetNumData();
}


void ev_MemCacheSite::
ProcessFails ()
{
		/* Moved to LazyProcessFails */
}

boolean ev_MemCacheSite::
SomeDataDirty() const
{
    int numd = (int) NumD;
    for (int ii = 0; ii < numd; ii++)
	if (Data[ii] -> IsDirty())
	     return TRUE;
    return FALSE;
}

void ev_MemCacheSite::
LazyProcessFails() const
{
    int rcnum = 0;
    int spnum = 0;

    ev_MemCacheSite *Ptr = (ev_MemCacheSite *)this;

    // clear contents of old fails when in accumulate mode.
    Ptr->SparseFails.Zap ();
    Ptr->RowColFails.Zap ();

    int numd = (int) NumD;
    for (int ii = 0; ii < numd; ii++) {
	if (Ptr -> Data[ii] -> NumFails () > 0) {
	    Ptr -> Work.CopyWorkingData(*(Data[ii]));
	    rcnum = Ptr -> Work.ProcessStuckFails (Ptr -> RowColFails, rcnum);
	    spnum = Ptr -> Work.ProcessSparseFails (Ptr -> SparseFails, spnum);
	    if (TR_DEBUG (TR_APG_SELECT, BIT_25, 0)) {
                fprintf (stdout, "DNum %d - NumRowCol = %d, NumSparse = %d\n", ii, rcnum, spnum);
    	    	int zz = 0; 
    	    	for ( zz = 0; zz < rcnum; zz++) {
    		    fprintf (stdout, "    %3d) ", zz);
    		    RowColFails[zz].Print ();
    		    fprintf (stdout, "\n");
    	    	}
    	    	for (zz = 0; zz < spnum; zz++) {
    		    fprintf (stdout, "    %3d) ", zz);
    		    SparseFails[zz].Print ();
    		    fprintf (stdout, "\n");
		}
    	    }
	}
	Ptr -> Data[ii] -> SetClean();
    }
    if (PhyData != NULL)
	if (PhyData -> SomeDataDirty())
	    PhyData -> LazyProcessFails();
}

static EV_BitMapDataConfig ev_CalcDataConfig(int numd, int numx, int numy)
{
    if (numd > 1) {
	if ((numx > 12) || ((numx + numy) > 18)) {
	    if (numx > numy)
		return EVM_YDataBit;
	    return EVM_XDataBit;
	}
	else if (numy > 12)
	    return EVM_XDataBit;
    }
    return EVM_FullDataBit;
}

void ev_MemCacheSite::
GenData(EV_BitMapDataConfig conf, int xb, int yb, int old_nd)
{
    if (Data != NULL) {
	for (int zz = 0; zz < old_nd; zz++)
	    if (Data[zz] != NULL)
		delete Data[zz];
    	delete[] Data;
    	Data = NULL;
    }
    Data = new ev_MemCacheBaseData *[(int) NumD];
    for (int ii = 0; ii < NumD; ii++) {
	switch(conf) {
	    case EVM_FullDataBit:
		Data[ii] = new ev_MemCacheData();
    		Data[ii] -> Config (xb, yb, (int) NumD, NumD.GetDNumber(ii));
		break;
	    case EVM_XDataBit:
		Data[ii] = new ev_MemCacheXData();
    		Data[ii] -> Config (xb, yb, (int) NumD, NumD.GetDNumber(ii));
		break;
	    case EVM_YDataBit:
		Data[ii] = new ev_MemCacheYData();
    		Data[ii] -> Config (xb, yb, (int) NumD, NumD.GetDNumber(ii));
		break;
	    default:
		break;
	}
    }
}

void ev_MemCacheSite::
Config (const evM_AddressPack &conf, int numd)
{
    evM_XYZDPack &Log = Conf.GetXYZD ();
    const evM_XYZDPack &log = conf.GetXYZD ();
    if (Log != log) {
	int nd = (numd > 0) ? numd : (1 << log.GetNumD ());
	EV_BitMapDataConfig DConf = ev_CalcDataConfig(nd, log.GetNumX(), log.GetNumY());
	int old_nd = (int) NumD;
	NumD.Config(nd, log.GetNumZ ());
	GenData(DConf, 1 << log.GetNumX (), 1 << log.GetNumY (), old_nd);
    	Log = log;
	EVM_FlmyInfoConfig lconf, pconf;
	EVM_FlmyInfoConfig lsconf = EV_FlogFailData::CalcConfig (Conf, lconf, pconf);
	SparseFails.Zap ();
	SparseFails.SetDefault (lsconf);
	RowColFails.Zap ();
	RowColFails.SetDefault (lconf);
    }
    evM_RowColPack &Phy = Conf.GetRowCol ();
    const evM_RowColPack &phy = conf.GetRowCol ();
    if (Phy != phy) {
	if (PhyData != NULL) {
	    delete PhyData;
	    PhyData = NULL;
	}
	if (phy.GetNumBits () > 0) {
	    PhyData = new ev_MemCacheSite ();
	    tr_assert (PhyData != NULL);
	    PhyData -> Config (phy);
	}
    }
}

void ev_MemCacheSite::
Config (const evM_RowColPack &phy)
{
    evM_RowColPack &Phy = Conf.GetRowCol ();
    if (Phy != phy) {
	int old_nd = (int)NumD;
	NumD.Config(1, 0);
	int numr = phy.GetNumR ();
	int numc = phy.GetNumC ();
	GenData(EVM_FullDataBit, 1 << numr, 1 << numc, old_nd);
    	Phy = phy;
	EVM_FlmyInfoConfig lconf, pconf;
	(void) EV_FlogFailData::CalcConfig (Conf, lconf, pconf);
	SparseFails.Zap ();
	SparseFails.SetDefault (EVM_PhySparse);
	RowColFails.Zap ();
	RowColFails.SetDefault (pconf);
    }
}
ev_MemCacheData *ev_MemCacheSite::
GetWorkingData (int dnum)
{
    if ((dnum >= 0) && (dnum < (int) NumD)) {
	Work.CopyWorkingData(*(Data[dnum]));
	return &Work;
    }
    return NULL;
}

int ev_MemCacheSite::
NumXWords (int dnum) const
{
    if ((dnum >= 0) && (dnum < (int) NumD))
	return Data[dnum] -> NumXWords ();
    return 0;
}

unsigned32 ev_MemCacheSite::
GetXWord (int dnum, int num) const
{
    if ((dnum >= 0) && (dnum < (int) NumD))
	return Data[dnum] -> GetXWord (num);
    return 0;
}

int ev_MemCacheSite::
NumYWords (int dnum) const
{
    if ((dnum >= 0) && (dnum < (int) NumD))
	return Data[dnum] -> NumYWords ();
    return 0;
}

unsigned32 ev_MemCacheSite::
GetYWord (int dnum, int num) const
{
    if ((dnum >= 0) && (dnum < (int) NumD))
	return Data[dnum] -> GetYWord (num);
    return 0;
}

int ev_MemCacheSite::
MemoryUsed () const
{
    int size = sizeof (*this);
    for (int ii = 0; ii < (int) NumD; ii++)
	size += Data[ii] -> MemoryUsed ();
    if (PhyData != NULL)
	size += PhyData -> MemoryUsed ();
    return size;
}

EV_VMFlmyInfoArray &ev_MemCacheSite::
GetSparseFails () const
{
    if (SomeDataDirty())
	LazyProcessFails();
    return ((ev_MemCacheSite *) this) -> SparseFails;
}

EV_VMFlmyInfoArray &ev_MemCacheSite::
GetRowColFails () const
{
    if (SomeDataDirty())
	LazyProcessFails();
    return ((ev_MemCacheSite *) this) -> RowColFails;
}

int32 ev_MemCacheSite::
FetchFails (int32 max_entries_to_fetch, VIntArray &XArr, VIntArray &YArr, VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection SortSelection) const
{
    //Use MemCacheData to get the fails.
    int numd = (int) NumD;
    int tot_count = 0;
    for (int ii = 0; ii < numd; ii++) {
	if (Data[ii] -> NumFails () > 0) {
	    tot_count += Data[ii] -> FetchFails (tot_count, max_entries_to_fetch, XArr, YArr, ZArr, DArr, SortSelection);
	    if (tot_count >= max_entries_to_fetch) {
		break;	// out of for (int ii = 0; ...) loop
	    }
	}
    } 
    return tot_count;
}

int32 ev_MemCacheSite::
FetchFails (int32 max_entries_to_fetch, VIntArray &RowArr, VIntArray &ColArr, EVM_FailsSortSelection SortSelection) const
{
    //Use MemCacheData to get the fails.
    int numd = (int) NumD;
    int tot_count = 0;
    for (int ii = 0; ii < numd; ii++) {
	if (Data[ii] -> NumFails () > 0) {
	    tot_count += Data[ii] -> FetchFails (tot_count, max_entries_to_fetch, RowArr, ColArr, SortSelection);
	    if (tot_count >= max_entries_to_fetch) {
		break;	// out of for (int ii = 0; ...) loop
	    }
	}
    } 
    return tot_count;
}

/* ***************************************************************************** */

ev_VMBitMap::
ev_VMBitMap () : Data (NULL), NSites (0), Conf (), MD (NULL)
{
}

ev_VMBitMap::
ev_VMBitMap (const ev_VMBitMap &other) : Data (NULL), NSites (0), Conf (), MD (NULL)
{
    *this = other;
}

ev_VMBitMap::
~ev_VMBitMap ()
{
    if (Data != NULL) {
	delete[] Data;
	Data = NULL;
    }
}

ev_VMBitMap &ev_VMBitMap::
operator = (const ev_VMBitMap &other)
{
     MD = other.MD;
     Config (other.NSites, other.Conf);
     return *this;
}

int ev_VMBitMap::
AccumulateFails(int site, const ev_VMBitMap &other)
{
    if ((site >= 0) && (site < NSites) && (site < other.NSites))
	return Data[site].AccumulateFails(other.Data[site]);
    return 0;
}

int ev_VMBitMap::
AddFail (int site, int dnum, int Xloc, int Yloc)
{
    if ((site >= 0) && (site < NSites)) {
	return Data[site].AddFail (dnum, Xloc, Yloc, MD);
    }
    return 0;
}

int ev_VMBitMap::
AddFail (int site, int dnum, int Xloc, int Yloc, int Zloc)
{
    if ((site >= 0) && (site < NSites)) {
	return Data[site].AddFail (dnum, Xloc, Yloc, Zloc, MD);
    }
    return 0;
}

int ev_VMBitMap::
NumberOfFails (int site) const
{
    if ((site >= 0) && (site < NSites))
	return Data[site].NumberFails ();
    return 0;
}

int32 ev_VMBitMap::
FetchFails(int site, int32 max_entries_to_fetch, VIntArray &XArr, VIntArray &YArr, VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection SortSelection) const
{
    double startTime;
    if (TR_DEBUG (TR_APG_SELECT, BIT_28, 0)) {
	startTime = ev_GetTime();
    }
    int32 results = -1;
    if ((site >= 0) && (site < NSites)) {
	XArr.PreSize (max_entries_to_fetch);
	YArr.PreSize (max_entries_to_fetch);
	ZArr.PreSize (max_entries_to_fetch);
	DArr.PreSize (max_entries_to_fetch);
	results = Data[site].FetchFails (max_entries_to_fetch, XArr, YArr, ZArr, DArr, SortSelection);
    }	
    if (TR_DEBUG (TR_APG_SELECT, BIT_28, 0)) {
	double endTime = ev_GetTime ();
	fprintf (stderr, "ev_VMBitMap::FetchFails logical TotalTime=%sS\n", feng (endTime-startTime));
    }
    return results;
}

int32 ev_VMBitMap::
FetchFails(int site, int32 max_entries_to_fetch, VIntArray &RowArr, VIntArray &ColArr, EVM_FailsSortSelection SortSelection) const
{
    double startTime;
    if (TR_DEBUG (TR_APG_SELECT, BIT_28, 0)) {
	startTime = ev_GetTime();
    }
    int32 results = -1;
    if ((site >= 0) && (site < NSites)) {
	ev_MemCacheSite *phy_data = Data[site].GetPhysicalData ();
	if (phy_data != NULL) {
	    RowArr.PreSize (max_entries_to_fetch);
	    ColArr.PreSize (max_entries_to_fetch);
	    results = phy_data -> FetchFails (max_entries_to_fetch, RowArr, ColArr, SortSelection);
	}	
    }
    if (TR_DEBUG (TR_APG_SELECT, BIT_28, 0)) {
	double endTime = ev_GetTime ();
	fprintf (stderr, "ev_VMBitMap::FetchFails physical TotalTime=%sS\n", feng (endTime-startTime));
    }
    return results;
}

void ev_VMBitMap::
Reset ()
{
    for (int ii = 0; ii < NSites; ii++)
	Data[ii].Reset ();
}

void ev_VMBitMap::
ProcessFails ()
{
    for (int ii = 0; ii < NSites; ii++)
	Data[ii].ProcessFails ();
}

int ev_VMBitMap::
GetNumData () const
{
    if ((NSites > 0) && (Data != NULL))
	return Data[0].GetNumData ();
    return (1 << Conf.GetXYZD ().GetNumD ());
}

void ev_VMBitMap::
GetConfig (int &nsites, int &dnum, int &numx, int &numy, int &numz) const
{
    nsites = NSites;
    dnum = GetNumData ();
    numx = Conf.GetXYZD ().GetNumX ();
    numy = Conf.GetXYZD ().GetNumY ();
    numz = Conf.GetXYZD ().GetNumZ ();
}

void ev_VMBitMap::
Config (int nsites, int numx, int numy, int numd, int numz)
{
    evM_AddressPack temp = Conf;
    temp.GetXYZD ().Config (evM_GetEncodedValue (numx), evM_GetEncodedValue (numy), evM_GetEncodedValue (numz), numd);
    Config (nsites, temp);
}

void ev_VMBitMap::
Config (int nsites, const evM_AddressPack &conf, int numd)
{
    if ((nsites > 0) && (nsites != NSites)) {
	if (Data != NULL) {
	    delete[] Data;
	    Data = NULL;
	}
	NSites = nsites;
	Data = new ev_MemCacheSite[NSites];
	Conf = conf;
	for (int site = 0; site < NSites; site++)
	   Data[site].Config (Conf, numd);
    }
    else if (Conf != conf) {
	Conf = conf;
	for (int site = 0; site < NSites; site++)
	   Data[site].Config (Conf, numd);
    }
}

void ev_VMBitMap::
Config (int nsites, const evM_RowColPack &pack)
{
    if ((nsites > 0) && (nsites != NSites)) {
	if (Data != NULL) {
	    delete[] Data;
	    Data = NULL;
	}
	NSites = nsites;
	Data = new ev_MemCacheSite[NSites];
	Conf.GetRowCol () = pack;
	Conf.GetXYZD ().Reset ();
	for (int site = 0; site < NSites; site++)
	   Data[site].Config (pack);
    }
    else if (Conf.GetRowCol () != pack) {
	Conf.GetRowCol () = pack;
	Conf.GetXYZD ().Reset ();
	for (int site = 0; site < NSites; site++)
	   Data[site].Config (pack);
    }
}

void ev_VMBitMap::
Config (int nsites, const EV_BitMapContainer &BM, int numd)
{
    MD = BM.GetDescriptor ();
    if (MD != NULL)
    	Config (nsites, MD -> GetPackedAddrs (), numd);
}

const EV_MemoryDescriptor *ev_VMBitMap::
GetDescriptor () const
{
    return MD;
}

void ev_VMBitMap::
SetDescriptor (const EV_MemoryDescriptor *md)
{
    MD = md;
}

ev_MemCacheSite *ev_VMBitMap::
GetSiteData (int site) const
{
    if ((site >= 0) && (site < NSites))
	return &Data[site];
    return NULL;
}


/* ***************************************************************************** */

ev_VMBitMapArray::
ev_VMBitMapArray () : Arr (BASE_SHMINFO,0, 8)
{
}

ev_VMBitMapArray::
ev_VMBitMapArray (const ev_VMBitMapArray &other) : Arr (BASE_SHMINFO,0, 8)
{
    int num = other.Arr.LargestDefined () + 1;
    Arr.PreSize (num);
    ev_VMBitMap **ovmb = (ev_VMBitMap **) other.Arr.GetArray ();
    ev_VMBitMap **vmb = (ev_VMBitMap **) Arr.GetArray ();
    for (int ii = 0; ii < num; ii++) {
	if (ovmb[ii] != NULL)
	    vmb[ii] = new ev_VMBitMap (*(ovmb[ii]));
    }
}

ev_VMBitMapArray::
~ev_VMBitMapArray ()
{
    int num = Arr.LargestDefined () + 1;
    ev_VMBitMap **vmb = (ev_VMBitMap **) Arr.GetArray ();
    for (int ii = 0; ii < num; ii++) {
	if (vmb[ii] != NULL) {
	    delete (vmb[ii]);
	    vmb[ii] = NULL;
	}
    }

}

ev_VMBitMapArray &ev_VMBitMapArray::
operator = (const ev_VMBitMapArray &other)
{
    int self_num = Arr.LargestDefined () + 1;
    ev_VMBitMap **vmb = (ev_VMBitMap **) Arr.GetArray ();
    for (int jj = 0; jj < self_num; jj++) {
	if (vmb[jj] != NULL) {
	    delete (vmb[jj]);
	    vmb[jj] = NULL;
	}
    }
    Arr.Zap ();
    int num = other.Arr.LargestDefined () + 1;
    Arr.PreSize (num);
    ev_VMBitMap **ovmb = (ev_VMBitMap **) other.Arr.GetArray ();
    vmb = (ev_VMBitMap **) Arr.GetArray ();
    for (int ii = 0; ii < num; ii++) {
	if (ovmb[ii] != NULL)
	    vmb[ii] = new ev_VMBitMap (*(ovmb[ii]));
    }
    
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    for (int counter = Arr.LargestDefined (); counter > num; counter --)  {
    	vmb[counter] = NULL;
    }
    return *this;
}

ev_VMBitMap &ev_VMBitMapArray::
operator [] (int index)
{
    Arr.PreSize (index);
    ev_VMBitMap **vmb = (ev_VMBitMap **) Arr.GetArray ();
    if (vmb[index] == NULL)
	vmb[index] = new ev_VMBitMap ();
    return *(vmb[index]);
}

#endif		/* #if !defined(TPA) */

#if defined(PHASE_EXEC_LIB)
ev_VMBitMapArray ev_MemDescBitMaps;
#endif

/* ***************************************************************************** */
/* EV_FlogFailData */

/* For the EVM_Log16_10_10 and EVM_Log10_16_16 we have to swap the perspective
based on the X or Y base. If the data comes in with the EV_XAddress perspective,
the perspective is as defined (16 ref X, 10 from Y, 10 to Y assuming EVM_Log16_10_10).
But if the data comes in with the EV_YAddress perspective, the ref is Y so the
EVM_Log10_16_16 view (p3) is used to program it so it gets 10 ref Y, 16 from X, and
16 to X. This is confusing, but it's the only way that this data structure doesn't
grow. */

/* DAddr field */
static void SetData0 (EV_FlogFailData &Flog, unsigned32 data) { Flog.p0.DAddr = data; }
static void SetData1 (EV_FlogFailData &Flog, unsigned32 data) { Flog.p1.DAddr = data; }
static void SetData2 (EV_FlogFailData &Flog, unsigned32 data) { Flog.p2.DAddr = data; }
static void SetData3 (EV_FlogFailData &Flog, unsigned32 data) { Flog.p3.DAddr = data; }
static void SetDataD (EV_FlogFailData &, unsigned32) { }

static void (*DataSet []) (EV_FlogFailData &, unsigned32) = {
    SetData0,		/* EVM_LogSparse */
    SetData0,		/* EVM_LogSparseZ */
    SetData1,		/* EVM_Log16_16_16 */
    SetData2,		/* EVM_Log16_10_10 */
    SetData3,		/* EVM_Log10_16_16 */
    SetDataD,		/* EVM_PhySparse */
    SetDataD,		/* EVM_Phy26_6_6 */
    SetDataD,		/* EVM_Phy24_8_8 */
    SetDataD,		/* EVM_Phy20_12_12 */
    SetDataD,		/* EVM_Phy16_16_16 */
    SetDataD,		/* EVM_Phy12_20_20 */
    SetDataD,		/* EVM_Phy8_24_24 */
    SetDataD,		/* EVM_Phy6_26_26 */
    SetDataD,		/* */
    SetDataD,		/* */
    SetDataD		/* */
};

/* X field */
static void SetXAddr0 (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.p0.XAddr = addr; }
static void SetXAddrP (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.t0.XAddr = addr; }
static void SetXAddrD (EV_FlogFailData &, unsigned32) 		{ }

static void (*XAddrSet []) (EV_FlogFailData &, unsigned32) = {
    SetXAddr0,		/* EVM_LogSparse */
    SetXAddr0,		/* EVM_LogSparseZ */
    SetXAddrD,		/* EVM_Log16_16_16 */
    SetXAddrD,		/* EVM_Log16_16_16 */
    SetXAddrD,		/* EVM_Log16_16_16 */
    SetXAddrP,		/* EVM_PhySparse */
    SetXAddrD,		/* EVM_Phy26_6_6 */
    SetXAddrD,		/* EVM_Phy24_8_8 */
    SetXAddrD,		/* EVM_Phy20_12_12 */
    SetXAddrD,		/* EVM_Phy16_16_16 */
    SetXAddrD,		/* EVM_Phy12_20_20 */
    SetXAddrD,		/* EVM_Phy8_24_24 */
    SetXAddrD,		/* EVM_Phy6_26_26 */
    SetXAddrD,		/* */
    SetXAddrD,		/* */
    SetXAddrD		/* */
};

/* Y field */
static void SetYAddr0 (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.p0.YAddr = addr; }
static void SetYAddrP (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.t0.YAddr = addr; }
static void SetYAddrD (EV_FlogFailData &, unsigned32) 		{ }

static void (*YAddrSet []) (EV_FlogFailData &, unsigned32) = {
    SetYAddr0,		/* EVM_LogSparse */
    SetYAddr0,		/* EVM_LogSparseZ */
    SetYAddrD,		/* EVM_Log16_16_16 */
    SetYAddrD,		/* EVM_Log16_16_16 */
    SetYAddrD,		/* EVM_Log16_16_16 */
    SetYAddrP,		/* EVM_PhySparse */
    SetYAddrD,		/* EVM_Phy26_6_6 */
    SetYAddrD,		/* EVM_Phy24_8_8 */
    SetYAddrD,		/* EVM_Phy20_12_12 */
    SetYAddrD,		/* EVM_Phy16_16_16 */
    SetYAddrD,		/* EVM_Phy12_20_20 */
    SetYAddrD,		/* EVM_Phy8_24_24 */
    SetYAddrD,		/* EVM_Phy6_26_26 */
    SetYAddrD,		/* */
    SetYAddrD,		/* */
    SetYAddrD		/* */
};

/* Z field */
static void SetZAddr0z (EV_FlogFailData &Flog, unsigned32 addr) { Flog.p0z.ZAddr = addr; }
static void SetZAddr2 (EV_FlogFailData &Flog, unsigned32 addr) 	
{ 
    if (Flog.p2.St == EV_XAddress) 
  	Flog.p2.ZAddr = addr; 
    else
  	Flog.p3.ZAddr = addr; 
}
static void SetZAddr3 (EV_FlogFailData &Flog, unsigned32 addr) 	
{ 
    if (Flog.p3.St == EV_XAddress) 
	Flog.p3.ZAddr = addr; 
    else
	Flog.p2.ZAddr = addr; 
}
static void SetZAddrD (EV_FlogFailData &, unsigned32) 		{ }

static void (*ZAddrSet []) (EV_FlogFailData &, unsigned32) = {
    SetZAddrD,		/* EVM_LogSparse */
    SetZAddr0z,		/* EVM_LogSparseZ */
    SetZAddrD,		/* EVM_Log16_16_16 */
    SetZAddr2,		/* EVM_Log16_16_16 */
    SetZAddr3,		/* EVM_Log16_16_16 */
    SetZAddrD,		/* EVM_PhySparse */
    SetZAddrD,		/* EVM_Phy26_6_6 */
    SetZAddrD,		/* EVM_Phy24_8_8 */
    SetZAddrD,		/* EVM_Phy20_12_12 */
    SetZAddrD,		/* EVM_Phy16_16_16 */
    SetZAddrD,		/* EVM_Phy12_20_20 */
    SetZAddrD,		/* EVM_Phy8_24_24 */
    SetZAddrD,		/* EVM_Phy6_26_26 */
    SetZAddrD,		/* */
    SetZAddrD,		/* */
    SetZAddrD		/* */
};

/* Ref field */
static void SetRefD (EV_FlogFailData &, unsigned32) 		{ }
static void SetRef1 (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.p1.Ref = addr; }
static void SetRef2 (EV_FlogFailData &Flog, unsigned32 addr) 	
{
    if (Flog.p2.St == EV_XAddress) 
	Flog.p2.Ref = addr; 
    else
	Flog.p3.Ref = addr; 
}
static void SetRef3 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.p3.St == EV_XAddress) 
	Flog.p3.Ref = addr; 
    else
	Flog.p2.Ref = addr; 
}
static void SetReft1 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t1.St == EV_XAddress) 
	Flog.t1.Ref = addr; 
    else
	Flog.t7.Ref = addr; 
}
static void SetReft2 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t2.St == EV_XAddress) 
	Flog.t2.Ref = addr; 
    else
	Flog.t6.Ref = addr; 
}
static void SetReft3 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t3.St == EV_XAddress) 
	Flog.t3.Ref = addr; 
    else
	Flog.t5.Ref = addr; 
}
static void SetReft4 (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.t4.Ref = addr; }
static void SetReft5 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t5.St == EV_XAddress) 
	Flog.t5.Ref = addr; 
    else
	Flog.t3.Ref = addr; 
}
static void SetReft6 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t6.St == EV_XAddress) 
	Flog.t6.Ref = addr; 
    else
	Flog.t2.Ref = addr; 
}
static void SetReft7 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t7.St == EV_XAddress) 
	Flog.t7.Ref = addr; 
    else
	Flog.t1.Ref = addr; 
}

static void (*RefSet []) (EV_FlogFailData &, unsigned32) = {
    SetRefD,		/* EVM_LogSparse */
    SetRefD,		/* EVM_LogSparseZ */
    SetRef1,		/* EVM_Log16_16_16 */
    SetRef2,		/* EVM_Log16_10_10 */
    SetRef3,		/* EVM_Log10_16_16 */
    SetRefD,		/* EVM_PhySparse */
    SetReft1,		/* EVM_Phy26_6_6 */
    SetReft2,		/* EVM_Phy24_8_8 */
    SetReft3,		/* EVM_Phy20_12_12 */
    SetReft4,		/* EVM_Phy16_16_16 */
    SetReft5,		/* EVM_Phy12_20_20 */
    SetReft6,		/* EVM_Phy8_24_24 */
    SetReft7,		/* EVM_Phy6_26_26 */
    SetRefD,		/* */
    SetRefD,		/* */
    SetRefD		/* */
};

/* From field */
static void SetFromD (EV_FlogFailData &, unsigned32) 		{ }
static void SetFrom1 (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.p1.From = addr; }
static void SetFrom2 (EV_FlogFailData &Flog, unsigned32 addr) 	
{
    if (Flog.p2.St == EV_XAddress) 
	Flog.p2.From = addr; 
    else
	Flog.p3.From = addr; 
}
static void SetFrom3 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.p3.St == EV_XAddress) 
	Flog.p3.From = addr; 
    else
	Flog.p2.From = addr; 
}
static void SetFromt1 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t1.St == EV_XAddress) 
	Flog.t1.From = addr; 
    else
	Flog.t7.From = addr; 
}
static void SetFromt2 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t2.St == EV_XAddress) 
	Flog.t2.From = addr; 
    else
	Flog.t6.From = addr; 
}
static void SetFromt3 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t3.St == EV_XAddress) 
	Flog.t3.From = addr; 
    else
	Flog.t5.From = addr; 
}
static void SetFromt4 (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.t4.From = addr; }
static void SetFromt5 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t5.St == EV_XAddress) 
	Flog.t5.From = addr; 
    else
	Flog.t3.From = addr; 
}
static void SetFromt6 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t6.St == EV_XAddress) 
	Flog.t6.From = addr; 
    else
	Flog.t2.From = addr; 
}
static void SetFromt7 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t7.St == EV_XAddress) 
	Flog.t7.From = addr; 
    else
	Flog.t1.From = addr; 
}

static void (*FromSet []) (EV_FlogFailData &, unsigned32) = {
    SetFromD,		/* EVM_LogSparse */
    SetFromD,		/* EVM_LogSparseZ */
    SetFrom1,		/* EVM_Log16_16_16 */
    SetFrom2,		/* EVM_Log16_10_10 */
    SetFrom3,		/* EVM_Log10_16_16 */
    SetFromD,		/* EVM_PhySparse */
    SetFromt1,		/* EVM_Phy26_6_6 */
    SetFromt2,		/* EVM_Phy24_8_8 */
    SetFromt3,		/* EVM_Phy20_12_12 */
    SetFromt4,		/* EVM_Phy16_16_16 */
    SetFromt5,		/* EVM_Phy12_20_20 */
    SetFromt6,		/* EVM_Phy8_24_24 */
    SetFromt7,		/* EVM_Phy6_26_26 */
    SetFromD,		/* */
    SetFromD,		/* */
    SetFromD		/* */
};

/* To field */
static void SetToD (EV_FlogFailData &, unsigned32) 		{ }
static void SetTo1 (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.p1.To = addr; }
static void SetTo2 (EV_FlogFailData &Flog, unsigned32 addr) 	
{
    if (Flog.p2.St == EV_XAddress) 
	Flog.p2.To = addr; 
    else
	Flog.p3.To = addr; 
}
static void SetTo3 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.p3.St == EV_XAddress) 
	Flog.p3.To = addr; 
    else
	Flog.p2.To = addr; 
}
static void SetTot1 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t1.St == EV_XAddress) 
	Flog.t1.To = addr; 
    else
	Flog.t7.To = addr; 
}
static void SetTot2 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t2.St == EV_XAddress) 
	Flog.t2.To = addr; 
    else
	Flog.t6.To = addr; 
}
static void SetTot3 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t3.St == EV_XAddress) 
	Flog.t3.To = addr; 
    else
	Flog.t5.To = addr; 
}
static void SetTot4 (EV_FlogFailData &Flog, unsigned32 addr) 	{ Flog.t4.To = addr; }
static void SetTot5 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t5.St == EV_XAddress) 
	Flog.t5.To = addr; 
    else
	Flog.t3.To = addr; 
}
static void SetTot6 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t6.St == EV_XAddress) 
	Flog.t6.To = addr; 
    else
	Flog.t2.To = addr; 
}
static void SetTot7 (EV_FlogFailData &Flog, unsigned32 addr)
{
    if (Flog.t7.St == EV_XAddress) 
	Flog.t7.To = addr; 
    else
	Flog.t1.To = addr; 
}

static void (*ToSet []) (EV_FlogFailData &, unsigned32) = {
    SetToD,		/* EVM_LogSparse */
    SetToD,		/* EVM_LogSparse2 */
    SetTo1,		/* EVM_Log16_16_16 */
    SetTo2,		/* EVM_Log16_10_10 */
    SetTo3,		/* EVM_Log10_16_16 */
    SetToD,		/* EVM_PhySparse */
    SetTot1,		/* EVM_Phy26_6_6 */
    SetTot2,		/* EVM_Phy24_8_8 */
    SetTot3,		/* EVM_Phy20_12_12 */
    SetTot4,		/* EVM_Phy16_16_16 */
    SetTot5,		/* EVM_Phy12_20_20 */
    SetTot6,		/* EVM_Phy8_24_24 */
    SetTot7,		/* EVM_Phy6_26_26 */
    SetToD,		/* */
    SetToD,		/* */
    SetToD		/* */
};

/* ***************************************************************************** */

static unsigned32 GetData0 (const EV_FlogFailData &Flog) { return Flog.p0.DAddr; }
static unsigned32 GetData1 (const EV_FlogFailData &Flog) { return Flog.p1.DAddr; }
static unsigned32 GetData2 (const EV_FlogFailData &Flog) { return Flog.p2.DAddr; }
static unsigned32 GetData3 (const EV_FlogFailData &Flog) { return Flog.p3.DAddr; }
static unsigned32 GetDataD (const EV_FlogFailData &) { return 0; }

static unsigned32 (*DataGet []) (const EV_FlogFailData &) = {
    GetData0,		/* EVM_LogSparse */
    GetData0,		/* EVM_LogSparseZ */
    GetData1,		/* EVM_Log16_16_16 */
    GetData2,		/* EVM_Log16_10_10 */
    GetData3,		/* EVM_Log10_16_16 */
    GetDataD,		/* EVM_PhySparse */
    GetDataD,		/* EVM_Phy26_6_6 */
    GetDataD,		/* EVM_Phy24_8_8 */
    GetDataD,		/* EVM_Phy20_12_12 */
    GetDataD,		/* EVM_Phy16_16_16 */
    GetDataD,		/* EVM_Phy12_20_20 */
    GetDataD,		/* EVM_Phy8_24_24 */
    GetDataD,		/* EVM_Phy6_26_26 */
    GetDataD,		/* */
    GetDataD,		/* */
    GetDataD		/* */
};

static unsigned32 GetXAddr0 (const EV_FlogFailData &Flog) { return Flog.p0.XAddr; }
static unsigned32 GetXAddrP (const EV_FlogFailData &Flog) { return Flog.t0.XAddr; }
static unsigned32 GetXAddrD (const EV_FlogFailData &) { return 0; }

static unsigned32 (*XAddrGet []) (const EV_FlogFailData &) = {
    GetXAddr0,		/* EVM_LogSparse */
    GetXAddr0,		/* EVM_LogSparseZ */
    GetXAddrD,		/* EVM_Log16_16_16 */
    GetXAddrD,		/* EVM_Log16_10_10 */
    GetXAddrD,		/* EVM_Log10_16_16 */
    GetXAddrP,		/* EVM_PhySparse */
    GetXAddrD,		/* EVM_Phy26_6_6 */
    GetXAddrD,		/* EVM_Phy24_8_8 */
    GetXAddrD,		/* EVM_Phy20_12_12 */
    GetXAddrD,		/* EVM_Phy16_16_16 */
    GetXAddrD,		/* EVM_Phy12_20_20 */
    GetXAddrD,		/* EVM_Phy8_24_24 */
    GetXAddrD,		/* EVM_Phy6_26_26 */
    GetXAddrD,		/* */
    GetXAddrD,		/* */
    GetXAddrD		/* */
};

static unsigned32 GetYAddr0 (const EV_FlogFailData &Flog) { return Flog.p0.YAddr; }
static unsigned32 GetYAddrP (const EV_FlogFailData &Flog) { return Flog.t0.YAddr; }
static unsigned32 GetYAddrD (const EV_FlogFailData &) { return 0; }

static unsigned32 (*YAddrGet []) (const EV_FlogFailData &) = {
    GetYAddr0,		/* EVM_LogSparse */
    GetYAddr0,		/* EVM_LogSparseZ */
    GetYAddrD,		/* EVM_Log16_16_16 */
    GetYAddrD,		/* EVM_Log16_10_10 */
    GetYAddrD,		/* EVM_Log10_16_16 */
    GetYAddrP,		/* EVM_PhySparse */
    GetYAddrD,		/* EVM_Phy26_6_6 */
    GetYAddrD,		/* EVM_Phy24_8_8 */
    GetYAddrD,		/* EVM_Phy20_12_12 */
    GetYAddrD,		/* EVM_Phy16_16_16 */
    GetYAddrD,		/* EVM_Phy12_20_20 */
    GetYAddrD,		/* EVM_Phy8_24_24 */
    GetYAddrD,		/* EVM_Phy6_26_26 */
    GetYAddrD,		/* */
    GetYAddrD,		/* */
    GetYAddrD		/* */
};

static unsigned32 GetZAddr0z (const EV_FlogFailData &Flog) { return Flog.p0z.ZAddr; }
static unsigned32 GetZAddr2 (const EV_FlogFailData &Flog) 
{ 
    if (Flog.p2.St == EV_XAddress) 
	return Flog.p2.ZAddr; 
    else
	return Flog.p3.ZAddr; 
}
static unsigned32 GetZAddr3 (const EV_FlogFailData &Flog) 
{ 
    if (Flog.p3.St == EV_XAddress) 
	return Flog.p3.ZAddr; 
    else
	return Flog.p2.ZAddr; 
}
static unsigned32 GetZAddrD (const EV_FlogFailData &) { return 0; }

static unsigned32 (*ZAddrGet []) (const EV_FlogFailData &) = {
    GetZAddrD,		/* EVM_LogSparse */
    GetZAddr0z,		/* EVM_LogSparseZ */
    GetZAddrD,		/* EVM_Log16_16_16 */
    GetZAddr2,		/* EVM_Log16_10_10 */
    GetZAddr3,		/* EVM_Log10_16_16 */
    GetZAddrD,		/* EVM_PhySparse */
    GetZAddrD,		/* EVM_Phy26_6_6 */
    GetZAddrD,		/* EVM_Phy24_8_8 */
    GetZAddrD,		/* EVM_Phy20_12_12 */
    GetZAddrD,		/* EVM_Phy16_16_16 */
    GetZAddrD,		/* EVM_Phy12_20_20 */
    GetZAddrD,		/* EVM_Phy8_24_24 */
    GetZAddrD,		/* EVM_Phy6_26_26 */
    GetZAddrD,		/* */
    GetZAddrD,		/* */
    GetZAddrD		/* */
};

/* Ref field */
static unsigned32 GetRefD (const EV_FlogFailData &) 		{ return 0; }
static unsigned32 GetRef1 (const EV_FlogFailData &Flog) 	{ return Flog.p1.Ref ; }
static unsigned32 GetRef2 (const EV_FlogFailData &Flog) 	
{ 
    if (Flog.p2.St == EV_XAddress) 
	return Flog.p2.Ref; 
    else
	return Flog.p3.Ref; 
}
static unsigned32 GetRef3 (const EV_FlogFailData &Flog) 	
{ 
    if (Flog.p3.St == EV_XAddress) 
	return Flog.p3.Ref; 
    else
	return Flog.p2.Ref; 
}
static unsigned32 GetReft1 (const EV_FlogFailData &Flog) 	{ return Flog.t1.Ref ; }
static unsigned32 GetReft2 (const EV_FlogFailData &Flog) 	{ return Flog.t2.Ref ; }
static unsigned32 GetReft3 (const EV_FlogFailData &Flog) 	{ return Flog.t3.Ref ; }
static unsigned32 GetReft4 (const EV_FlogFailData &Flog) 	{ return Flog.t4.Ref ; }
static unsigned32 GetReft5 (const EV_FlogFailData &Flog) 	{ return Flog.t5.Ref ; }
static unsigned32 GetReft6 (const EV_FlogFailData &Flog) 	{ return Flog.t6.Ref ; }
static unsigned32 GetReft7 (const EV_FlogFailData &Flog) 	{ return Flog.t7.Ref ; }

static unsigned32 (*RefGet []) (const EV_FlogFailData &) = {
    GetRefD,		/* EVM_LogSparse */
    GetRefD,		/* EVM_LogSparseZ */
    GetRef1,		/* EVM_Log16_16_16 */
    GetRef2,		/* EVM_Log16_10_10 */
    GetRef3,		/* EVM_Log10_16_16 */
    GetRefD,		/* EVM_PhySparse */
    GetReft1,		/* EVM_Phy26_6_6 */
    GetReft2,		/* EVM_Phy24_8_8 */
    GetReft3,		/* EVM_Phy20_12_12 */
    GetReft4,		/* EVM_Phy16_16_16 */
    GetReft5,		/* EVM_Phy12_20_20 */
    GetReft6,		/* EVM_Phy8_24_24 */
    GetReft7,		/* EVM_Phy6_26_26 */
    GetRefD,		/* */
    GetRefD,		/* */
    GetRefD		/* */
};

/* From field */
static unsigned32 GetFromD (const EV_FlogFailData &) 		{ return 0; }
static unsigned32 GetFrom1 (const EV_FlogFailData &Flog) 	{ return Flog.p1.From ; }
static unsigned32 GetFrom2 (const EV_FlogFailData &Flog) 	
{ 
    if (Flog.p2.St == EV_XAddress) 
	return Flog.p2.From; 
    else
	return Flog.p3.From; 
}
static unsigned32 GetFrom3 (const EV_FlogFailData &Flog) 	
{ 
    if (Flog.p3.St == EV_XAddress) 
	return Flog.p3.From; 
    else
	return Flog.p2.From; 
}
static unsigned32 GetFromt1 (const EV_FlogFailData &Flog) 	{ return Flog.t1.From ; }
static unsigned32 GetFromt2 (const EV_FlogFailData &Flog) 	{ return Flog.t2.From ; }
static unsigned32 GetFromt3 (const EV_FlogFailData &Flog) 	{ return Flog.t3.From ; }
static unsigned32 GetFromt4 (const EV_FlogFailData &Flog) 	{ return Flog.t4.From ; }
static unsigned32 GetFromt5 (const EV_FlogFailData &Flog) 	{ return Flog.t5.From ; }
static unsigned32 GetFromt6 (const EV_FlogFailData &Flog) 	{ return Flog.t6.From ; }
static unsigned32 GetFromt7 (const EV_FlogFailData &Flog) 	{ return Flog.t7.From ; }

static unsigned32 (*FromGet []) (const EV_FlogFailData &) = {
    GetFromD,		/* EVM_LogSparse */
    GetFromD,		/* EVM_LogSparseZ */
    GetFrom1,		/* EVM_Log16_16_16 */
    GetFrom2,		/* EVM_Log16_10_10 */
    GetFrom3,		/* EVM_Log10_16_16 */
    GetFromD,		/* EVM_PhySparse */
    GetFromt1,		/* EVM_Phy26_6_6 */
    GetFromt2,		/* EVM_Phy24_8_8 */
    GetFromt3,		/* EVM_Phy20_12_12 */
    GetFromt4,		/* EVM_Phy16_16_16 */
    GetFromt5,		/* EVM_Phy12_20_20 */
    GetFromt6,		/* EVM_Phy8_24_24 */
    GetFromt7,		/* EVM_Phy6_26_26 */
    GetFromD,		/* */
    GetFromD,		/* */
    GetFromD		/* */
};

/* To field */
static unsigned32 GetToD (const EV_FlogFailData &) 		{ return 0; }
static unsigned32 GetTo1 (const EV_FlogFailData &Flog) 	{ return Flog.p1.To ; }
static unsigned32 GetTo2 (const EV_FlogFailData &Flog) 	
{ 
    if (Flog.p2.St == EV_XAddress) 
	return Flog.p2.To; 
    else
	return Flog.p3.To; 
}
static unsigned32 GetTo3 (const EV_FlogFailData &Flog) 	
{ 
    if (Flog.p3.St == EV_XAddress) 
	return Flog.p3.To; 
    else
	return Flog.p2.To; 
}
static unsigned32 GetTot1 (const EV_FlogFailData &Flog) 	{ return Flog.t1.To ; }
static unsigned32 GetTot2 (const EV_FlogFailData &Flog) 	{ return Flog.t2.To ; }
static unsigned32 GetTot3 (const EV_FlogFailData &Flog) 	{ return Flog.t3.To ; }
static unsigned32 GetTot4 (const EV_FlogFailData &Flog) 	{ return Flog.t4.To ; }
static unsigned32 GetTot5 (const EV_FlogFailData &Flog) 	{ return Flog.t5.To ; }
static unsigned32 GetTot6 (const EV_FlogFailData &Flog) 	{ return Flog.t6.To ; }
static unsigned32 GetTot7 (const EV_FlogFailData &Flog) 	{ return Flog.t7.To ; }

static unsigned32 (*ToGet []) (const EV_FlogFailData &) = {
    GetToD,		/* EVM_LogSparse */
    GetToD,		/* EVM_LogSparseZ */
    GetTo1,		/* EVM_Log16_16_16 */
    GetTo2,		/* EVM_Log16_10_10 */
    GetTo3,		/* EVM_Log10_16_16 */
    GetToD,		/* EVM_PhySparse */
    GetTot1,		/* EVM_Phy26_6_6 */
    GetTot2,		/* EVM_Phy24_8_8 */
    GetTot3,		/* EVM_Phy20_12_12 */
    GetTot4,		/* EVM_Phy16_16_16 */
    GetTot5,		/* EVM_Phy12_20_20 */
    GetTot6,		/* EVM_Phy8_24_24 */
    GetTot7,		/* EVM_Phy6_26_26 */
    GetToD,		/* */
    GetToD,		/* */
    GetToD		/* */
};

static struct {
    int NumX;
    int NumY;
    int NumZ;
    EVM_FlmyInfoConfig Conf;
} evLogConf[] = {
    {	16,	16,	0, 	EVM_Log16_16_16 },
    {	16,	10,	8, 	EVM_Log16_10_10 },
    {	10,	16,	6, 	EVM_Log10_16_16 }
};

static struct {
    int NumR;
    int NumC;
    EVM_FlmyInfoConfig Conf;
} evPhyConf[] = {
    {	16,	16,	EVM_Phy16_16_16 },
    {	20,	12,	EVM_Phy20_12_12 },
    {	12,	20,	EVM_Phy12_20_20 },
    {	24,	8,	EVM_Phy24_8_8 },
    {	8,	24,	EVM_Phy8_24_24 },
    {	26,	6,	EVM_Phy26_6_6 },
    {	6,	26,	EVM_Phy6_26_26 }
};

#if !defined(TPA)

boolean EV_FlogFailData::
ZValid () const
{
    switch (p0.Conf) {
	case EVM_LogSparseZ:
	case EVM_Log16_10_10:
	case EVM_Log10_16_16:
	    return TRUE;
	default:
	    break;
    }
    return FALSE;
}

EV_FailHeader EV_FlogFailData::
GetHeader () const
{
    switch (p0.Conf) {
	case EVM_LogSparse:
	case EVM_LogSparseZ:
	case EVM_PhySparse:
	    return EV_Sparse;
	default:
	    break;
    }
    return EV_RowCol; 
}

EVM_FlmyInfoConfig EV_FlogFailData::
CalcLogConfig (int , int )
{
    return EVM_Log16_16_16;
}

EVM_FlmyInfoConfig EV_FlogFailData::
CalcLogConfig (int xsize, int ysize, int zsize)
{
    for (int ii = 1; ii < EV_DIM (evLogConf); ii++) {	/* find best Z fit first, zsize could be zero from Set method */
	if ((xsize <= evLogConf[ii].NumX) && (ysize <= evLogConf[ii].NumY) && (zsize <= evLogConf[ii].NumZ))
		return evLogConf[ii].Conf;
    }
    return evLogConf[0].Conf;
}

EVM_FlmyInfoConfig EV_FlogFailData::
CalcPhyConfig (int rsize, int csize)
{
    for (int ii = 0; ii < EV_DIM (evPhyConf); ii++) {
	if ((rsize <= evPhyConf[ii].NumR) && (csize <= evPhyConf[ii].NumC))
		return evPhyConf[ii].Conf;
    }
    return evPhyConf[0].Conf;
}

EVM_FlmyInfoConfig EV_FlogFailData::
CalcConfig (const evM_AddressPack &pack, EVM_FlmyInfoConfig &lconf, EVM_FlmyInfoConfig &pconf)
{
    int numx=0, numy=0, numz = 0;
    pack.GetXYZD ().GetConfig (numx, numy, numz);
    lconf = evLogConf[0].Conf;
    int ii = 0; 
    for ( ii = 0; ii < EV_DIM (evLogConf); ii++) {
	if ((numx <= evLogConf[ii].NumX) &&
	    (numy <= evLogConf[ii].NumY) &&
	    (numz <= evLogConf[ii].NumZ)) {
		lconf = evLogConf[ii].Conf;
		break;
	}
    }
    int numr = 0, numc = 0;
    pack.GetRowCol ().GetConfig (numr, numc);
    pconf = evPhyConf[0].Conf;
    for (ii = 0; ii < EV_DIM (evPhyConf); ii++) {
	if ((numr <= evPhyConf[ii].NumR) &&
	    (numc <= evPhyConf[ii].NumC)) {
		pconf = evPhyConf[ii].Conf;
		break;
	}
    }
    return (numz > 0) ? EVM_LogSparseZ : EVM_LogSparse;
}


#endif

/* ***************************************************************************** */
/* EV_RowColFail */

void EV_RowColFail::
SetConfig (EVM_FlmyInfoConfig conf)
{
    Data.SetConfig (conf);
}

unsigned32 EV_RowColFail::
GetData () const
{
    return DataGet[Data.p0.Conf] (Data);
}

EV_FailRecordStatus EV_RowColFail::
GetStatusA () const
{
    return Data.GetStatus ();
}

unsigned32 EV_RowColFail::
GetAAddr () const
{
    return RefGet[Data.p0.Conf] (Data);
}

unsigned32 EV_RowColFail::
GetBAddrFrom () const
{
    return FromGet[Data.p0.Conf] (Data);
}

unsigned32 EV_RowColFail::
GetBAddrTo () const
{
    return ToGet[Data.p0.Conf] (Data);
}

unsigned32 EV_RowColFail::
GetZAddr () const
{
    return ZAddrGet[Data.p0.Conf] (Data);
}

void EV_RowColFail::
Set (EV_FailRecordStatus stat, int aaddr, int bfrom, int bto)
{
    Data.SetStatus (stat);		/* Must be before the Ref, From and To */
    RefSet[Data.p0.Conf] (Data, aaddr);
    FromSet[Data.p0.Conf] (Data, bfrom);
    ToSet[Data.p0.Conf] (Data, bto);
    Data.SetValid (TRUE);
}

void EV_RowColFail::
Set (EV_FailRecordStatus stat, int aaddr, int bfrom, int bto, int dnum)
{
    Data.SetStatus (stat);
    DataSet[Data.p0.Conf] (Data, dnum);
    RefSet[Data.p0.Conf] (Data, aaddr);
    FromSet[Data.p0.Conf] (Data, bfrom);
    ToSet[Data.p0.Conf] (Data, bto);
    Data.SetValid (TRUE);
}

void EV_RowColFail::
Set (EV_FailRecordStatus stat, int aaddr, int bfrom, int bto, int zaddr, int dnum)
{
    Data.SetStatus (stat);
    DataSet[Data.p0.Conf] (Data, dnum);
    RefSet[Data.p0.Conf] (Data, aaddr);
    FromSet[Data.p0.Conf] (Data, bfrom);
    ZAddrSet[Data.p0.Conf] (Data, zaddr);
    ToSet[Data.p0.Conf] (Data, bto);
    Data.SetValid (TRUE);
}

void EV_RowColFail::
Print () const
{
    const char *info = Id ();
    if (info != NULL)
	fprintf (stdout, "%s", info);
    else
	fprintf (stdout, "??:??:??");
}

static int evFICnt = 0;
static char evFIBuff[64][32]; 

const char *EV_RowColFail::
Id () const
{
    char *buff = evFIBuff[evFICnt & 0x3F];
    evFICnt++;
    if (Data.Valid ()) {
	if (Data.IsPhysical ()) {
	    if (Data.GetStatus () == EV_YAddress)
		sprintf (buff, "C%d:R%d-R%d", GetAAddr (), GetBAddrFrom (), GetBAddrTo ());
	    else
		sprintf (buff, "R%d:C%d-C%d", GetAAddr (), GetBAddrFrom (), GetBAddrTo ());
	}
	else {
	    if (Data.ZValid ()) {
	    	if (Data.GetStatus () == EV_YAddress)
		    sprintf (buff, "Y%d:X%d-X%d:Z%d:D%d", GetAAddr (), GetBAddrFrom (), GetBAddrTo (), GetZAddr (), GetData ());
	    	else
		    sprintf (buff, "X%d:Y%d-Y%d:Z%d:D%d", GetAAddr (), GetBAddrFrom (), GetBAddrTo (), GetZAddr (), GetData ());
	    }
	    else {
	    	if (Data.GetStatus () == EV_YAddress)
		    sprintf (buff, "Y%d:X%d-X%d:D%d", GetAAddr (), GetBAddrFrom (), GetBAddrTo (), GetData ());
	    	else
		    sprintf (buff, "X%d:Y%d-Y%d:D%d", GetAAddr (), GetBAddrFrom (), GetBAddrTo (), GetData ());
	    }
	}
    }
    else
	sprintf (buff, "??:??:??");
    return buff;
}

int EV_RowColFail::
NumFails () const
{
    if (Data.Valid ()) {
	int ret = ToGet[Data.p0.Conf] (Data) - FromGet[Data.p0.Conf] (Data);
	if (ret > 0)
	    return ret;
    }
    return 0;
}

boolean EV_RowColFail::
IsPhysical () const
{
    return Data.IsPhysical ();
}


/* ***************************************************************************** */
/* EV_SparseFail */

void EV_SparseFail::
Init ()
{
    Data.Init ();
}

void EV_SparseFail::
Reset ()
{
    EVM_FlmyInfoConfig conf = Data.GetConfig ();
    Data.Init ();
    Data.SetConfig (conf);
    Data.SetValid (FALSE);
}

void EV_SparseFail::
SetConfig (EVM_FlmyInfoConfig conf)
{
    Data.SetConfig (conf);
}

EVM_FlmyInfoConfig EV_SparseFail::
GetConfig () const
{
    return Data.GetConfig ();
}

unsigned32 EV_SparseFail::
GetData () const
{
    return DataGet[Data.p0.Conf] (Data);
}

unsigned32 EV_SparseFail::
GetXAddr () const
{
    return XAddrGet[Data.p0.Conf] (Data);
}

unsigned32 EV_SparseFail::
GetYAddr () const
{
    return YAddrGet[Data.p0.Conf] (Data);
}

unsigned32 EV_SparseFail::
GetZAddr () const
{
    return ZAddrGet[Data.p0.Conf] (Data);
}

void EV_SparseFail::
Set (int xaddr, int yaddr, int dnum)
{
    Data.SetConfig (EVM_LogSparse);		/* Default Logical Sparse fail */
    DataSet[Data.p0.Conf] (Data, dnum);
    XAddrSet[Data.p0.Conf] (Data, xaddr);
    YAddrSet[Data.p0.Conf] (Data, yaddr);
}

void EV_SparseFail::
Set (int xaddr, int yaddr, int zaddr, int dnum)
{
    Data.SetConfig (EVM_LogSparseZ);
    DataSet[Data.p0.Conf] (Data, dnum);
    XAddrSet[Data.p0.Conf] (Data, xaddr);
    YAddrSet[Data.p0.Conf] (Data, yaddr);
    ZAddrSet[Data.p0.Conf] (Data, zaddr);
}

void EV_SparseFail::
SetFields (int xaddr, int yaddr, int zaddr, int dnum)
{
    Data.SetValid (TRUE);
    DataSet[Data.p0.Conf] (Data, dnum);
    XAddrSet[Data.p0.Conf] (Data, xaddr);
    YAddrSet[Data.p0.Conf] (Data, yaddr);
    ZAddrSet[Data.p0.Conf] (Data, zaddr);
}

unsigned32 EV_SparseFail::
GetRAddr () const
{
    return XAddrGet[Data.p0.Conf] (Data);
}

unsigned32 EV_SparseFail::
GetCAddr () const
{
    return YAddrGet[Data.p0.Conf] (Data);
}

void EV_SparseFail::
Set (int row, int col)
{
    Data.SetConfig (EVM_PhySparse);		/* Default Logical Sparse fail */
    XAddrSet[Data.p0.Conf] (Data, row);
    YAddrSet[Data.p0.Conf] (Data, col);
}

EV_FailHeader EV_SparseFail::
GetHeader () const
{
    return Data.GetHeader ();
}

void EV_SparseFail::
Print () const
{
    const char *info = Id ();
    if (info != NULL)
	fprintf (stdout, "%s", info);
    else
	fprintf (stdout, "??:??:??");
}

const char *EV_SparseFail::
Id () const
{
    char *buff = evFIBuff[evFICnt & 0x3F];
    evFICnt++;
    if (Data.Valid ()) {
	if (Data.IsPhysical ())
	    sprintf (buff, "R%d:C%d", GetXAddr (), GetYAddr ());
	else {
	    if (Data.ZValid ())
	    	sprintf (buff, "X%d:Y%d:Z%d:D%d", GetXAddr (), GetYAddr (), GetZAddr (), GetData ());
	    else
	    	sprintf (buff, "X%d:Y%d:D%d", GetXAddr (), GetYAddr (), GetData ());
	}
    }
    else
	strcpy (buff, "??:??:??");

    return buff;
}

boolean EV_SparseFail::
Valid () const
{
    return Data.Valid ();
}

int EV_SparseFail::
NumFails () const
{
    return 1;
}

boolean EV_SparseFail::
IsPhysical () const
{
    return Data.IsPhysical ();
}

/* ***************************************************************************** */
/* EV_FlmyInfo */

void EV_FlmyInfo::
Print () const     {
    if (SparseFail.GetHeader () == EV_Sparse)
        SparseFail.Print ();
    else
        RowColFail.Print ();
}

const char *EV_FlmyInfo::
Id () const
{
    if (SparseFail.GetHeader () == EV_Sparse)
        return SparseFail.Id ();
    return RowColFail.Id ();
}

boolean EV_FlmyInfo::
#if !defined(TPA)
Set (const char *str)
#else
Set (const char *)
#endif
{
#if !defined(TPA)

    const int local_debug = 0;
    const boolean ENABLE_PHYSICAL_FAIL_STRINGS = FALSE;

    if (str != NULL) {
	SparseFail.Reset ();
        const int strbuff_len = 128;
	char strbuff[strbuff_len];
	char *toks[5];
	int ntoks = 0;
        boolean IsRowCol = FALSE, IsPhysical = FALSE, IsLogical = FALSE;
        int x_index = -1, y_index = -1, z_index = -1, d_index = -1, r_index = -1, c_index = -1;
        int addresses[6][2];

        // initialize addresses array
        for (int ii = 0; ii < 6; ii++) {
            addresses[ii][0] = -1;
            addresses[ii][1] = -1;
	}

        // copy locally and transform the string to uppercase
        int jj;
        for (jj = 0; str[jj] && jj < strbuff_len-1; jj++) 
            strbuff[jj] = toupper(str[jj]);
        strbuff[jj] = '\0';

        // break string into colon delimited tokens
    char* l;
	toks[0] = strtok_r (strbuff, ": ", &l);
        while ( (toks[ntoks] != NULL) && (ntoks <= 5)) {

            if (local_debug) printf("Token[%d] = '%s'\n", ntoks, toks[ntoks]);
            toks[++ntoks] = strtok_r (NULL, ": ", &l);
	}

        for (int ii=0; ii < ntoks; ii++) {
            // find and store field types
            if (ENABLE_PHYSICAL_FAIL_STRINGS) {
                if (strchr(toks[ii],'X') && !strpbrk(toks[ii],"YZDRC")) 
                    x_index = ii;
                else if (strchr(toks[ii],'Y') && !strpbrk(toks[ii],"XZDRC")) 
                    y_index = ii;
                else if (strchr(toks[ii],'Z') && !strpbrk(toks[ii],"XYDRC")) 
                    z_index = ii;
                else if (strchr(toks[ii],'D') && !strpbrk(toks[ii],"XYZRC")) 
                    d_index = ii;
                else if (strchr(toks[ii],'R') && !strpbrk(toks[ii],"XYZDC")) 
                    r_index = ii;
                else if (strchr(toks[ii],'C') && !strpbrk(toks[ii],"XYZDR")) 
                    c_index = ii;
                else return FALSE;
	    }
	    else {
                if (strchr(toks[ii],'X') && !strpbrk(toks[ii],"YZD")) 
                    x_index = ii;
                else if (strchr(toks[ii],'Y') && !strpbrk(toks[ii],"XZD")) 
                    y_index = ii;
                else if (strchr(toks[ii],'Z') && !strpbrk(toks[ii],"XYD")) 
                    z_index = ii;
                else if (strchr(toks[ii],'D') && !strpbrk(toks[ii],"XYZ")) 
                    d_index = ii;
                else return FALSE;
	    }
            // store field numbers
            char *numptr;
            if (numptr = strpbrk(toks[ii],"0123456789")) addresses[ii][0] = atoi(numptr);
            else return FALSE;

            if ((numptr = strchr(toks[ii],'-')) && (strchr(toks[ii],'Z') == NULL) && (strchr(toks[ii],'D') == NULL)) { // range
                if (!IsRowCol) {
                    IsRowCol = TRUE;
                    if (numptr = strpbrk(numptr,"0123456789")) addresses[ii][1] = atoi(numptr);
                    else return FALSE;
		}
                else return FALSE;
	    }
	}
        
        // set logical and physical flags
        if ((x_index >= 0) && (y_index >= 0) && (d_index >= 0)) IsLogical = TRUE;
        if ((r_index >= 0) && (c_index >= 0)) IsPhysical = TRUE;

        if (local_debug) {
            printf("X:%d Y:%d Z:%d D:%d R:%d C:%d\n", x_index, y_index, z_index, d_index, r_index, c_index);
            printf("IsLogical:%s IsPhysical:%s\n", IsLogical?"TRUE":"FALSE", IsPhysical?"TRUE":"FALSE");
            for (int ii=0; ii < ntoks; ii++) {
                printf("Addresses[%d] %d, %d\n", ii, addresses[ii][0],  addresses[ii][1]);
            }
	}

        if ((IsLogical && IsPhysical) || (!IsLogical && !IsPhysical)) return FALSE;

        // process row/column failures
        if (IsRowCol) {
            if (IsLogical) {
   	        EV_FailRecordStatus rtype;
                if (addresses[x_index][1] >= 0) rtype = EV_YAddress;
                else if (addresses[y_index][1] >= 0) rtype = EV_XAddress;
                else return FALSE;

                // if Z address is specified
                if (z_index >= 0) {

                    RowColFail.SetConfig (EV_FlogFailData::CalcLogConfig (evM_GetEncodedValue(addresses[x_index][0]), 
                                          evM_GetEncodedValue(addresses[y_index][0]), evM_GetEncodedValue((addresses[z_index][0] == 0) ? 1 : 0)));
	            if (rtype == EV_YAddress)
                        RowColFail.Set (rtype, addresses[y_index][0], addresses[x_index][0], addresses[x_index][1], addresses[z_index][0], addresses[d_index][0]);
                    else 
                        RowColFail.Set (rtype, addresses[x_index][0], addresses[y_index][0], addresses[y_index][1], addresses[z_index][0], addresses[d_index][0]);
		}
		else {

	    	    RowColFail.SetConfig (EV_FlogFailData::CalcLogConfig (evM_GetEncodedValue(addresses[x_index][0]), evM_GetEncodedValue(addresses[y_index][0])));

	            if (rtype == EV_YAddress) 
                        RowColFail.Set (rtype, addresses[y_index][0], addresses[x_index][0], addresses[x_index][1], addresses[d_index][0]);
                    else
                        RowColFail.Set (rtype, addresses[x_index][0], addresses[y_index][0], addresses[y_index][1], addresses[d_index][0]);
		}
	        return TRUE;
	    }
	    else if (IsPhysical) {
   	        EV_FailRecordStatus rtype;
                if (addresses[c_index][1] >= 0) rtype = EV_XAddress;
                else if (addresses[r_index][1] >= 0) rtype = EV_YAddress;
                else return FALSE;

	    	RowColFail.SetConfig (EV_FlogFailData::CalcPhyConfig (evM_GetEncodedValue(addresses[r_index][0]), evM_GetEncodedValue(addresses[c_index][0])));
	            
                if (rtype == EV_XAddress) {
		    if (local_debug) printf("EV_XAddress R[0]:%d C[0]:%d C[1]:%d\n", addresses[r_index][0], addresses[c_index][0], addresses[c_index][1]);
                    RowColFail.Set (rtype, addresses[r_index][0], addresses[c_index][0], addresses[c_index][1]);
                }
                else {
		    if (local_debug) printf("EV_YAddress C[0]:%d R[0]:%d R[1]:%d\n", addresses[c_index][0], addresses[r_index][0], addresses[r_index][1]);
		    RowColFail.Set (rtype, addresses[c_index][0], addresses[r_index][0], addresses[r_index][1]);
		}
	        return TRUE;
	    }
            else return FALSE;
	}
        // process sparse failures
	else {
            if (IsLogical) {
                // if Z address is specified
                if (z_index >= 0) {
	  	    SparseFail.SetConfig (EVM_LogSparseZ);
	    	    SparseFail.Set (addresses[x_index][0], addresses[y_index][0], addresses[z_index][0], addresses[d_index][0]);
		}
		// Z not specified
                else {
		    SparseFail.SetConfig (EVM_LogSparse);
	    	    SparseFail.Set (addresses[x_index][0], addresses[y_index][0], addresses[d_index][0]);
		}
	        return TRUE;
	    }
 	    else if (IsPhysical) {
	        SparseFail.SetConfig (EVM_PhySparse);
	        SparseFail.Set (addresses[r_index][0], addresses[c_index][0]);
	        return TRUE;
	    }
            else return FALSE;
	}
    }

#endif
    return FALSE;
}

boolean EV_FlmyInfo::
Valid () const
{
    return SparseFail.Valid ();
}

int EV_FlmyInfo::
NumFails () const
{
    if (SparseFail.GetHeader () == EV_Sparse)
        return SparseFail.NumFails ();
    return RowColFail.NumFails ();
}

boolean EV_FlmyInfo::
IsPhysical () const
{
    return SparseFail.IsPhysical ();
}

void EV_FlmyInfo::
SetFields (const EV_FlmyInfo &other)
{
    if (other.Valid ()) {
	if (other.IsPhysical ()) {
	    if (other.SparseFail.GetHeader () == EV_RowCol)
		RowColFail.Set (other.RowColFail.GetStatusA (), other.RowColFail.GetAAddr (), 
				other.RowColFail.GetBAddrFrom (), other.RowColFail.GetBAddrTo ());
	    else
		SparseFail.Set (other.SparseFail.GetRAddr (), other.SparseFail.GetCAddr ());
	}
	else {			/* logical */
	    if (other.SparseFail.GetHeader () == EV_RowCol)
		RowColFail.Set (other.RowColFail.GetStatusA (), other.RowColFail.GetAAddr (), 
				other.RowColFail.GetBAddrFrom (), other.RowColFail.GetBAddrTo (), 
				other.RowColFail.GetZAddr (), other.RowColFail.GetData ());
	    else 
		SparseFail.SetFields (other.SparseFail.GetXAddr (), other.SparseFail.GetYAddr (), 
				other.SparseFail.GetZAddr (), other.SparseFail.GetData ());
	}
    }
}

void EV_FlmyInfo::
Init ()
{
    SparseFail.Init ();
}

void EV_FlmyInfo::
SetConfig (EVM_FlmyInfoConfig conf)
{
    SparseFail.SetConfig (conf);
}

EVM_FlmyInfoConfig EV_FlmyInfo::
GetConfig () const
{
    return SparseFail.GetConfig ();
}

/* ***************************************************************************** */

#if !defined(TPA)

#include <sys/types.h>
#include <unistd.h>
#include <MemoryBitMapFile.hxx>

/* ***************************************************************************** */

static struct {
    int32 SegSize;
    int32 BlockSize;
    int32 Shift;
    int32 Mask;
} evm_BlockSizes[] = {
    {   0x20000,        0x01000,        12,     0xFFF },        /* 131072 bytes */
    {   0x40000,        0x02000,        13,     0x1FFF },       /* 262144 bytes */
    {   0x80000,        0x04000,        14,     0x3FFF },       /* 524288 bytes */
    {   0x100000,       0x08000,        15,     0x7FFF },       /* 1048576 bytes */
    {   0x200000,       0x10000,        16,     0xFFFF },       /* 2097152 bytes */
    {   0x400000,       0x20000,        17,     0x1FFFF },      /* 4194304 bytes */
    {   0x800000,       0x040000,       18,     0x3FFFF },      /* 8388608 bytes */
    {   0x1000000,      0x080000,       19,     0x7FFFF }       /* 16777216 bytes */
};
static int ev_SHMCheckBlock ()
{
    int seg_size = EV_SharedMemory::SegmentSize();
    for (int ii = 0; ii < EV_DIM (evm_BlockSizes); ii++) {
       if ((seg_size <= evm_BlockSizes[ii].SegSize) && (seg_size > (evm_BlockSizes[ii].SegSize >> 1)))
           return ii;
    }
    return EV_DIM (evm_BlockSizes) - 1;
}

 
int EV_FlmyInfoArray::
BShift ()    
{ 
    if (BlockSel < 0)
	BlockSel = ev_SHMCheckBlock ();
    return evm_BlockSizes[BlockSel].Shift; 
}

int EV_FlmyInfoArray::
BMask ()     
{ 
    if (BlockSel < 0)
	BlockSel = ev_SHMCheckBlock ();
    return evm_BlockSizes[BlockSel].Mask; 
}

int EV_FlmyInfoArray::
BSize ()     
{ 
    if (BlockSel < 0)
	BlockSel = ev_SHMCheckBlock ();
    return evm_BlockSizes[BlockSel].BlockSize; 
}

int EV_FlmyInfoArray::BlockSel = -1;

int EV_FlmyInfoArray::
NumArrays () const 
{
    if (BlockSel < 0)
	BlockSel = ev_SHMCheckBlock ();
    return (NData + evm_BlockSizes[BlockSel].BlockSize - 1) >> evm_BlockSizes[BlockSel].Shift;
}

EV_FlmyInfoArray::
EV_FlmyInfoArray () : BaseSharedObject (), Data (), NData (0), Default ()
{
    Default.Init ();
}

EV_FlmyInfoArray::
EV_FlmyInfoArray (const EV_FlmyInfo &def) : BaseSharedObject (), Data (), NData (0), Default ()
{
    Default = def;
}

EV_FlmyInfoArray::
EV_FlmyInfoArray (EVM_FlmyInfoConfig conf) : BaseSharedObject (), Data (), NData (0), Default ()
{
    Default.Init ();
    Default.SparseFail.SetConfig (conf);
    Default.SparseFail.Reset ();
}

EV_FlmyInfoArray::
EV_FlmyInfoArray (const EV_FlmyInfoArray &other) : BaseSharedObject (), Data (), NData (0), Default ()
{
    Resize (other.NData);
    Default = other.Default;
    int narrs = NumArrays ();
    if (narrs > 1) {
	for (int ii = 0; ii < narrs; ii++) {
	    EV_FlmyInfoArray *my_arr = GetArr (ii);
	    EV_FlmyInfoArray *o_arr = other.GetArr (ii);
	    if ((my_arr != NULL) && (o_arr != NULL))
		*my_arr = *o_arr;
	}
    }
    else if (NData > 0) {
	EV_FlmyInfo *my_arr = (EV_FlmyInfo *) Data.dref ();
	EV_FlmyInfo *o_arr = (EV_FlmyInfo *) other.Data.dref ();
    	if ((my_arr != NULL) && (o_arr != NULL))
	     memcpy (reinterpret_cast<void*>(my_arr), o_arr, NData * sizeof (EV_FlmyInfo));
    }
}

EV_FlmyInfoArray::
~EV_FlmyInfoArray ()
{
    Zap ();
}

EV_FlmyInfoArray &EV_FlmyInfoArray::
operator = (const EV_FlmyInfoArray &other)
{
    Zap ();
    Resize (other.NData);
    Default = other.Default;
    int narrs = NumArrays ();
    if (narrs > 1) {
	for (int ii = 0; ii < narrs; ii++) {
	    EV_FlmyInfoArray *my_arr = GetArr (ii);
	    EV_FlmyInfoArray *o_arr = other.GetArr (ii);
	    if ((my_arr != NULL) && (o_arr != NULL))
		*my_arr = *o_arr;
	}
    }
    else if (NData > 0) {
	EV_FlmyInfo *my_arr = (EV_FlmyInfo *) Data.dref ();
	EV_FlmyInfo *o_arr = (EV_FlmyInfo *) other.Data.dref ();
    	if ((my_arr != NULL) && (o_arr != NULL))
	     memcpy (reinterpret_cast<void*>(my_arr), o_arr, NData * sizeof (EV_FlmyInfo));
    }
    return *this;
}

EV_FlmyInfo &EV_FlmyInfoArray::
operator[] (int which)
{
    Resize (which);
    int bnum = which >> BShift ();
    int narrs = NumArrays ();
    if (narrs > 1) {
	shmptr *PtrArr = (shmptr *) Data.dref ();
	assert (PtrArr != NULL);
	EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[bnum].dref ();
	tr_assert (Arr != NULL);
	return (*Arr)[which & BMask ()];
    }
    EV_FlmyInfo *Arr = (EV_FlmyInfo *) Data.dref (); 
    tr_assert (Arr != NULL);
    return Arr[which];
}

const EV_FlmyInfo &EV_FlmyInfoArray::
operator[] (int which) const
{
    return ((EV_FlmyInfoArray *) this) -> operator[] (which);
}




void EV_FlmyInfoArray::
PreSize (int which)
{
    Resize (which);
}

int EV_FlmyInfoArray::
LargestDefined () const
{
    int narrs = NumArrays ();
    if (narrs > 1) {
	shmptr *PtrArr = (shmptr *) Data.dref ();
	assert (PtrArr != NULL);
	for (int ii = narrs - 1; ii >= 0; ii--) {
	    EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[ii].dref ();
	    if (Arr != NULL) {
		int ldef  = Arr -> LargestDefined ();
		if (ldef >= 0)
		    return (BSize () * ii) + ldef;
	    }
	}
    }
    else if (NData > 0) {
	EV_FlmyInfo *Arr = (EV_FlmyInfo *) Data.dref ();
	tr_assert (Arr != NULL);
	if (Arr[0] == Default)
	    return -1;
	if (Arr[NData - 1] != Default)
	    return NData - 1;
	double Point = (double) NData / 2;
	double Inc = Point / 2;
	while (Inc >= 0.5) {
	    if (Arr[(int) Point] == Default)
		Point -= Inc;
	    else
		Point += Inc;
	    Inc /= 2;
	}
	int ret = (int) Point + 2;
	if (ret >= NData)
	    ret = NData - 1;
	for (int zz = 0; zz < 5; zz++)
	    if (Arr[ret - zz] != Default)
		return ret - zz; 
	return (int) Point;
    }
    return -1;
}

void EV_FlmyInfoArray::
Zap ()
{
    int narrs = NumArrays ();
    if (narrs > 1) {
	shmptr *PtrArr = (shmptr *) Data.dref ();
	assert (PtrArr != NULL);
	for (int ii = 0; ii < narrs; ii++) {
	    EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[ii].dref ();
	    if (Arr != NULL)
		delete Arr;
	}
    }
    Data.free ();
    NData = 0;
}

void EV_FlmyInfoArray::
Reset ()
{
    int narrs = NumArrays ();
    if (narrs > 1) {
	shmptr *PtrArr = (shmptr *) Data.dref ();
	assert (PtrArr != NULL);
	for (int ii = 0; ii < narrs; ii++) {
	    EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[ii].dref ();
	    if (Arr != NULL)
		Arr -> Reset ();
	}
    }
    else if (NData > 0) {
	EV_FlmyInfo *Arr = (EV_FlmyInfo *) Data.dref ();
	tr_assert (Arr != NULL);
	int Num = LargestDefined () + 1;
	for (int ii = 0; ii < Num; ii++)
	    Arr[ii] = Default;
    }
}

void EV_FlmyInfoArray::
Resize (int which)
{
    if (which >= NData) {
	int modulo = (which & 0x7FFF0000) ? 16384 : (which & 0xFF00) ? 128 : 16;
	int new_size = ((which + modulo) & ~(modulo - 1));
    	if (BlockSel < 0)
	    BlockSel = ev_SHMCheckBlock ();
	int new_narrs = (new_size + evm_BlockSizes[BlockSel].BlockSize - 1) >> evm_BlockSizes[BlockSel].Shift;
	int narrs = NumArrays ();
	if (new_narrs > 1) {
	    if (narrs > 1) {		/* Both already arrays of arrays */
		Data.realloc (new_narrs * sizeof (shmptr), BASE_SHMINFO);
		int added = new_narrs - narrs;
		if (added > 0) {
		    shmptr *PtrArr = (shmptr *) Data.dref ();
		    tr_assert (PtrArr != NULL);
		    memset (reinterpret_cast<void*>(&PtrArr[narrs]), char (0), added * sizeof (shmptr));
		}
	    }
	    else {			/* Changing from an array to array of arrays */
	    	shmptr new_data;
	    	new_data.malloc (new_narrs * sizeof (shmptr), BASE_SHMINFO);
	    	shmptr *new_ptrs = (shmptr *) new_data.dref ();
	    	tr_assert (new_ptrs != NULL);
	    	memset (reinterpret_cast<void*>(new_ptrs), char (0), new_narrs * sizeof (shmptr));
		if (narrs > 0) {	/* Will be zero only if NData is zero */
		    EV_FlmyInfoArray *temp = new(BASE_SHMINFO) EV_FlmyInfoArray (Default);
		    tr_assert (temp != NULL);
		    new_ptrs[0] = *temp;	/* Stuff first element */
		    temp -> Data = Data;
		    temp -> NData = NData;
		    temp -> Resize (BSize () - 1);
		}
		Data = new_data;	/* Copy array of shmptrs into Data variable */
	    }
	    shmptr *PtrArr = (shmptr *) Data.dref ();
	    tr_assert (PtrArr != NULL);
	    int last_block = new_size >> BShift ();
	    for (int ii = narrs; ii < (new_narrs - 1); ii++) {
	    	EV_FlmyInfoArray *temp = new(BASE_SHMINFO) EV_FlmyInfoArray (Default);
		tr_assert (temp != NULL);
		temp -> Resize (BSize () - 1);
		PtrArr[ii] = *temp;
	    }
	    int rem = (new_size - 1) & BMask ();
	    if (rem == 0) rem = 1;
	    if ((new_narrs - narrs) > 0) {
	    	EV_FlmyInfoArray *temp = new(BASE_SHMINFO) EV_FlmyInfoArray (Default);
		tr_assert (temp != NULL);
		temp -> Resize (rem);
		PtrArr[new_narrs - 1] = *temp;
	    }
	    else {
		EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[narrs - 1].dref ();
		if (Arr != NULL)
		    Arr -> Resize (rem);
	    }
	}
	else {
	    tr_assert (narrs <= 1);
	    Data.realloc (new_size * sizeof (EV_FlmyInfo), BASE_SHMINFO);
	    EV_FlmyInfo *Arr = (EV_FlmyInfo *) Data.dref ();
	    tr_assert (Arr != NULL);
	    for (int ii = NData; ii < new_size; ii++)
		Arr[ii] = Default;
	}
	NData = new_size;
    }
}

void EV_FlmyInfoArray::
SetDefault (const EV_FlmyInfo &def)
{
    if (def != Default) {
    	int narrs = NumArrays ();
    	if (narrs > 1) {
	    shmptr *PtrArr = (shmptr *) Data.dref ();
	    tr_assert (PtrArr != NULL);
	    for (int ii = 0; ii < narrs; ii++) {
	    	EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[ii].dref ();
	    	if (Arr != NULL)
		    Arr -> SetDefault (def);
	    }
    	}
	else if (NData > 0) {
	    EV_FlmyInfo *Arr = (EV_FlmyInfo *) Data.dref ();
	    tr_assert (Arr != NULL);
	    for (int ii = 0; ii < NData; ii++)
	    	if (Arr[ii] == Default)
		   Arr[ii] = def;
	}
	Default = def;
    }
}

void EV_FlmyInfoArray::
SetDefault (EVM_FlmyInfoConfig conf)
{
    EV_FlmyInfo def;
    def.Init ();
    def.SparseFail.SetConfig (conf);
    def.SparseFail.Reset ();
    SetDefault (def); 
}

const EV_FlmyInfo &EV_FlmyInfoArray::
GetDefault () const
{
    return Default;
}

int EV_FlmyInfoArray::
GetSize () const
{
    int narrs = NumArrays ();
    if (narrs > 1) {
	shmptr *PtrArr = (shmptr *) Data.dref ();
	tr_assert (PtrArr != NULL);
	EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[narrs - 1].dref ();
	tr_assert (Arr != NULL);
	return Arr -> GetSize () + ((narrs - 1) * BSize ());
    }
    return NData;
}

int EV_FlmyInfoArray::
AddFail (const EV_FlmyInfo &Rec)
{
    if (Rec.Valid ()) {
	int narrs = NumArrays ();
	if (narrs > 1) {
	    shmptr *PtrArr = (shmptr *) Data.dref ();
	    tr_assert (PtrArr != NULL);
	    for (int ii = 0; ii < narrs; ii++) {
	    	EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[ii].dref ();
	    	if (Arr != NULL) {
		    int num = Arr -> NData;
		    EV_FlmyInfo *recs = (EV_FlmyInfo *) Arr -> Data.dref ();
		    if (recs != NULL) {
			for (int zz = 0; zz < num; zz++)
			    if (recs[zz] == Rec)
				return 0;
		    }
		}
	    }
	}
        else {
	    EV_FlmyInfo *recs = (EV_FlmyInfo *) Data.dref ();
	    if (recs != NULL) {
		for (int zz = 0; zz < NData; zz++)
		    if (recs[zz] == Rec)
			return 0;
	    }
	}
	int num = LargestDefined () + 1;
	operator[] (num).SetFields (Rec);
	return Rec.NumFails ();
    }
    return 0;
}

void EV_FlmyInfoArray::
StuffFails (const EV_FlmyInfo *fails, int nfails)
{
    Zap ();
    if (nfails > 0) {
	int counted_fails = 0;
    	PreSize (nfails - 1);
	int narrs = NumArrays ();
	if (narrs > 1) {
	    shmptr *PtrArr = (shmptr *) Data.dref ();
	    tr_assert (PtrArr != NULL);
	    int fail_count = nfails;
	    int cnt = 0;
	    int bsize = BSize ();
	    while (fail_count > 0) {
		EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[cnt].dref ();
		tr_assert (Arr != NULL);
		EV_FlmyInfo *to = (EV_FlmyInfo *) Arr -> Data.dref ();
		tr_assert (to != NULL);
		int num = (fail_count > bsize) ? bsize : fail_count;
		memcpy (reinterpret_cast<void*>(to), &fails[cnt * bsize], num * sizeof (EV_FlmyInfo));
		cnt++;
		fail_count -= bsize;
	    }
	}
	else {
	    EV_FlmyInfo *to = (EV_FlmyInfo *) Data.dref ();
	    tr_assert (to != NULL)
	    memcpy (reinterpret_cast<void*>(to), fails, nfails * sizeof (EV_FlmyInfo));
	}
    }
}

int EV_FlmyInfoArray::
StuffArray (EV_FlmyInfo *vmem, int array_size, int start) const
{
    int ret  = start;
    if (start < array_size) {
	int narrs = NumArrays ();
	if (narrs > 1) {
	    shmptr *PtrArr = (shmptr *) Data.dref ();
	    tr_assert (PtrArr != NULL);
	    for (int ii = 0; ii < narrs; ii++) {
	    	EV_FlmyInfoArray *Arr = (EV_FlmyInfoArray *) PtrArr[ii].dref ();
	    	if (Arr != NULL)
		    ret = Arr -> StuffArray (vmem, array_size, ret);
		if (ret >= array_size)
		    break;
	    }
	}
	else if (NData > 0) {
	    int largest = LargestDefined ();
	    if (largest >= 0) {
		int to_copy = largest + 1;
		if ((start + to_copy) > array_size)
		    to_copy = array_size - start;
		EV_FlmyInfo *Arr = (EV_FlmyInfo *) Data.dref ();
		tr_assert (Arr != NULL);
		memcpy (reinterpret_cast<void*>(&vmem[start]), Arr, to_copy * sizeof (EV_FlmyInfo));
		ret += to_copy;
	    }
	}
    }
    return ret;
}

EV_FlmyInfoArray *EV_FlmyInfoArray::
GetArr (int which) const
{
    if (which >= 0) {
    	int narrs = NumArrays ();
    	if (narrs > 1) {
	    if (which < narrs) {
	    	shmptr *PtrArr = (shmptr *) Data.dref ();
	    	tr_assert (PtrArr != NULL);
		return (EV_FlmyInfoArray *) PtrArr[which].dref ();
	    }
	}
	else if (which == 0)
	    return (EV_FlmyInfoArray *) this;
    }
    return NULL;
}

/* ***************************************************************************** */
/* EV_FailInfoArray */

EV_FlmyInfo *EV_FailInfoArray::Cache[EVm_FICNumCacheTypes] = { NULL, NULL, NULL, NULL };
int EV_FailInfoArray::CacheSize[EVm_FICNumCacheTypes] = { 0, 0, 0, 0 };

EV_FlmyInfo *EV_FailInfoArray::
GetCache (EV_BitMapViewType view, EV_FailHeader hdr, int size)
{
    int mem = (view == EVM_Physical) ? 
		((hdr == EV_RowCol) ? EVm_FICRowColPhy : EVm_FICSparsePhy) :
		((hdr == EV_RowCol) ? EVm_FICRowColLog : EVm_FICSparseLog);
    if (size > CacheSize[mem]) {
	if ((CacheSize[mem] > 0) && (Cache[mem] != NULL)) {
	    delete[] Cache[mem];
	    Cache[mem] = NULL;
	}
   	if (size > 0)
	    Cache[mem] = new EV_FlmyInfo[size];
	CacheSize[mem] = size;
    }
    return Cache[mem];
}

EV_FailInfoArray::
EV_FailInfoArray () : LNumFails (0), LData (), PNumFails (0), PData (), View (EVM_Logical)
{
}

EV_FailInfoArray::
EV_FailInfoArray (const EV_FailInfoArray &other) : LNumFails (other.LNumFails), PNumFails (other.PNumFails),
		LData (other.LData), PData (other.PData), View (other.View)
{
}

EV_FailInfoArray::
~EV_FailInfoArray ()
{
}

EV_FailInfoArray &EV_FailInfoArray::
operator = (const EV_FailInfoArray &other)
{
    LNumFails = other.LNumFails;
    PNumFails = other.PNumFails;
    LData = other.LData;
    PData = other.PData;
    View = other.View;
    return *this;
}

EV_FlmyInfo &EV_FailInfoArray::
operator [] (int which)
{
    return (View == EVM_Physical) ? PData[which] : LData[which];
}

const EV_FlmyInfo &EV_FailInfoArray::
operator [] (int which) const
{
    return (View == EVM_Physical) ? PData[which] : LData[which];
}

int EV_FailInfoArray::
GetNumFails () const
{
    return (View == EVM_Physical) ? PNumFails : LNumFails;
}

void EV_FailInfoArray::
SetConfig (EVM_FlmyInfoConfig lconf, EVM_FlmyInfoConfig pconf)
{
    LData.SetDefault (lconf);
    PData.SetDefault (pconf);
}

int EV_FailInfoArray::
AddFail (const EV_FlmyInfo &Rec)
{
    if (Rec.Valid ()) {
	if (Rec.IsPhysical ()) {
	    int added = PData.AddFail (Rec);
	    if (added > 0) {
		PNumFails++;
		return added;
	    }
	}
	else {
	    int added = LData.AddFail (Rec);
	    if (added > 0) {
		LNumFails++;
		return added;
	    }
	}
    }
    return 0;
}
       /* return TRUE if it's unique */
void EV_FailInfoArray::
StuffFails (const EV_FlmyInfo *fails, int nfails)
{
    if (nfails > 0) {
	if (fails[0].IsPhysical ()) {
	    PData.StuffFails (fails, nfails);
	    PNumFails = nfails;
	}
	else {
	    LData.StuffFails (fails, nfails);
	    LNumFails = nfails;
	}
    }
}


const EV_FlmyInfo &EV_FailInfoArray::
GetFail (int loc) const
{
    return (View == EVM_Physical) ? PData[loc] : LData[loc];
}

const EV_FlmyInfo *EV_FailInfoArray::
GetAllFails () const
{
    if (View == EVM_Physical) {
	if (PNumFails > 0) {
	    EV_FlmyInfo temp;
	    temp.SetConfig (PData.GetDefault ().GetConfig ());
	    EV_FailHeader hdr = temp.SparseFail.GetHeader ();
	    EV_FlmyInfo *ret = GetCache (View, hdr, PNumFails);
	    PData.StuffArray (ret, PNumFails);
	    return ret;
	}
    }
    else {
	if (LNumFails > 0) {
	    EV_FlmyInfo temp;
	    temp.SetConfig (LData.GetDefault ().GetConfig ());
	    EV_FailHeader hdr = temp.SparseFail.GetHeader ();
	    EV_FlmyInfo *ret = GetCache (View, hdr, LNumFails);
	    LData.StuffArray (ret, LNumFails);
	    return ret;
	}
    }
    return NULL;
}

boolean EV_FailInfoArray::
SetViewMode (EV_BitMapViewType view)
{
    if (view != View) {
    	View = view;
	return TRUE;
    }
    return FALSE;
}

void EV_FailInfoArray::
Reset ()
{
    PData.Reset ();
    LData.Reset ();
    LNumFails = PNumFails = 0;
}

/* ***************************************************************************** */

EV_MemoryBitMapHeader::
EV_MemoryBitMapHeader () : WaferNum (0), SerialNum (0), DieXOrdinate (0), DieYOrdinate (0),
                                                XMAX (1), YMAX (1), DMAX (1), ZMAX(0)
{
}

EV_MemoryBitMapHeader::
EV_MemoryBitMapHeader (int32 wafer, int32 serial,
                                        int32 xordinate, int32 yordinate,
                                        int32 xmax, int32 ymax, int32 dmax, int zmax) :
                                                WaferNum (wafer), SerialNum (serial),
                                                DieXOrdinate (xordinate), DieYOrdinate (yordinate),
                                                XMAX (xmax), YMAX (ymax), DMAX (dmax), ZMAX(zmax) {}
EV_MemoryBitMapHeader::
EV_MemoryBitMapHeader (const EV_MemoryBitMapHeader &other) :
		WaferNum (other.WaferNum), SerialNum (other.SerialNum),
		DieXOrdinate (other.DieXOrdinate), DieYOrdinate (other.DieYOrdinate),
		XMAX (other.XMAX), YMAX (other.YMAX), DMAX (other.DMAX), ZMAX (other.ZMAX)
{
}

EV_MemoryBitMapHeader::
~EV_MemoryBitMapHeader ()
{
}

EV_MemoryBitMapHeader &EV_MemoryBitMapHeader::
operator = (const EV_MemoryBitMapHeader &other)
{
    WaferNum = other.WaferNum;
    SerialNum = other.SerialNum;
    DieXOrdinate = other.DieXOrdinate;
    DieYOrdinate = other.DieYOrdinate;
    XMAX = other.XMAX;
    YMAX = other.YMAX;
    ZMAX = other.ZMAX;
    DMAX = other.DMAX;
    return *this;
}

void EV_MemoryBitMapHeader::
SetMemoryInfo (int32 xmax, int32 ymax, int32 dmax, int32 zmax)
{
    XMAX = xmax;
    YMAX = ymax;
    ZMAX = zmax;
    DMAX = dmax;
}

void EV_MemoryBitMapHeader::
SetWaferInfo (int32 wafer, int32 serial, int32 xord, int32 yord)
{
    WaferNum = wafer;
    SerialNum = serial;
    DieXOrdinate = xord;
    DieYOrdinate = yord;
}

void EV_MemoryBitMapHeader::
HeaderInfo (int32 &wafer, int32 &serial, int32 &xord, int32 &yord, int32 &xmax, int32 &ymax, int32 &zmax, int32 &dmax)
{
    wafer = WaferNum;
    serial = SerialNum;
    xord = DieXOrdinate;
    yord = DieYOrdinate;
    xmax = XMAX;
    ymax = YMAX;
    zmax = ZMAX;
    dmax = DMAX;
}

void EV_MemoryBitMapHeader::
MemoryOrganization (int32 &xmax, int32 &ymax, int32 &dmax) const
{
        xmax = XMAX;
        ymax = YMAX;
        dmax = DMAX;
}

void EV_MemoryBitMapHeader::
MemoryOrganization (int32 &xmax, int32 &ymax, int32 &zmax, int32 &dmax) const
{
        xmax = XMAX;
        ymax = YMAX;
        zmax = ZMAX;
        dmax = DMAX;
}


/* ***************************************************************************** */

EV_MemoryBitMap::EV_MemoryBitMap () : 
			BaseSharedObject (),
			View (EVM_Logical),
			Hdr (), 
			SparseFails (),
			RowColFails (),
			MemDescriptor (),
			NumFails (0),
			TermStatus (EVMD_NoEarlyTermination),
			Solutions (),
			SolutionRes (EVM_MemNotSolved)
{
}

EV_MemoryBitMap::EV_MemoryBitMap (const EV_MemoryBitMapHeader &header) :
			BaseSharedObject (),
			View (EVM_Logical),
			Hdr (header), 
			SparseFails (),
			RowColFails (),
			MemDescriptor (),
			NumFails (0),
			TermStatus (EVMD_NoEarlyTermination),
			Solutions (),
			SolutionRes (EVM_MemNotSolved)
{
}

EV_MemoryBitMap::EV_MemoryBitMap (const EV_MemoryBitMap &other) :
			BaseSharedObject (),
			View (other.View),
			Hdr (other.Hdr), 
			SparseFails (other.SparseFails),
			RowColFails (other.RowColFails),
			MemDescriptor (other.MemDescriptor),
			TermStatus (other.TermStatus),
			NumFails (other.NumFails),
			Solutions (other.Solutions),
			SolutionRes (other.SolutionRes)
{
}

EV_MemoryBitMap::~EV_MemoryBitMap ()
{
    Reset ();
}

EV_MemoryBitMapHeader &EV_MemoryBitMap::
Header ()
{
    return Hdr;
}

const EV_MemoryBitMapHeader &EV_MemoryBitMap::
Header () const
{
    return Hdr;
}

void EV_MemoryBitMap::
Header (const EV_MemoryBitMapHeader &hdr)
{
    Hdr = hdr;
}

int32 EV_MemoryBitMap::
NumberOfRowColFails () const
{
    return RowColFails.GetNumFails ();
}

const EV_FlmyInfo * const EV_MemoryBitMap::
AllRowColFails () const
{
    return (const EV_FlmyInfo * const) RowColFails.GetAllFails ();
}

const EV_MemoryDescriptor * const EV_MemoryBitMap::
MemoryDescriptor () const
{
    return (EV_MemoryDescriptor *)MemDescriptor.dref ();
}

void EV_MemoryBitMap::
MemoryDescriptor (const EV_MemoryDescriptor *mem_descr)
{
    if (mem_descr != NULL) {
    	MemDescriptor = *mem_descr;
	CheckPackInfo ();
    }
}

void EV_MemoryBitMap::
Reset ()
{
    SparseFails.Reset ();
    RowColFails.Reset ();
    SolutionRes = EVM_MemNotSolved;
    TermStatus = EVMD_NoEarlyTermination;
}

void EV_MemoryBitMap::
StuffSparseFails (const EV_FlmyInfo *fails, int nfails)
{
    if (nfails > 0)
	SparseFails.StuffFails (fails, nfails);
}

void EV_MemoryBitMap::
StuffRowColFails (const EV_FlmyInfo *fails, int nfails)
{
    if (nfails > 0)
	RowColFails.StuffFails (fails, nfails);
}

void EV_MemoryBitMap::
GenBitMap (const ev_MemCacheSite &BM)
{
    SparseFails.Reset ();
    RowColFails.Reset ();
    CheckPackInfo ();
    SolutionRes = EVM_MemNotSolved;
    TermStatus = BM.GetTermStatus ();

    NumFails = BM.NumberFails ();
    if (NumFails > 0) {
    	EV_VMFlmyInfoArray &VSparse = BM.GetSparseFails ();
    	EV_VMFlmyInfoArray &VRowCol = BM.GetRowColFails ();
    	int NumSparseFails = VSparse.LargestDefined () + 1;
	EV_FlmyInfo *Fails = NULL;
	if (NumSparseFails > 0) {
    	    Fails = VSparse.GetArray ();
    	    SparseFails.StuffFails (Fails, NumSparseFails);
	}
    	int NumRowColFails = VRowCol.LargestDefined () + 1;
	if (NumRowColFails > 0) {
    	    Fails = VRowCol.GetArray ();
    	    RowColFails.StuffFails (Fails, NumRowColFails);
	}
    	const ev_MemCacheSite *PhyData = BM.GetPhysicalData ();
    	if (PhyData != NULL) {
    	    EV_VMFlmyInfoArray &PSparse = PhyData -> GetSparseFails ();
    	    EV_VMFlmyInfoArray &PRowCol = PhyData -> GetRowColFails ();
    	    NumSparseFails = PSparse.LargestDefined () + 1;
	    if (NumSparseFails > 0) {
    	    	Fails = PSparse.GetArray ();
    	    	SparseFails.StuffFails (Fails, NumSparseFails);
	    }
    	    NumRowColFails = PRowCol.LargestDefined () + 1;
	    if (NumRowColFails > 0) {
    	    	Fails = PRowCol.GetArray ();
    	    	RowColFails.StuffFails (Fails, NumRowColFails);
	    }
	}
    }
}


int32 EV_MemoryBitMap::
NumberOfSparseFails () const
{
    return SparseFails.GetNumFails ();
}

const EV_FlmyInfo * const EV_MemoryBitMap::
AllSparseFails () const
{
    return (const EV_FlmyInfo * const) SparseFails.GetAllFails ();
}

void EV_MemoryBitMap::
AddBitMapFail (const char *str)
{
    EV_FlmyInfo temp;
    if (temp.Set (str)) {
	if (temp.Valid () && (temp.SparseFail.GetHeader () == EV_RowCol))	
	    NumFails += RowColFails.AddFail (temp);
	else
	    NumFails += SparseFails.AddFail (temp);
    	SolutionRes = EVM_MemNotSolved;
    }
}

void EV_MemoryBitMap::
AddBitMapFails (const char *file_name)
{
    if ((file_name != NULL) && (strlen (file_name) > 0)) {
	FILE *fp = fopen (file_name, "r");
	if (fp != NULL) {
	    char buff[8192];
            char* l;
            while (fgets (buff, 4096, fp) !=  NULL) {
		int num = 0;
		char *Arr[256];
		while ((Arr[num] = strtok_r ((num == 0) ? buff : NULL, "\t \n,", &l)) != NULL)
		    num++;
		for (int ii = 0; ii < num; ii++)
		    AddBitMapFail (Arr[ii]);
	    }
    	    SolutionRes = EVM_MemNotSolved;
	    fclose (fp);
	}
    }
}

const char *EV_MemoryBitMap::
GetBitMapFails () const
{
static char buff[65636];
    buff[0] = '\0';
    int NSparse = SparseFails.GetNumFails ();
    const EV_FlmyInfo *Fails = SparseFails.GetAllFails ();
    int num = 0;
    int nbytes = 0;
    int ii = 0; 
    for ( ii = 0; ii < NSparse; ii++) {
	const char *str = Fails[ii].SparseFail.Id ();
	if ((str != NULL) && (strstr (str, "?") == NULL)) {
	    int len = strlen (str);
	    if ((nbytes + len) < 65635) {
	    	strcat (buff, str);
		if ((num & 7) == 7) {
		    strcat (buff, "\n");
		    nbytes += (len + 1);
		}
		else {
		    strcat (buff, "  ");
		    nbytes += (len + 2);
		}
		num++;
	    }
	    else
		break;
	}
    }
    if ((num & 7) > 0)
	strcat (buff, "\n");
    int NRowCol = RowColFails.GetNumFails ();
    Fails = RowColFails.GetAllFails ();
    num = 0;
    for (ii = 0; ii < NRowCol; ii++) {
	const char *str = Fails[ii].RowColFail.Id ();
	if ((str != NULL) && (strstr (str, "?") == NULL)) {
	    int len = strlen (str);
	    if ((nbytes + len) < 65635) {
	    	strcat (buff, str);
		num++;
		if ((num & 7) == 7)
		    strcat (buff, "\n");
		else
		    strcat (buff, " ");
		nbytes += (len + 1);
	    }
	    else
		break;
	}
    }
    return buff;
}

int EV_MemoryBitMap::
GetNumBitMapFails () const
{
     return SparseFails.GetNumFails () + RowColFails.GetNumFails ();
}

const char *EV_MemoryBitMap::
GetBitMapFail (int which) const
{
    int NSparse = SparseFails.GetNumFails ();
    if ((which >= 0) && (which < NSparse))
	return SparseFails.GetFail (which).SparseFail.Id ();
    else if (which >= NSparse) {
	int offset = which - NSparse;
	if (offset < RowColFails.GetNumFails ())
	    return RowColFails.GetFail (offset).RowColFail.Id ();
    }
    return NULL;
}


#define EV_FAILS_PER_WRITE	8192
#if defined(PHASE_EXEC_LIB)
#endif

boolean EV_MemoryBitMap::
OutputBitMapFails (const char *file_name) const
{
    if ((file_name != NULL) && (strlen (file_name) > 0)) {
	FILE *fp = fopen (file_name, "w");
	if (fp != NULL) {
	    const char *str = GetBitMapFails ();
	    if (str != NULL)
		fprintf (fp, "%s", str);
	    fclose (fp);
	    return TRUE;
	}
    }
    else {
	const char *str = GetBitMapFails ();
	if (str != NULL) {
	    fprintf (stdout, "%s", str);
	    fprintf (stdout, "\n\n");
	}
	return TRUE;
    }
    return FALSE;
}

boolean EV_MemoryBitMap::
SetViewMode (EV_BitMapViewType view)
{
    if (view != View) {
	View = view;
	SparseFails.SetViewMode (View);
	RowColFails.SetViewMode (View);
    }
    return FALSE;
}

EV_BitMapViewType EV_MemoryBitMap::
GetViewMode () const
{
    return View;
}

const evM_AddressPack &EV_MemoryBitMap::
GetPackInfo () const
{
    return PackInfo;
}

void EV_MemoryBitMap::
SetPackInfo (const evM_AddressPack &info)
{
    if (info != PackInfo) {		/* Something changed, lets figure out the config */
	PackInfo = info;
	EVM_FlmyInfoConfig LConf, PConf;
	EVM_FlmyInfoConfig LSConf = EV_FlogFailData::CalcConfig (PackInfo, LConf, PConf);
	SparseFails.SetConfig (LSConf, EVM_PhySparse);
	RowColFails.SetConfig (LConf, PConf);
    }
}

void EV_MemoryBitMap::
CheckPackInfo () const
{
    EV_MemoryBitMap *Ptr = (EV_MemoryBitMap *) this;
    EV_MemoryDescriptor *MDesc = (EV_MemoryDescriptor *)MemDescriptor.dref ();
    if ((Ptr != NULL) && (MDesc != NULL)) {
	evM_AddressPack &MDPack = MDesc -> GetPackedAddrs ();
	if (MDPack != PackInfo) {		/* Something changed, lets figure out the config */
	    Ptr -> PackInfo = MDPack;
	    EVM_FlmyInfoConfig LConf, PConf;
	    EVM_FlmyInfoConfig LSConf = EV_FlogFailData::CalcConfig (PackInfo, LConf, PConf);
	    Ptr -> SparseFails.SetConfig (LSConf, EVM_PhySparse);
	    Ptr -> RowColFails.SetConfig (LConf, PConf);
	}
    }
}

void EV_MemoryBitMap::
ConfigGlobalBitMap (int num_rows, int num_cols)
{
    PackInfo.Reset ();
    int NumRowAddr = evM_GetEncodedValue (num_rows);
    int NumColAddr = evM_GetEncodedValue (num_cols);
    PackInfo.GetRowCol ().Config (NumRowAddr, NumColAddr);
    EVM_FlmyInfoConfig LConf, PConf;
    EVM_FlmyInfoConfig LSConf = EV_FlogFailData::CalcConfig (PackInfo, LConf, PConf);
    SparseFails.SetConfig (LSConf, EVM_PhySparse);
    RowColFails.SetConfig (EVM_Log16_16_16, PConf);
}

void EV_MemoryBitMap::
DebugDump1 (FILE *fout, unsigned int indent) const
{
    int32 xmax = 0, ymax = 0, zmax = 0, dmax = 0;
    ((EV_MemoryBitMap *) this) -> Hdr.MemoryOrganization (xmax, ymax, zmax, dmax);
    if (zmax > 0) {
    	fprintf (fout, "%s    XMAX    YMAX    ZMAX    DMAX.\n", Indent (indent));
    	fprintf (fout, "%s%8d%8d%8d%8d\n", Indent (indent), xmax, ymax, zmax, dmax);
    }
    else {
    	fprintf (fout, "%s    XMAX    YMAX    DMAX.\n", Indent (indent));
    	fprintf (fout, "%s%8d%8d%8d\n", Indent (indent), xmax, ymax, dmax);
    }
    int num_fails = ((EV_MemoryBitMap *)this)->NumberOfSparseFails ();
    fprintf (fout, "%sNumber of sparse fails = %d.\n", Indent (indent), num_fails);
    if (zmax > 0)
    	fprintf (fout, "%s   XAddr:YAddr:ZAddr:DataBit.\n", Indent (indent));
    else
    	fprintf (fout, "%s   XAddr:YAddr:DataBit.\n", Indent (indent));
    const EV_FlmyInfo *fails = ((EV_MemoryBitMap*)this)->AllSparseFails ();
    int ii = 0; 
    for ( ii = 0; ii < num_fails; ii++)
	fprintf (fout, "%s%15s\n", EV_NS (Indent (indent)), EV_NS (fails[ii].Id ()));
    num_fails = NumberOfRowColFails ();
    fprintf (fout, "%sNumber of bit/word line fails = %d.\n", Indent (indent), num_fails);
    const EV_FlmyInfo *fails1 = AllRowColFails ();
    if (zmax > 0)
    	fprintf (fout, "%sRef_Addr:From_Addr-To_Addr:ZAddr:DataBit.\n", Indent (indent));
    else
    	fprintf (fout, "%sRef_Addr:From_Addr-To_Addr:DataBit.\n", Indent (indent));
    for (ii = 0; ii < num_fails; ii++)
	fprintf (fout, "%s%15s\n", EV_NS (Indent (indent)), EV_NS (fails1[ii].Id ()));
}

int EV_MemoryBitMap::
SaveToCache (EVf_FlexToc* bitmap_toc)
{
    EV_MemoryBitMapFileData *bitmap_fdata = new EV_MemoryBitMapFileData (this);
    bitmap_toc -> SubmitSection (bitmap_fdata);
    delete bitmap_fdata;
    return TRUE;
}

int EV_MemoryBitMap::
LoadFromCache (EVf_FlexToc* bitmap_toc)
{
    EV_MemoryBitMapFileData *bitmap_fdata = new EV_MemoryBitMapFileData (this);
    bitmap_toc -> RetrieveSection (bitmap_fdata);
    delete bitmap_fdata;
    return TRUE;
}

/* ***************************************************************************** */
/* EVM_GlobalCoords */

EVM_GlobalCoords::
EVM_GlobalCoords () : BaseSharedObject (), SourceBM (), SourceTL (), SourceBR (), 
			DestTL (), FlipRule (EVM_NoFlipping), RotateRule (EVM_NoRotation), Parent ()
{
}

EVM_GlobalCoords::
EVM_GlobalCoords (const EVM_GlobalCoords &other) : BaseSharedObject (), SourceBM (other.SourceBM),
			SourceTL (other.SourceTL), SourceBR (other.SourceBR), 
			DestTL (other.DestTL), FlipRule (other.FlipRule), Parent (),
			RotateRule (other.RotateRule)
{
}

EVM_GlobalCoords::
~EVM_GlobalCoords ()
{
}

void EVM_GlobalCoords::
SetParent (const EV_BitMapContainer *parent)
{
    Parent.Zap ();
    if (parent != NULL)
	Parent = *parent;
}

void EVM_GlobalCoords::
SetStatus (int bits)
{
    EV_BitMapContainer *parent = (EV_BitMapContainer *) Parent.dref ();
    if (parent != NULL)
	parent -> SetStat (bits);
}

EVM_GlobalCoords &EVM_GlobalCoords::
operator = (const EVM_GlobalCoords &other)
{
    SourceBM = other.SourceBM;
    SourceTL = other.SourceTL;
    SourceBR = other.SourceBR;
    DestTL = other.DestTL;
    FlipRule = other.FlipRule;
    RotateRule = other.RotateRule;
    SetStatus (EVM_GlobalDirty);
    return *this;
}

boolean EVM_GlobalCoords::
operator == (const EVM_GlobalCoords &other)
{
    if ((SourceBM == other.SourceBM) && (SourceTL == other.SourceTL) && (SourceBR == other.SourceBR) && 
		(DestTL == other.DestTL) && (FlipRule == other.FlipRule) && (RotateRule == other.RotateRule))
	return TRUE;
    return FALSE;
}

boolean EVM_GlobalCoords::
operator != (const EVM_GlobalCoords &other)
{
    if ((SourceBM == other.SourceBM) && (SourceTL == other.SourceTL) && (SourceBR == other.SourceBR) && 
		(DestTL == other.DestTL) && (FlipRule == other.FlipRule) && (RotateRule == other.RotateRule))
	return FALSE;
    return TRUE;
}

void EVM_GlobalCoords::
SetSourceBM (const EV_BitMapContainer &source)
{
    SourceBM = source;
    SetStatus (EVM_GlobalDirty);
}

const EV_BitMapContainer *EVM_GlobalCoords::
GetSourceBM () const
{
    return (const EV_BitMapContainer *) SourceBM.dref ();
}

void EVM_GlobalCoords::
SetSourceTopLeft (EVM_Coord &coord)
{
    SourceTL = coord;
    SetStatus (EVM_GlobalDirty);
}

const EVM_Coord EVM_GlobalCoords::
GetSourceTopLeft () const
{
    return SourceTL;
}

EVM_Coord &EVM_GlobalCoords::
GetSourceTopLeft ()
{
    return SourceTL;
}

void EVM_GlobalCoords::
SetSourceBotRight (EVM_Coord &coord)
{
    SourceBR = coord;
    SetStatus (EVM_GlobalDirty);
}

const EVM_Coord EVM_GlobalCoords::
GetSourceBotRight () const
{
    return SourceBR;
}

EVM_Coord &EVM_GlobalCoords::
GetSourceBotRight ()
{
    return SourceBR;
}

void EVM_GlobalCoords::
SetDestTopLeft (EVM_Coord &coord)
{
    DestTL = coord;
    SetStatus (EVM_GlobalDirty);
}

const EVM_Coord EVM_GlobalCoords::
GetDestTopLeft () const
{
    return DestTL;
}

EVM_Coord &EVM_GlobalCoords::
GetDestTopLeft ()
{
    return DestTL;
}

void EVM_GlobalCoords::
SetFlipRule (EV_BitMapFlipRule rule)
{
    FlipRule = rule;
    SetStatus (EVM_GlobalDirty);
}

EV_BitMapFlipRule EVM_GlobalCoords::
GetFlipRule () const
{
    return FlipRule;
}

void EVM_GlobalCoords::
SetRotateRule (EV_BitMapRotateRule rule)
{
    RotateRule = rule;
    SetStatus (EVM_GlobalDirty);
}

EV_BitMapRotateRule EVM_GlobalCoords::
GetRotateRule () const
{
    return RotateRule;
}

boolean EVM_GlobalCoords::
Complete () const
{
    if ((SourceBM.dref () != NULL) && (SourceTL.GetRow () < SourceBR.GetRow ()) &&
		(SourceTL.GetCol () < SourceBR.GetCol ()))
	return TRUE;
    return FALSE;
}

/* ***************************************************************************** */
/* EV_BitMapContainer */

EV_BitMapContainer::
EV_BitMapContainer(const char *name)
  : BaseSymbol (EV_MEMORY_BITMAP, name), MemBitMapPtrs (BASE_SYMBOL_SHMINFO, 1), BMId (-1), BMIdExpr (),
		NumFailsExpr (), NumRows (0), NumCols (0), GlobalCoords (BASE_SYMBOL_SHMINFO),
		CachedMemDesc (), GlobalData (BASE_SYMBOL_SHMINFO), StatusWord (EVM_NoStatus)
{
    char f_name[256];
    (void) sprintf (f_name, "%s_cache.flex", (name != NULL) ? name : "unknown");
    file_name.strcpy (f_name, BASE_SYMBOL_SHMINFO);
    file_path.strcpy (EV_CURTP -> GetDir (), BASE_SYMBOL_SHMINFO);
    ProcessBMId ();
    UpdateNumFails (0);
    IncTransactionCount ();

    CheckNullReplace();
}

EV_BitMapContainer::
EV_BitMapContainer (const char *name, const char *f_name, const char *f_path)
  : BaseSymbol (EV_MEMORY_BITMAP, name), MemBitMapPtrs (BASE_SYMBOL_SHMINFO, 1), BMId (-1), BMIdExpr (),
		NumFailsExpr (), NumRows (0), NumCols (0), GlobalCoords (BASE_SYMBOL_SHMINFO),
		CachedMemDesc (), GlobalData (BASE_SYMBOL_SHMINFO), StatusWord (EVM_NoStatus)
{
    file_name.strcpy (f_name, BASE_SYMBOL_SHMINFO);
    file_path.strcpy (f_path, BASE_SYMBOL_SHMINFO);
    ProcessBMId ();
    UpdateNumFails (0);
    IncTransactionCount ();

    CheckNullReplace();
}
 
EV_BitMapContainer::
EV_BitMapContainer (EV_BitMapContainer &other)
  : BaseSymbol (EV_MEMORY_BITMAP), MemBitMapPtrs (BASE_SYMBOL_SHMINFO), BMId (-1), BMIdExpr (),
		NumFailsExpr (), NumRows (other.NumRows), NumCols (other.NumCols), 
		GlobalCoords (BASE_SYMBOL_SHMINFO), CachedMemDesc (other.CachedMemDesc), 
		GlobalData (BASE_SYMBOL_SHMINFO), StatusWord (EVM_NoStatus)
{
    char f_name[256];
    (void) sprintf (f_name, "%s_cache.flex", (GetName () != NULL) ? GetName () : "unknown");
    file_name.strcpy (f_name, BASE_SYMBOL_SHMINFO);
    file_path.strcpy (EV_CURTP -> GetDir (), BASE_SYMBOL_SHMINFO);
    ProcessBMId ();
    UpdateNumFails (0);

    Zap ();
    int largest = other.MemBitMapPtrs.LargestDefined ();
    (void) MemBitMapPtrs[largest];
    int ii = 0; 
    for ( ii = 0; ii <= largest; ii++) {
	EV_MemoryBitMap *bitmap = new(BASE_SYMBOL_SHMINFO) EV_MemoryBitMap (*(other[ii]));
	MemBitMapPtrs[ii] = *bitmap;
    }

    int num_globs = other.GlobalCoords.LargestDefined () + 1;
    if (num_globs > 0)
        GlobalCoords.PreSize (num_globs - 1);
    for (ii = 0; ii < num_globs; ii++) {
        const EVM_GlobalCoords *odef = other.GetGlobalCoords (ii);
        if (odef != NULL) {
            EVM_GlobalCoords &def = ObtainGlobalCoords (ii);
            def = *odef;
        }
    }
    IncTransactionCount ();
}

EV_BitMapContainer::
~EV_BitMapContainer ()
{
    int num = MemBitMapPtrs.LargestDefined () + 1;
    int ii = 0;
    for ( ii = 0; ii < num; ii++) {
	EV_MemoryBitMap *bitmap = (EV_MemoryBitMap *) MemBitMapPtrs[ii].dref ();
	if (bitmap != NULL) {
	    delete bitmap;
	    MemBitMapPtrs.Zap (ii);
	}
    }
    EV_CURTP -> Stage2 () -> DeleteBitMapId (BMId);
    Expr *ee = BMIdExpr.dref ();
    if (ee != NULL) {
	delete ee;
	BMIdExpr.SetNull(); 
    }
    ee = NumFailsExpr.dref ();
    if (ee != NULL) {
	delete ee;
	NumFailsExpr.SetNull(); 
    }
    int num_globs = GlobalCoords.LargestDefined () + 1;
    for (ii = 0; ii < num_globs; ii++) {
        EVM_GlobalCoords *def = (EVM_GlobalCoords *) GlobalCoords[ii].dref ();
        if (def != NULL) {
            delete def;
            GlobalCoords.Zap (ii);
        }
    }
}

void EV_BitMapContainer::
SetStat (int bits)
{
    StatusWord = evM_BitMapStat (StatusWord | bits);
}

void EV_BitMapContainer::
ResetStat (int bits)
{
    StatusWord = evM_BitMapStat (StatusWord & ~bits);
}

EV_MemoryBitMapPtr *EV_BitMapContainer::
GetArray ()        
{ 
    return (EV_MemoryBitMapPtr *) MemBitMapPtrs.GetArray (); 
}

void EV_BitMapContainer::
ProcessBMId ()
{
    BMId = EV_CURTP -> Stage2 () -> GetBitMapId (*this);
    Expr *ee = BMIdExpr.dref ();
    if (ee == NULL) {
        const SharedString *SStr =  EV_CURTP -> GetSharedStringTable ().Submit (
                                                        EV_MEMORY_BITMAP, EV_BITMAP_ID_NAME);
        ee = new(BASE_SYMBOL_SHMINFO) Expr (*this, SStr);
	tr_assert (ee != NULL);
	ee -> FixType (EXPR_INTEGER);
	BMIdExpr = *ee;
    }
    char buff[128];
    sprintf (buff, "%d", BMId);
    ee -> Change (buff);
}

void EV_BitMapContainer::
UpdateNumFails (int nfails, int site)
{
    Expr *ee = NumFailsExpr.dref ();
    if (ee == NULL) {
        const SharedString *SStr =  EV_CURTP -> GetSharedStringTable ().Submit (
                                                        EV_MEMORY_BITMAP, EV_NUMFAILS_NAME);
        ee = new(BASE_SYMBOL_SHMINFO) Expr (*this, SStr);
	tr_assert (ee != NULL);
	ee -> FixType (EXPR_INTEGER);
	NumFailsExpr = *ee;
    }
    if (site >= 0) {
    	if (site <= ev_MaxSite)
	    ee -> Jam (nfails, site);
    	else
	    ee -> Jam (nfails);
    }
}

EV_MemoryBitMap* 
EV_BitMapContainer::
operator[] (int ii) 
{
	EV_MemoryBitMap *bitmap = NULL;
	if ((bitmap = (EV_MemoryBitMap *) (MemBitMapPtrs[ii].dref ())) == NULL) {
		bitmap = new(BASE_SYMBOL_SHMINFO) EV_MemoryBitMap ();
		MemBitMapPtrs[ii] = *bitmap;
	}
	return bitmap;
}

const EV_MemoryBitMap *EV_BitMapContainer::
GetBitMap (int which) const
{
  	if ((which >= 0) && (which < MemBitMapPtrs.GetSize ()))
		return (const EV_MemoryBitMap *) MemBitMapPtrs[which].dref ();
 	return NULL;
}

void EV_BitMapContainer::
Zap ()
{
    int NumCells = MemBitMapPtrs.LargestDefined () + 1;
    EV_MemoryBitMapPtr *arr = GetArray ();
    for (int ii = 0; ii < NumCells; ii++) {
        EV_MemoryBitMap *BitMapData = arr[ii].dref ();
        if (BitMapData != NULL) {
            delete (BitMapData);
            arr[ii].Zap ();
        }
    }
}

int EV_BitMapContainer::
SaveToCache (const char *file, const char *path)
{
    EVf_FlexFile *fileptr = new EVf_FlexFile ();  //create the flex file object
    if (fileptr == NULL)
	return FALSE;

    const char* filepath = NULL;
    const char* filename = NULL;
    if (path == NULL)
	filepath = file_path.dref ();      // get the resolved path
    else {
	filepath = path;
	file_path.strcpy (path, BASE_SYMBOL_SHMINFO);
    }

    if (file == NULL)
	filename = file_name.dref ();
    else {
	filename = file;
	file_name.strcpy (file, BASE_SYMBOL_SHMINFO);
    }

	// get the resolved path, resolved relative paths, environment vars etc.
    const char* resolved_path = ResolveObjectFile ("", filepath, FALSE, GetAIODefaultPath ());
    fileptr -> SetDirName (resolved_path);  //set the path for the file

	// open the file
    EVf_FlexToc *bitmap_toc = fileptr -> OpenFile (EVf_Create, filename, "");
    if  (bitmap_toc == NULL) {
	fileptr -> CloseFile ();
	delete fileptr;
	return FALSE;
    }

    EV_MemoryBitMapContainerFileData::MultipleBitMapInfo bitmap_info;
    memset (&bitmap_info, char (0), sizeof (bitmap_info));
    int site = 0; 
    int write_idx = 0;
    for ( site = MemBitMapPtrs.LargestDefined (), write_idx = 0; site >= 0; site--)
	if (MemBitMapPtrs[site].dref () != NULL)
	    bitmap_info.Sites[write_idx++] = site;

    bitmap_info.MaxSite = write_idx;
    EV_MemoryBitMapContainerFileData *site_data = new EV_MemoryBitMapContainerFileData(&bitmap_info);
    bitmap_toc->SubmitSection(site_data);
    delete site_data;

    EV_MemoryBitMap  *bitmap = NULL;
    for (site = MemBitMapPtrs.LargestDefined (); site >= 0; site--)
	if ((bitmap = (EV_MemoryBitMap *)MemBitMapPtrs[site].dref ()) != NULL)
	    bitmap -> SaveToCache (bitmap_toc);
		
    fileptr -> CloseFile ();
    delete fileptr;

    return TRUE;
}

int EV_BitMapContainer::
LoadFromCache ()
{
    const char *fileptr = file_path.dref (); 
    const char *fname = file_name.dref ();
//	char *file_extension = strstr (filename, ".flex");
//	if (file_extension != NULL) {
//		filename[file_extension - filename] = '\0';
//	}
    return LoadFromCache (fname, fileptr);
}

int EV_BitMapContainer::
LoadFromCache (const char *file, const char *path)
{
    unique_ptr<EVf_FlexFile> fileptr(new EVf_FlexFile ());
    fileptr -> SetDirName (path);
 
    EVf_FlexToc* bitmap_toc = fileptr -> OpenFile (EVf_ReadOnly, file);
    if (bitmap_toc == NULL)
	return FALSE;
 
    EV_MemoryBitMapContainerFileData::MultipleBitMapInfo bitmap_info = {0};
    EV_MemoryBitMapContainerFileData *site_data = new EV_MemoryBitMapContainerFileData(&bitmap_info);
    bitmap_toc->RetrieveSection(site_data);
    delete site_data;

    for (int site = bitmap_info.MaxSite - 1; site >= 0; site--) {
	EV_MemoryBitMap  *bitmap = NULL;
	if ((bitmap = (*this)[bitmap_info.Sites[site]]) != NULL)
	    bitmap -> LoadFromCache (bitmap_toc);
    }
		
    fileptr -> CloseFile ();
    IncTransactionCount ();

    return TRUE;
}

EV_MemoryBitMap *EV_BitMapContainer::
GetSiteBitMap (int site)
{
    if ((site > 0) && (site <= ev_MaxSite))
    	return operator [] (site - 1);
    return NULL;
}

const EV_MemoryBitMap *EV_BitMapContainer::
GetSiteBitMap (int site) const
{
    if ((site > 0) && (site <= ev_MaxSite))
    	return GetBitMap (site - 1);
    return NULL;
}

void EV_BitMapContainer::
ResetBitMapFails (int site)
{
    EV_MemoryBitMap *BM = GetSiteBitMap (site);
    if (BM != NULL)
	BM -> Reset ();	    
}

const evM_AddressPack &EV_BitMapContainer::
GetPackInfo () const
{
    int num = MemBitMapPtrs.GetSize ();
    for (int ii = 0; ii < num; ii++) {
    	const EV_MemoryBitMap *bm = GetBitMap (ii);
	if ((bm != NULL) && bm -> GetPackInfo ().Valid ())
	    return bm -> GetPackInfo ();
    }
    static evM_AddressPack temp;
    temp.Reset ();
    return temp;
}

void EV_BitMapContainer::
SetDescriptor (const EV_MemoryDescriptor *mdesc)
{
    if (mdesc != NULL)
	CachedMemDesc = *mdesc;
    else
	CachedMemDesc.Zap ();
}

const EV_MemoryDescriptor *EV_BitMapContainer::
GetDescriptor () const
{
    const EV_MemoryDescriptor *MD = (const EV_MemoryDescriptor *) CachedMemDesc.dref ();
    if (MD == NULL) {
    	int num = MemBitMapPtrs.GetSize ();
    	for (int ii = 0; ii < num; ii++) {
    	    const EV_MemoryBitMap *bm = GetBitMap (ii);
	    if ((bm != NULL) && (bm -> MemoryDescriptor () != NULL))
	        return bm -> MemoryDescriptor ();
	}
    }
    else
	return MD;
    return NULL;
}

int EV_BitMapContainer::
GetNumRows () const
{
    return NumRows;
}

void EV_BitMapContainer::
SetNumRows (int nrows)
{
    NumRows = nrows;
    SetStat (EVM_GlobalDirty);
}

int EV_BitMapContainer::
GetNumCols () const
{
    return NumCols;
}

void EV_BitMapContainer::
SetNumCols (int ncols)
{
    NumCols = ncols;
    SetStat (EVM_GlobalDirty);
}

int EV_BitMapContainer::
NumGlobalCoords () const
{
    return GlobalCoords.LargestDefined () + 1;
}

EVM_GlobalCoords &EV_BitMapContainer::
ObtainGlobalCoords (int which)
{
    if (which < 0) which = 0;
    EVM_GlobalCoords *def = (EVM_GlobalCoords *)GlobalCoords[which].dref ();
    if (def == NULL) {
	def = new(BASE_SYMBOL_SHMINFO) EVM_GlobalCoords;
	tr_assert (def != NULL);
	def -> SetParent (this);
	GlobalCoords[which] = *def;
	SetStat (EVM_IsGlobal);
    }
    return *def;
}

EVM_GlobalCoords &EV_BitMapContainer::
InsertGlobalCoords (int which)
{
    if (which < 0) which = 0;
    GlobalCoords.Skootch (which);
    return ObtainGlobalCoords (which);
}

const EVM_GlobalCoords *EV_BitMapContainer::
GetGlobalCoords (int which) const
{
    if (which >= 0) {
    	EVM_GlobalCoords *def = (EVM_GlobalCoords *)GlobalCoords[which].dref ();
	return def;
    }
    return NULL;
}

void EV_BitMapContainer::
DeleteGlobalCoords (int which)
{
    if ((which >= 0) && (which < GlobalCoords.GetSize ())) {
	EVM_GlobalCoords *def = (EVM_GlobalCoords *)GlobalCoords[which].dref ();
	if (def != NULL)
	    delete def;
	GlobalCoords.Squeeze (which);
        if (GlobalCoords.LargestDefined () < 1)
	    ResetStat (EVM_IsGlobal);
    }
}

boolean EV_BitMapContainer::
IsGlobalBitMap () const
{
    return (StatusWord & EVM_IsGlobal) ? TRUE : FALSE;
}

void EV_BitMapContainer::
DebugDump__vtl (FILE *fout, unsigned int indent, const char*) const
{
   fprintf(fout,"BitMap ID<%d>\n", MemoryId() );
   if(GetDescriptor())
   fprintf(fout,"MemDscp<%s>\n", GetDescriptor()->Id());
	int largest = MemBitMapPtrs.LargestDefined ();
	for (int site = 0; site <= largest; site++) {
		EV_MemoryBitMap  *bitmap = NULL;
		if ((bitmap = (EV_MemoryBitMap *)MemBitMapPtrs[site].dref ()) != NULL) {
			fprintf (fout, "BIT MAP # %d\n\n", site);
			bitmap -> DebugDump1 (fout, indent);
		}
	}
}

static int evGetWaferId ()
{
    const char *wfr = EV_CURTP -> GetWaferId ();
    if (wfr != NULL) {
        int len = strlen (wfr);
        int num = 0;
        int scale = 1;
        for (int ii = 0; ii < len; ii++) {
            char bit = wfr[len - ii - 1];
            if ((bit >= '0') && (bit <= '9'))
                num += ((bit - '0') * scale);
            scale *= 10;
        }
        return num;
    }
    return 0;
}

struct evM_GlobalBMSetup {
    int CoordIndex;
    short FlipCode;
    short RotateCode;
    unsigned32 SRow;
    unsigned32 SCol;
    unsigned32 DRow;
    unsigned32 DCol;
    unsigned32 ORow;
    unsigned32 OCol;
};

#define evM_GlobalBMSetupSize	(sizeof (evM_GlobalBMSetup) / sizeof (int32))

enum evM_SetupEntries {
    EVM_NumberRows,
    EVM_NumberCols,
    EVM_NumberSetups,
    EVM_NumberSites,
    EVM_ArrayStart
};

#if defined(PHASE_EXEC_LIB)

static void evM_Rotate0 (unsigned32 &row, unsigned32 &col, unsigned32 roff, unsigned32 coff)
{
    row += roff;
    col += coff;
}

static void evM_Rotate1 (unsigned32 &row, unsigned32 &col, unsigned32 roff, unsigned32 coff)
{			/* add col to roff and subtract row from coff */
    unsigned32 temp = coff - row;
    row = roff + col;
    col = temp;
}

static void evM_Rotate2 (unsigned32 &row, unsigned32 &col, unsigned32 roff, unsigned32 coff)
{			/* subtract row from roff and subtract col from coff */
    row = roff - row;
    col = coff - col;
}

static void evM_Rotate3 (unsigned32 &row, unsigned32 &col, unsigned32 roff, unsigned32 coff)
{			/* subtract col from roff and add row to coff */
    unsigned32 temp = coff - row;
    row = roff - col;
    col = temp;
}

static void evM_Flip0 (unsigned32 &row, unsigned32 &col, unsigned32 roff, unsigned32 coff)
{			/* subtract origin */
    row = row - roff;
    col = col - coff;
}

static void evM_Flip1 (unsigned32 &row, unsigned32 &col, unsigned32 roff, unsigned32 coff)
{			/* subtract origin, invert col */
    row = row - roff;
    col = coff - col;
}

static void evM_Flip2 (unsigned32 &row, unsigned32 &col, unsigned32 roff, unsigned32 coff)
{			/* subract origin, invert col and row */
    row = roff - row;
    col = coff - col;
}
static void evM_Flip3 (unsigned32 &row, unsigned32 &col, unsigned32 roff, unsigned32 coff)
{			/* subract origin, invert row */
    row = roff - row;
    col = col - coff;
}

static void (*evM_RotateFunc[])(unsigned32 &, unsigned32 &, unsigned32, unsigned32) = {
    evM_Rotate0,
    evM_Rotate1,
    evM_Rotate2,
    evM_Rotate3
};

static void (*evM_FlipFunc[])(unsigned32 &, unsigned32 &, unsigned32, unsigned32) = {
    evM_Flip0,
    evM_Flip1,
    evM_Flip2,
    evM_Flip3
};

boolean EV_BitMapContainer::
Execute__vtl ()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    if (IsGlobalBitMap ()) {
	if (ExecPrep ()) {
	    int NumSetups = GlobalData[EVM_NumberSetups];
	    ev_VMBitMap &VMB = ev_MemDescBitMaps[BMId];
	    evM_RowColPack Pack;
	    Pack.Config (GlobalData[EVM_NumberRows], GlobalData[EVM_NumberCols]);
	    VMB.Config (GlobalData[EVM_NumberSites], Pack);
	    VMB.Reset ();

	    int32 *Arr = GlobalData.GetArray ();
	    tr_assert (Arr != NULL);
	    evM_GlobalBMSetup *Setups = (evM_GlobalBMSetup *) &Arr[EVM_ArrayStart];
	    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
	    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
		int rsite = site - 1;
	    	for (int setup = 0; setup < NumSetups; setup++) {
	    	    EVM_GlobalCoords *def = (EVM_GlobalCoords *)GlobalCoords[Setups[setup].CoordIndex].dref ();
		    tr_assert (def != NULL);
		    const EV_BitMapContainer *SBM = def -> GetSourceBM ();
		    tr_assert (SBM != NULL);
		    EV_MemoryBitMap *SMBM = (EV_MemoryBitMap *) SBM -> GetSiteBitMap (site);
		    if (SMBM != NULL) {
			EV_BitMapViewType SaveView = SMBM -> GetViewMode ();
			SMBM -> SetViewMode (EVM_Physical);
			int NSparse = SMBM -> NumberOfSparseFails ();
			const EV_FlmyInfo *SFails = SMBM -> AllSparseFails ();
			int ii = 0;
			for ( ii = 0; ii < NSparse; ii++) {
			    unsigned32 row = SFails[ii].SparseFail.GetRAddr ();
			    unsigned32 col = SFails[ii].SparseFail.GetCAddr ();
			    evM_FlipFunc[Setups[setup].FlipCode] (row, col, 
						Setups[setup].SRow, Setups[setup].SCol);
			    evM_RotateFunc[Setups[setup].RotateCode] (row, col, 
						Setups[setup].DRow, Setups[setup].DCol);
			    VMB.AddFail (rsite, 0, row, col);
			}

			int NRowCol = SMBM -> NumberOfRowColFails ();
			const EV_FlmyInfo *RFails = SMBM -> AllRowColFails ();
			for (ii = 0; ii < NRowCol; ii++) {
			    unsigned32 ref = RFails[ii].RowColFail.GetAAddr ();
			    unsigned32 from = RFails[ii].RowColFail.GetBAddrFrom ();
			    unsigned32 to = RFails[ii].RowColFail.GetBAddrTo ();
			    if (RFails[ii].RowColFail.GetStatusA () == EV_YAddress) {
				for (unsigned32 zz = from; zz <= to; zz++) {
				    unsigned32 row = zz;
				    unsigned32 col = ref;
			    	    evM_FlipFunc[Setups[setup].FlipCode] (row, col, 
						Setups[setup].SRow, Setups[setup].SCol);
			    	    evM_RotateFunc[Setups[setup].RotateCode] (row, col, 
						Setups[setup].DRow, Setups[setup].DCol);
				    VMB.AddFail (rsite, 0, row, col);
				}
			    }
			    else {
				for (unsigned32 zz = from; zz <= to; zz++) {
				    unsigned32 row = ref;
				    unsigned32 col = zz;
			    	    evM_FlipFunc[Setups[setup].FlipCode] (row, col, 
						Setups[setup].SRow, Setups[setup].SCol);
			    	    evM_RotateFunc[Setups[setup].RotateCode] (row, col, 
						Setups[setup].DRow, Setups[setup].DCol);
				    VMB.AddFail (rsite, 0, row, col);
				}
			    }
			}
			SMBM -> SetViewMode (SaveView);
		    }
		}
		VMB.ProcessFails ();
		GenBitMap (VMB);
	    }
	}
	else
	    return FALSE;
    }
    return TRUE;
}

struct evM_PointSet {
    unsigned32 TRow;
    unsigned32 LCol;
    unsigned32 BRow;
    unsigned32 RCol;

    void Set (EVM_Coord tl, EVM_Coord br, EV_BitMapFlipRule);
    void Set (EVM_Coord tl, evM_PointSet &src, EV_BitMapRotateRule);
    void Min (unsigned32 &row, unsigned32 &col);
    void Max (unsigned32 &row, unsigned32 &col);
    int CalcOrientation ();
};

void evM_PointSet::
Set (EVM_Coord tl, EVM_Coord br, EV_BitMapFlipRule rule)
{
    switch (rule) {
        case EVM_FlipHorizontal:
    	    TRow = tl.GetRow ();
    	    LCol = br.GetCol ();
    	    BRow = br.GetRow ();
    	    RCol = tl.GetCol ();
	    break;
        case EVM_FlipVertical:
    	    TRow = br.GetRow ();
    	    LCol = tl.GetCol ();
    	    BRow = tl.GetRow ();
    	    RCol = br.GetCol ();
	    break;
        case EVM_FullFlip:
    	    TRow = br.GetRow ();
    	    LCol = br.GetCol ();
    	    BRow = tl.GetRow ();
    	    RCol = tl.GetCol ();
	    break;
        case EVM_NoFlipping:
        case EVM_MaxFlipRule:
	default:
    	    TRow = tl.GetRow ();
    	    LCol = tl.GetCol ();
    	    BRow = br.GetRow ();
    	    RCol = br.GetCol ();
	    break;
    }
}

void evM_PointSet::
Set (EVM_Coord tl, evM_PointSet &src, EV_BitMapRotateRule rule)
{
    unsigned32 rspan = (src.BRow > src.TRow) ? src.BRow - src.TRow : src.TRow - src.BRow;
    unsigned32 cspan = (src.RCol > src.LCol) ? src.RCol - src.LCol : src.LCol - src.RCol;
    switch (rule) {
        case EVM_Rotate90:		/* origin at top right corner */
    	    TRow = tl.GetRow ();
    	    LCol = tl.GetCol () + rspan;
    	    BRow = tl.GetRow () + cspan;
    	    RCol = tl.GetCol ();
	    break;
        case EVM_Rotate180:		/* origin at bottom right corner */
    	    TRow = tl.GetRow () + rspan;
    	    LCol = tl.GetCol () + cspan;
    	    BRow = tl.GetRow ();
    	    RCol = tl.GetCol ();
	    break;
        case EVM_Rotate270:		/* origin at bottom left corner */
    	    TRow = tl.GetRow () + cspan;
    	    LCol = tl.GetCol ();
    	    BRow = tl.GetRow ();
    	    RCol = tl.GetCol () + rspan;
	    break;
        case EVM_MaxRotateRule:
        case EVM_NoRotation:
	default:
    	    TRow = tl.GetRow ();
    	    LCol = tl.GetCol ();
    	    BRow = tl.GetRow () + rspan;
    	    RCol = tl.GetCol () + cspan;
	    break;
    }
}

void evM_PointSet::
Min (unsigned32 &row, unsigned32 &col)
{
    if (TRow < row) row = TRow;
    if (LCol < col) col = LCol;
    if (BRow < row) row = BRow;
    if (RCol < col) col = RCol;
}

void evM_PointSet::
Max (unsigned32 &row, unsigned32 &col)
{
    if (TRow >= row) row = TRow + 1;
    if (LCol >= col) col = LCol + 1;
    if (BRow >= row) row = BRow + 1;
    if (RCol >= col) col = RCol + 1;
}

int evM_PointSet::
CalcOrientation ()
{
    int ret = 0;
    if (LCol > RCol)
	ret = 1;
    if (TRow > BRow) {
	if (ret > 0)
	   ret = 2;
	else
	   ret = 3;
    }
    return ret;
}

boolean EV_BitMapContainer::
ExecPrep__vtl ()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    if (StatusWord & (EVM_IsGlobal | EVM_GlobalDirty) == (EVM_IsGlobal | EVM_GlobalDirty)) {
				/* Calculate the size of bitmap and stuff it */
	int num_coords = GlobalCoords.LargestDefined () + 1;
	GlobalData.Zap ();
	GlobalData.PreSize ((num_coords * evM_GlobalBMSetupSize) + EVM_ArrayStart);
	int32 *Arr = GlobalData.GetArray ();
	tr_assert (Arr != NULL);
	evM_GlobalBMSetup *Setups = (evM_GlobalBMSetup *) &Arr[EVM_ArrayStart];

	unsigned32 min_row = 0, min_col = 0;
	unsigned32 max_row = NumRows, max_col = NumCols;
	int cnt = 0;
	evM_PointSet dest, src;
	for (int ii = 0; ii < num_coords; ii++) {
	    EVM_GlobalCoords *def = (EVM_GlobalCoords *)GlobalCoords[ii].dref ();
	    if ((def != NULL) && def -> Complete ()) {
		src.Set (def -> GetSourceTopLeft (), def -> GetSourceBotRight (), def -> GetFlipRule ());
		dest.Set (def -> GetDestTopLeft (), src, def -> GetRotateRule ());
		dest.Min (min_row, min_col);
		dest.Max (max_row, max_col);
					/* Generate setups information */
		Setups[cnt].CoordIndex = ii;
		Setups[cnt].SRow = src.TRow;
		Setups[cnt].SCol = src.LCol;
		Setups[cnt].FlipCode = src.CalcOrientation ();
		Setups[cnt].DRow = dest.TRow;
		Setups[cnt].DCol = dest.LCol;
		Setups[cnt].ORow = dest.BRow;
		Setups[cnt].OCol = dest.RCol;
		Setups[cnt].RotateCode = dest.CalcOrientation ();
		cnt++;
	    }
	}
	GlobalData[EVM_NumberRows] = evM_GetEncodedValue (max_row);
	GlobalData[EVM_NumberCols] = evM_GetEncodedValue (max_col);
	GlobalData[EVM_NumberSetups] = 0;
	if ((min_row < max_row) && (min_col < max_col)) {
	    GlobalData[EVM_NumberSetups] = cnt;
	    int nsites = 0;
	    ev_SiteIterator Iter (EV_CURTP -> GetLoadedSites ());
	    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
		EV_MemoryBitMap *MBM = (*this)[site - 1];		
		tr_assert (MBM != NULL);
		MBM -> ConfigGlobalBitMap (max_row, max_col);
		if (site > nsites)
		   nsites = site;
	    }
	    GlobalData[EVM_NumberSites] = nsites;
	    ResetStat (EVM_GlobalDirty);
	}
	else
	    return FALSE;
    }
    return TRUE;
}

#endif			/* #if defined(PHASE_EXEC_LIB) */

int EV_BitMapContainer::
NumGlobalRecords () const
{
    if (IsGlobalBitMap ())
	return GlobalData[EVM_NumberSetups];
    return 0;
}

EVM_Coord EV_BitMapContainer::
GetGlobalTopLeft (int which) const
{
    EVM_Coord ret;
    if (IsGlobalBitMap ()) {
	int nrecs = GlobalData[EVM_NumberSetups];
	if ((which >= 0) && (which < nrecs)) {
	    int32 *Arr = GlobalData.GetArray ();
	    tr_assert (Arr != NULL);
	    evM_GlobalBMSetup *Setups = (evM_GlobalBMSetup *) &Arr[EVM_ArrayStart];
	    ret.SetRow ((Setups[which].DRow > Setups[which].ORow) ? Setups[which].ORow : Setups[which].DRow);
	    ret.SetCol ((Setups[which].DCol > Setups[which].OCol) ? Setups[which].OCol : Setups[which].DCol);
	}
    }
    return ret;
}

EVM_Coord EV_BitMapContainer::
GetGlobalBotRight (int which) const
{
    EVM_Coord ret;
    if (IsGlobalBitMap ()) {
	int nrecs = GlobalData[EVM_NumberSetups];
	if ((which >= 0) && (which < nrecs)) {
	    int32 *Arr = GlobalData.GetArray ();
	    tr_assert (Arr != NULL);
	    evM_GlobalBMSetup *Setups = (evM_GlobalBMSetup *) &Arr[EVM_ArrayStart];
	    ret.SetRow ((Setups[which].DRow > Setups[which].ORow) ? Setups[which].DRow : Setups[which].ORow);
	    ret.SetCol ((Setups[which].DCol > Setups[which].OCol) ? Setups[which].DCol : Setups[which].OCol);
	}
    }
    return ret;
}

void EV_BitMapContainer::
GenBitMap (const ev_VMBitMap &BM)
{
    int nsites=0, numd=0, numx=0, numz = 0, numy = 0;
    BM.GetConfig (nsites, numd, numx, numy, numz);
    numx = 1 << numx;
    numy = 1 << numy;
    UpdateNumFails (0);
    const EV_MemoryDescriptor *mdesc = BM.GetDescriptor ();
    boolean HasChanged = FALSE;
    for (int site = 0; site < nsites; site++) {
	ev_MemCacheSite *SiteData = BM.GetSiteData (site);
	if (SiteData != NULL) {
	    EV_MemoryBitMap  *bitmap = (EV_MemoryBitMap *)MemBitMapPtrs[site].dref ();
	    if (bitmap == NULL) {
		bitmap = new(BASE_SYMBOL_SHMINFO) EV_MemoryBitMap ();
		MemBitMapPtrs[site] = *bitmap;
	    }
	    if (mdesc != NULL)
		bitmap -> MemoryDescriptor (mdesc);
	    EV_MemoryBitMapHeader &Hdr = bitmap -> Header ();
	    Hdr.SetMemoryInfo (numx - 1, numy - 1, numd, numz - 1);
	    int serial = EV_CURTP -> GetCurSerial (site + 1);
	    int xord = EV_CURTP -> GetWaferXCoord (site + 1);
	    int yord = EV_CURTP -> GetWaferYCoord (site + 1);
	    int waferid = evGetWaferId ();
	    Hdr.SetWaferInfo (waferid, serial, xord, yord);
	    bitmap -> GenBitMap (*SiteData);
	    UpdateNumFails (SiteData -> NumberFails (), site + 1);
	    HasChanged = TRUE;
	}
    }
    IncTransactionCount ();
    if (HasChanged)
	Notify (EV_CHANGE);
}

/* ***************************************************************************** */

static int evBitMapName (char *buff, const EV_BitMapContainer *bitmap, int)
{
    if (bitmap != NULL) {
	const char *name = bitmap -> GetFullName ();
	if (name != NULL) {
    	    strcpy (buff, name);
    	    return strlen (name);
	}
    }
    return 0;
}
 
static int evMemDescriptor (char *buff, const EV_BitMapContainer *bitmap, int)
{
    if (bitmap != NULL) {
	const EV_MemoryDescriptor *mdesc = bitmap -> GetDescriptor ();
	const char *name = (mdesc != NULL) ? mdesc -> GetFullName () : NULL;
	if (name != NULL) {
    	    strcpy (buff, name);
    	    return strlen (name);
	}
    }
    return 0;
}
 
static int evSerialNumber (char *buff, const EV_BitMapContainer *, int site)
{
    int32 sn = EV_CURTP -> GetCurSerial (site);
    if (sn >= 0) {
    	char snbuff[32];
    	sprintf (snbuff, "%d", sn);
	strcpy (buff, snbuff);
    	return strlen (snbuff);
    }
    return 0;
}
 
static int evProgramName (char *buff, const EV_BitMapContainer *, int)
{
    const char *name = EV_CURTP -> GetProgName ();
    if (name != NULL) {
    	strcpy (buff, name);
    	return strlen (name);
    }
    return 0;
}
 
static int evWaferID (char *buff, const EV_BitMapContainer *, int)
{
    const char *name = EV_CURTP -> GetWaferId ();
    if (name != NULL) {
    	strcpy (buff, name);
    	return strlen (name);
    }
    return 0;
}
 
static int evWaferX (char *buff, const EV_BitMapContainer *, int site)
{
    int Xcoord = EV_CURTP -> GetWaferXCoord (site);
    if (Xcoord >= 0) {
    	char xbuff[32];
    	sprintf (xbuff, "%d", Xcoord);
	strcpy (buff, xbuff);
    	return strlen (xbuff);
    }
    return 0;
}

static int evWaferY (char *buff, const EV_BitMapContainer *, int site)
{
    int Ycoord = EV_CURTP -> GetWaferYCoord (site);
    if (Ycoord >= 0) {
    	char ybuff[32];
    	sprintf (ybuff, "%d", Ycoord);
	strcpy (buff, ybuff);
    	return strlen (ybuff);
    }
    return 0;
}

static int evLotNumber (char *buff, const EV_BitMapContainer *, int)
{
    const char *name = EV_CURTP -> GetLotId ();
    if (name != NULL) {
    	strcpy (buff, name);
    	return strlen (name);
    }
    return 0;
}

static struct {
    const char *Tok;
    size_t Len;
    int (*func)(char *, const EV_BitMapContainer *, int);
} SubTokens[] = {
    { "#BMN#",  strlen ("#BMN#"),       evBitMapName },
    { "#MDN#",  strlen ("#MDN#"),       evMemDescriptor },
    { "#SN#",   strlen ("#SN#"),        evSerialNumber },
    { "#TPN#",  strlen ("#TPN#"),       evProgramName },
    { "#WID#",  strlen ("#WID#"),       evWaferID },
    { "#WX#",   strlen ("#WX#"),        evWaferX },
    { "#WY#",   strlen ("#WY#"),        evWaferY },
    { "#LID#",  strlen ("#LID#"),       evLotNumber }
};

/* ***************************************************************************** */
/* ev_BitMapDataInfo class */

ev_BitMapDataInfo::
ev_BitMapDataInfo() : NumD(0), NumZ(0), NumB(0)
{
}

ev_BitMapDataInfo::
ev_BitMapDataInfo(const ev_BitMapDataInfo &other) : NumD(other.NumD), NumZ(other.NumZ), NumB(other.NumB)
{
}

ev_BitMapDataInfo::
~ev_BitMapDataInfo()
{
}

ev_BitMapDataInfo &ev_BitMapDataInfo::
operator = (const ev_BitMapDataInfo &other)
{
    NumD = other.NumD;
    NumZ = other.NumZ;
    NumB = other.NumB;
    return *this;
}

void ev_BitMapDataInfo::
Zap()
{
    NumD = 0;
    NumZ = 0;
    NumB = 0;
}

void ev_BitMapDataInfo::
Config(int numd, int numz)
{
    NumD = (numd > 0) ? numd : 0;
    NumZ = (numz > 0) ? (1 << numz) : 0;
    NumB = 0;
    if ((NumD > 0) && (NumZ > 0))
	NumB = NumD * NumZ;
    else if (NumD > 0)
	NumB = NumD;
    else if (NumZ > 0)
	NumB = NumZ;
}

int32 ev_BitMapDataInfo::
GetBitNumber(int data_bit, int z_addr) const
{
    if (NumB > 0) {
	if ((NumD > 0) && (NumZ > 0)) {
	    if ((data_bit >= 0) && (data_bit < NumD) && (z_addr >= 0) && (z_addr < NumZ))
	    	return (z_addr * NumD) + data_bit;
	}
	else if (NumD > 0) {
	    if ((data_bit >= 0) && (data_bit < NumD))
		return data_bit;
	}
  	else if (NumZ > 0) {
	    if ((z_addr >= 0) && (z_addr < NumZ))
		return z_addr;
	}
    }
    return 0;
}

int32 ev_BitMapDataInfo::
GetNumBits() const
{
    return NumB;
}

int32 ev_BitMapDataInfo::
GetZAddr(int index) const
{
    if ((index >= 0) && (index < NumB)) {
    	if ((NumD > 0) && (NumZ > 0))
	    return index / NumD;
	else if (NumZ > 0)
	    return index;
    }
    return -1;
}

const char *ev_BitMapDataInfo::
GetLabel(int index) const
{
    if ((index >= 0) && (index < NumB)) {
	char buff[64];
	buff[0] = '\0';
    	if ((NumD > 0) && (NumZ > 0))
	    sprintf(buff, "IO %d Z%d", index % NumD, index / NumD);
	else if (NumD > 0)
	    sprintf(buff, "IO %d", index);
	else if (NumZ > 0)
	    sprintf(buff, "Z%d", index);
	return EV_Buffer::Submit(buff);
    }
    return "";
}

int32 ev_BitMapDataInfo::
GetIo(int index) const
{
    if ((index >= 0) && (index < NumB)) 
    {
    	if ((NumD > 0) && (NumZ > 0))
            return index % NumD;
        else if (NumD > 0)
            return index;
        else if (NumZ > 0)
    	    return 0;
    }
    return -1;
}
/* ***************************************************************************** */
/* ***************************************************************************** */

struct ev_ZoomLookupT {
    int ZoomLevel;
    int Density;
    int Shift;
    int BitsPer;
    int Amulti;
    int DMask;
};

struct ev_ZoomLookupT ev_ZoomLookup[] = {
    {	0,	1,		0,	1,	1,	0x1 },
    {	1,	4,		1,	3,	2,	0x7 },
    {	2,	16,		2,	5,	4,	0x1F },
    {	3,	64,		3,	7,	8,	0x7F },
    {	4,	256,		4,	9,	16,	0x1FF },
    {	5,	1024,		5,	11,	32,	0x7FF },
    {	6,	4096,		6,	13,	64,	0x1FFF },
    {	7,	16384,		7,	15,	128,	0x7FFF },
    {	8,	65536,		8,	17,	256,	0x1FFFF },
    {	9,	262144,		9,	19,	512,	0x7FFFF },
    {	10,	1048576,	10,	21,	1024,	0x1FFFFF },
    {	11,	4194304,	11,	23,	2048,	0x7FFFFF },
    {	12,	16777216,	12,	25,	4096,	0x1FFFFFF },
    {	13,	67108864,	13,	27,	8192,	0x7FFFFFF },
    {	14,	268435456,	14,	29,	16384,	0x1FFFFFFF },
    {	15,	1073741824,	15,	31,	32768,	0x7FFFFFFF }
};

#define EV_ZOOM_SIZE	(sizeof (ev_ZoomLookup) / sizeof (ev_ZoomLookupT))

static int ev_GetDensity (int zoom)
{
    if ((zoom >= 0) && (zoom < EV_ZOOM_SIZE))
	return ev_ZoomLookup[zoom].Density;
    return ev_ZoomLookup[0].Density;
}

static int ev_GetShift (int zoom)
{
    if ((zoom >= 0) && (zoom < EV_ZOOM_SIZE))
	return ev_ZoomLookup[zoom].Shift;
    return ev_ZoomLookup[0].Shift;
}

static int ev_GetDMask (int zoom)
{
    if ((zoom >= 0) && (zoom < EV_ZOOM_SIZE))
	return ev_ZoomLookup[zoom].DMask;
    return ev_ZoomLookup[0].DMask;
}

static int ev_GetBitsPer (int zoom)
{
    if ((zoom >= 0) && (zoom < EV_ZOOM_SIZE))
	return ev_ZoomLookup[zoom].BitsPer;
    return ev_ZoomLookup[0].BitsPer;
}

static int ev_GetAMultiplier (int zoom)
{
    if ((zoom >= 0) && (zoom < EV_ZOOM_SIZE))
	return ev_ZoomLookup[zoom].Amulti;
    return ev_ZoomLookup[0].Amulti;
}

static int ev_FindZoom (int density)
{
    for (int ii = 0; ii < EV_ZOOM_SIZE; ii++)
	if (density <= ev_ZoomLookup[ii].Density)
	    return ev_ZoomLookup[ii].ZoomLevel;
    return ev_ZoomLookup[EV_ZOOM_SIZE - 1].ZoomLevel;
}

/* ***************************************************************************** */
/* ev_BitMapDataCache */
/* ***************************************************************************** */

ev_BitMapDataCache::
ev_BitMapDataCache () : Density (0), Shift (0), DMask (0), BitsPerCell (1), NumRows (0), NumCols (0),
			PassRow (NULL), Rows (NULL), AllocFlags (NULL), CellsPerWord (1),
			WordsPerRow (0), MaxNumFails (0)
{
}

ev_BitMapDataCache::
ev_BitMapDataCache (const ev_BitMapDataCache & other) :
			Density (0), Shift (0), DMask (0), BitsPerCell (1), NumRows (0), NumCols (0),
			PassRow (NULL), Rows (NULL), AllocFlags (NULL), CellsPerWord (1),
			WordsPerRow (0), MaxNumFails (0)
{
   *this = other;
}

ev_BitMapDataCache::
~ev_BitMapDataCache ()
{
   Zap ();
}

#define BITS_PER_WORD	(sizeof (unsigned32) * 8)

void ev_BitMapDataCache::
GenPassRow ()
{
    int SaveNumRows = NumRows;
    int SaveNumCols = NumCols;
    Zap ();
    NumRows = SaveNumRows;
    NumCols = SaveNumCols;
    CellsPerWord = 1;
    WordsPerRow = 0;
    if (NumCols > 0) {
   	CellsPerWord = BITS_PER_WORD / BitsPerCell;
	WordsPerRow = (NumCols + (CellsPerWord - 1)) / CellsPerWord;
	PassRow = new unsigned32[WordsPerRow];
	tr_assert (PassRow != NULL);
	memset (PassRow, char (0), WordsPerRow * sizeof (unsigned32));
    }
    if (NumRows > 0) {
	int num_flags = (NumRows + 31) / 32;
	AllocFlags = new unsigned32[num_flags];
	tr_assert (AllocFlags != NULL);
	memset (AllocFlags, char (0), sizeof (unsigned32) * num_flags);

	Rows = new unsigned32 *[NumRows];
	tr_assert (Rows != NULL);
	for (int ii = 0; ii < NumRows; ii++)
	    Rows[ii] = PassRow;
    }
}

ev_BitMapDataCache &ev_BitMapDataCache::
operator = (const ev_BitMapDataCache &other)
{
    if (this==&other) return *this;
    Density = other.Density;
    Shift = other.Shift;
    DMask = other.DMask;
    BitsPerCell = other.BitsPerCell;
    NumRows = other.NumRows;
    NumCols = other.NumCols;
    GenPassRow ();
    if ((other.AllocFlags != NULL) && (other.Rows != NULL)) {
	for (int ii = 0; ii < other.NumRows; ii++) {
	    if (other.AllocFlags[ii >> 5] & (1 << (ii & 0x1F))) {
		Rows[ii] = new unsigned32[WordsPerRow];
		tr_assert (Rows[ii] != NULL);
		memcpy (Rows[ii], other.Rows[ii], WordsPerRow * sizeof (unsigned32));
		AllocFlags[ii >> 5] |= (1 << (ii & 0x1F));
	    }
	}
    }
    MaxNumFails = other.MaxNumFails;
    return *this;
}

void ev_BitMapDataCache::
SetDensity (int density)
{
    if (density != Density) {
	Zap ();
	Density = density;
	int zoom = ev_FindZoom (density);
	Shift = ev_GetShift (zoom);
	BitsPerCell = ev_GetBitsPer (zoom);
	DMask = ev_GetDMask (zoom);
    }
}

void ev_BitMapDataCache::
SetDensity (int density, int num_bm)
{
    int real_dens = density * num_bm;
    if (real_dens != Density) {
	Zap ();
	Density = real_dens;
	int zoom = ev_FindZoom (density);
	int real_zoom = ev_FindZoom (real_dens);
	Shift = ev_GetShift (zoom);
	BitsPerCell = ev_GetBitsPer (real_zoom);
	DMask = ev_GetDMask (real_zoom);
    }
}

int ev_BitMapDataCache::
GetDensity () const
{
    return Density;
}

void ev_BitMapDataCache::
SetRowSize (int num)
{
    if (num != NumRows) {
	NumRows = num;
	GenPassRow ();
    }
}

int ev_BitMapDataCache::
GetRowSize () const
{
    return NumRows;
}

int ev_BitMapDataCache::
GetFullRowSize () const
{
    return NumRows << Shift;
}

void ev_BitMapDataCache::
SetColSize (int num)
{
    if (num != NumCols) {
	NumCols = num;
	GenPassRow ();
    }
}

int ev_BitMapDataCache::
GetColSize () const
{
    return NumCols;
}

int ev_BitMapDataCache::
GetFullColSize () const
{
    return NumCols << Shift;
}

void ev_BitMapDataCache::
ReadyCache (int zoom, int row_size, int col_size)
{
    Zap ();
    if (zoom >= 0) {
	SetDensity (ev_GetDensity (zoom));
	SetRowSize (row_size);
	SetColSize (col_size);
    }
}

void ev_BitMapDataCache::
ReadyCache (int zoom, int density, int row_size, int col_size)
{
    Zap ();
    if ((zoom >= 0) && (density > 0)) {
	SetDensity (ev_GetDensity (zoom), density);
	SetRowSize (row_size);
	SetColSize (col_size);
    }
}

void ev_BitMapDataCache::
MakeLocal (unsigned32 x_addr)
{
    tr_assert (x_addr < NumRows);
    if ((AllocFlags[x_addr >> 5] & (1 << (x_addr & 0x1F))) == 0) {
	Rows[x_addr] = new unsigned32[WordsPerRow];
	tr_assert (Rows[x_addr] != NULL);
	memset (Rows[x_addr], char (0), WordsPerRow * sizeof (unsigned32));
	AllocFlags[x_addr >> 5] |= (1 << (x_addr & 0x1F));
    }
}

void ev_BitMapDataCache::
SetSparseFail (const EV_SparseFail &SF)
{
    unsigned32 XA = SF.GetXAddr ();
    unsigned32 YA = SF.GetYAddr ();
    if ((XA < NumRows) && (YA < NumCols)) {
	MakeLocal (XA);
	Rows[XA][YA >> 5] |= (1 << (YA & 0x1F));
    }
}

void ev_BitMapDataCache::
AddSparseFail (const EV_SparseFail &SF)
{
    unsigned32 XA = SF.GetXAddr ();
    unsigned32 YA = SF.GetYAddr ();
    if ((XA < NumRows) && (YA < NumCols)) {
	MakeLocal (XA);
	IncFail (XA, YA);
    }
}

void ev_BitMapDataCache::
SetRowColFail (const EV_RowColFail &SF)
{
    if (SF.GetStatusA () == EV_XAddress) {		/* X stuck fail */
	unsigned32 XA = SF.GetAAddr ();
	if (XA < NumRows) {
	    MakeLocal (XA);
	    unsigned32 YF = SF.GetBAddrFrom ();
	    unsigned32 YT = SF.GetBAddrTo ();
	    if ((YF < NumCols) && (YT < NumCols)) {
	    	unsigned32 *Data = Rows[XA];
		for (unsigned32 ii = YF; ii <= YT; ii++)
		    Data[ii >> 5] |= (1 << (ii & 0x1F));
	    }
	}
    }
    else {						/* Y stuck fail */
	unsigned32 YA = SF.GetAAddr ();
	if (YA < NumCols) {
	    unsigned32 XF = SF.GetBAddrFrom ();
	    unsigned32 XT = SF.GetBAddrTo ();
	    if ((XF < NumRows) && (XT < NumRows)) {
		int YInd = YA >> 5;
		unsigned32 YBit = (1 << (YA & 0x1F));
		for (unsigned32 ii = XF; ii <= XT; ii++) {
	    	    MakeLocal (ii);
		    Rows[ii][YInd] |= YBit;
		}
	    }
	}
    }
}

void ev_BitMapDataCache::
AddRowColFail (const EV_RowColFail &SF)
{
    if (SF.GetStatusA () == EV_XAddress) {		/* X stuck fail */
	unsigned32 XA = SF.GetAAddr ();
	if (XA < NumRows) {
	    MakeLocal (XA);
	    unsigned32 YF = SF.GetBAddrFrom ();
	    unsigned32 YT = SF.GetBAddrTo ();
	    if ((YF < NumCols) && (YT < NumCols)) {
	    	unsigned32 *Data = Rows[XA];
		for (unsigned32 ii = YF; ii <= YT; ii++)
		    IncFail (XA, ii);
	    }
	}
    }
    else {						/* Y stuck fail */
	unsigned32 YA = SF.GetAAddr ();
	if (YA < NumCols) {
	    unsigned32 XF = SF.GetBAddrFrom ();
	    unsigned32 XT = SF.GetBAddrTo ();
	    if ((XF < NumRows) && (XT < NumRows)) {
		int YInd = YA >> 5;
		unsigned32 YBit = (1 << (YA & 0x1F));
		for (unsigned32 ii = XF; ii <= XT; ii++) {
	    	    MakeLocal (ii);
		    IncFail (ii, YA);
		}
	    }
	}
    }
}

void ev_BitMapDataCache::
BuildDataCache (int zoom, const ev_BitMapDataCache &One)
{
    if (zoom >= 0) {
	SetDensity (ev_GetDensity (zoom), One.GetDensity ());
	int one_rows = One.GetRowSize ();
	int one_cols = One.GetColSize ();
	int row_size = one_rows >> Shift;
	if (row_size < 1)
	    row_size = 1;
	int col_size = one_cols >> Shift;
	if (col_size < 1)
	    col_size = 1;
	if ((row_size > 0) && (col_size > 0)) {
	    boolean IsComposite = (One.GetDensity () > 1) ? TRUE : FALSE;
	    SetRowSize (row_size);
	    SetColSize (col_size);
	    for (int row = 0; row < one_rows; row++) {
		if (One.Rows[row] != One.PassRow) {
		    if (IsComposite) {
		    	for (int col = 0; col < one_cols; col++) {
			    int nfails = One.NumFails (row, col);
			    if (nfails > 0)
				AddFails (row, col, nfails);
			}
		    }
		    else {
		    	unsigned32 *Data = One.Rows[row];
		    	for (int col = 0; col < one_cols; col++) {
			    if (Data[col >> 5] & (1 << (col & 0x1F)))
			    	IncFail (row, col);
			}
		    }
		}
	    }
	}
    }
}

int ev_BitMapDataCache::
NumFails (int row, int col) const
{
    if ((row < 0) || (row >= NumRows))
	return EVm_NOT_PART_OF_MEMORY;
    if ((col < 0) || (col >= NumCols))
	return EVm_NOT_PART_OF_MEMORY;
    int fails = (Rows[row][col / CellsPerWord] >> ((col % CellsPerWord) * BitsPerCell)) & DMask;
    return fails;
}

void ev_BitMapDataCache::
AddFails (int row, int col, int nfails)
{
    if (nfails < 1)
	return;

    int erow = row >> Shift;
    int ecol = col >> Shift;
    tr_assert (erow < NumRows);
    tr_assert (ecol < NumCols);
    MakeLocal (erow);
    int index = ecol / CellsPerWord;
    unsigned32 data = Rows[erow][index];
    int dshift = (ecol % CellsPerWord) * BitsPerCell;
    int fails = ((data >> dshift) & DMask) + nfails;
    if (fails > MaxNumFails)
	MaxNumFails = fails;
    data = (data & ~(DMask << dshift)) | (fails << dshift);
    Rows[erow][index] = data;
}

unsigned32 ev_BitMapDataCache::
GetMaxNumFails () const
{
    return MaxNumFails;
}

void ev_BitMapDataCache::
IncFail (int row, int col)
{
    int erow = row >> Shift;
    int ecol = col >> Shift;
    tr_assert (erow < NumRows);
    tr_assert (ecol < NumCols);
    MakeLocal (erow);
    int index = ecol / CellsPerWord;
    unsigned32 data = Rows[erow][index];
    int dshift = (ecol % CellsPerWord) * BitsPerCell;
    int fails = ((data >> dshift) & DMask) + 1;
    if (fails > MaxNumFails)
	MaxNumFails = fails;
    data = (data & ~(DMask << dshift)) | (fails << dshift);
    Rows[erow][index] = data;
}

void ev_BitMapDataCache::
Zap ()
{
    if (PassRow != NULL) {
	delete PassRow;
	PassRow = NULL;
    }
    if (Rows != NULL) {
	tr_assert (AllocFlags != NULL);
	for (int ii = 0; ii < NumRows; ii++) {
	    if (AllocFlags[ii >> 5] & (1 << (ii & 0x1F)))
		delete Rows[ii];	
	    Rows[ii] = NULL;
	}
	delete[] Rows;
	Rows = NULL;
    }
    if (AllocFlags != NULL) {
	delete[] AllocFlags;
	AllocFlags = NULL;
    }
    NumRows = NumCols = 0;
    MaxNumFails = 0;
}

/* ***************************************************************************** */
/* ev_BitMapLevelCache */
/* ***************************************************************************** */

ev_BitMapLevelCache::
ev_BitMapLevelCache () : ZoomLevel (0), NumData (0), Cache (NULL), DataInfo()
{
}

ev_BitMapLevelCache::
ev_BitMapLevelCache (const ev_BitMapLevelCache &other) : ZoomLevel (0),
			NumData (0), Cache (NULL), DataInfo()
{
    *this = other;
}

ev_BitMapLevelCache::
~ev_BitMapLevelCache ()
{
    Zap ();
}

ev_BitMapLevelCache &ev_BitMapLevelCache::
operator = (const ev_BitMapLevelCache &other)
{
    Zap ();
    ZoomLevel = other.ZoomLevel;
    DataInfo = other.DataInfo;
    NumData = other.NumData;
    if (NumData > 0) {
    	Cache = new ev_BitMapDataCache *[NumData];
    	for (int ii = 0; ii < NumData; ii++) {
	    if (other.Cache[ii] != NULL)
	        Cache[ii] = new ev_BitMapDataCache (*other.Cache[ii]);
	    else
		Cache[ii] = NULL;
	
	}
    }
    return *this;
}

void ev_BitMapLevelCache::
BuildDataCache (int zoomlevel, const ev_BitMapLevelCache &one)
{
    Zap ();
    ZoomLevel = zoomlevel;
    DataInfo = one.DataInfo;
    NumData = one.NumData;
    if (NumData > 0) {
    	Cache = new ev_BitMapDataCache *[NumData];
    	for (int ii = 0; ii < NumData; ii++) {
	    if (one.Cache[ii] != NULL) {
	        Cache[ii] = new ev_BitMapDataCache ();
		Cache[ii] -> BuildDataCache (ZoomLevel, *one.Cache[ii]);
	    }
	    else
		Cache[ii] = NULL;
	}
    }
}

int ev_BitMapLevelCache::
BuildDataCache (EV_BitMapViewType View, const EV_BitMapContainer **BMs, int num_bitmaps)
{
    Zap ();
    int ret = 0;
    if ((BMs != NULL) && (num_bitmaps > 0)) {
    	const EV_MemoryBitMap *bitmap = BMs[0] -> GetBitMap (EV_CURTP -> GetDisplayableSite () - 1);
    	if (bitmap != NULL) {
	    const evM_AddressPack &BMPack = bitmap -> GetPackInfo ();
	    int32 Xmax = 0, Ymax = 0, Znum = 0, Dnum = 0;
	    if (View == EVM_Logical) {
	    	Xmax = BMPack.GetXYZD ().GetNumX ();
	    	Ymax = BMPack.GetXYZD ().GetNumY ();
	    	Znum = BMPack.GetXYZD ().GetNumZ ();
	    	Dnum = 1 << BMPack.GetXYZD ().GetNumD ();
	    }
	    else {
	    	Xmax = BMPack.GetRowCol ().GetNumR ();
	    	Ymax = BMPack.GetRowCol ().GetNumC ();
	    	Dnum = 1;
	    }
            if ((Xmax >= 0) && (Ymax >= 0) && (Dnum > 0)) {
	    	Xmax = (1 << Xmax) - 1;
	    	Ymax = (1 << Ymax) - 1;
	    	ZoomLevel = 0;
		DataInfo.Config(Dnum, Znum);
	    	NumData = DataInfo.GetNumBits();
	    	Cache = new ev_BitMapDataCache *[NumData];
	    	memset (Cache, char (NULL), NumData * sizeof (ev_BitMapDataCache *));
	    	int ii = 0; 
	    	for ( ii = 0; ii < NumData; ii++) {
		    Cache[ii] = new ev_BitMapDataCache ();
		    Cache[ii] -> ReadyCache (ZoomLevel, num_bitmaps, Xmax + 1, Ymax + 1);
	    	}
		for (int bmn = 0; bmn < num_bitmaps; bmn++) {
    		    bitmap = BMs[bmn] -> GetBitMap (EV_CURTP -> GetDisplayableSite () - 1);
		    if (bitmap != NULL) {
	    		EV_BitMapViewType SaveView = bitmap -> GetViewMode ();
	    		((EV_MemoryBitMap *) bitmap) -> SetViewMode (View);
	    		int NumRC = bitmap -> NumberOfRowColFails ();
	    		const EV_FlmyInfo *RFails = bitmap -> AllRowColFails ();
	    		if ((RFails != NULL) && (NumRC > 0)) {
			    for (ii = 0; ii < NumRC; ii++) {
		    	    	const EV_RowColFail &RC = RFails[ii].RowColFail;		    
				unsigned32 which = DataInfo.GetBitNumber(RC.GetData (), RC.GetZAddr ());
		    	    	if (which < NumData)
		        	    Cache[which] -> AddRowColFail (RC);
			    }
	    	    	}
	    	     	int NumSF = bitmap -> NumberOfSparseFails ();
	    		const EV_FlmyInfo *SFails = bitmap -> AllSparseFails ();
	    		if ((SFails != NULL) && (NumSF > 0)) {
			    for (ii = 0; ii < NumSF; ii++) {
		    		const EV_SparseFail &SF = SFails[ii].SparseFail;		    
				unsigned32 which = DataInfo.GetBitNumber(SF.GetData (), SF.GetZAddr ());
		    		if (which < NumData)
		        	    Cache[which] -> AddSparseFail (SF);
			    }
	    		}
	    		((EV_MemoryBitMap *) bitmap) -> SetViewMode (SaveView);
		    }
		}
	    	int max_bits = ((Ymax > Xmax) ? Ymax : Xmax) * num_bitmaps;
	    	ret = 1;
	    	for (int max = EV_ZOOM_SIZE - 1; max >= 0; max--) {
		    if (ev_GetAMultiplier (max) < max_bits) {
	    		ret = max + 1;
			break;
		    }
		}
	    }
	}
    }
    return ret;
}

int ev_BitMapLevelCache::
BuildDataCache (EV_BitMapViewType View, const EV_BitMapContainer &BM)
{
    Zap ();
    const EV_MemoryBitMap *bitmap = BM.GetBitMap (EV_CURTP -> GetDisplayableSite () - 1);
    int ret = 0;
    if (bitmap != NULL) {
	const evM_AddressPack &BMPack = bitmap -> GetPackInfo ();
	int32 Xmax  =0, Ymax = 0, Znum = 0, Dnum = 0;
	if (View == EVM_Logical) {
	    Xmax = BMPack.GetXYZD ().GetNumX ();
	    Ymax = BMPack.GetXYZD ().GetNumY ();
	    Znum = BMPack.GetXYZD ().GetNumZ ();
	    Dnum = 1 << BMPack.GetXYZD ().GetNumD ();
	}
	else {
	    Xmax = BMPack.GetRowCol ().GetNumR ();
	    Ymax = BMPack.GetRowCol ().GetNumC ();
	    Dnum = 1;
	}
	EV_BitMapViewType SaveView = bitmap -> GetViewMode ();
	((EV_MemoryBitMap *) bitmap) -> SetViewMode (View);
        if ((Xmax >= 0) && (Ymax >= 0) && (Dnum > 0)) {
	    Xmax = (1 << Xmax) - 1;
	    Ymax = (1 << Ymax) - 1;
	    ZoomLevel = 0;
	    DataInfo.Config(Dnum, Znum);
	    NumData = DataInfo.GetNumBits();
	    Cache = new ev_BitMapDataCache *[NumData];
	    memset (Cache, char (NULL), NumData * sizeof (ev_BitMapDataCache *));
	    int ii = 0; 
	    for ( ii = 0; ii < NumData; ii++) {
		Cache[ii] = new ev_BitMapDataCache ();
		Cache[ii] -> ReadyCache (ZoomLevel, Xmax + 1, Ymax + 1);
	    }
	    int NumRC = bitmap -> NumberOfRowColFails ();
	    const EV_FlmyInfo *RFails = bitmap -> AllRowColFails ();
	    if ((RFails != NULL) && (NumRC > 0)) {
		for (ii = 0; ii < NumRC; ii++) {
		    const EV_RowColFail &RC = RFails[ii].RowColFail;		    
		    unsigned32 which = DataInfo.GetBitNumber(RC.GetData (), RC.GetZAddr ());
		    if (which < NumData)
		        Cache[which] -> SetRowColFail (RC);
		}
	    }
	    int NumSF = bitmap -> NumberOfSparseFails ();
	    const EV_FlmyInfo *SFails = bitmap -> AllSparseFails ();
	    if ((SFails != NULL) && (NumSF > 0)) {
		for (ii = 0; ii < NumSF; ii++) {
		    const EV_SparseFail &SF = SFails[ii].SparseFail;		    
		    unsigned32 which = DataInfo.GetBitNumber(SF.GetData (), SF.GetZAddr ());
		    if (which < NumData)
		        Cache[which] -> SetSparseFail (SF);
		}
	    }
	    int max_bits = (Ymax > Xmax) ? Ymax : Xmax;
	    ret = 1;
	    for (int max = EV_ZOOM_SIZE - 1; max >= 0; max--) {
		if (ev_GetAMultiplier (max) < max_bits) {
		    ret = max + 1;
		    break;
		}
	    }
	}
	((EV_MemoryBitMap *) bitmap) -> SetViewMode (SaveView);
    }
    return ret;
}

int ev_BitMapLevelCache::
NumDataBits () const
{
    return NumData;
}

const char *ev_BitMapLevelCache::
GetLabel(int bit_number) const
{
    return DataInfo.GetLabel(bit_number);
}

int ev_BitMapLevelCache::
GetZAddr (int bit_number) const
{
    return DataInfo.GetZAddr(bit_number);
}

int ev_BitMapLevelCache::
GetIo (int bit_number) const
{
    return DataInfo.GetIo(bit_number);
}

ev_BitMapDataCache *ev_BitMapLevelCache::
GetDataCache (int data_bit)
{
    if ((data_bit >= 0) && (data_bit < NumData))
	return Cache[data_bit];
    return NULL;
}

unsigned32 ev_BitMapLevelCache::
GetMaxNumFails () const
{
    unsigned ret = 0;
    for (int ii = 0; ii < NumData; ii++) {
	if (Cache[ii] != NULL) {
	    unsigned nfail = Cache[ii] -> GetMaxNumFails ();
	    if (nfail > ret)
		ret = nfail;
	}
    }
    return ret;
}

void ev_BitMapLevelCache::
Zap ()
{
    for (int ii = 0; ii < NumData; ii++) {
	if (Cache[ii] != NULL) {
	    delete Cache[ii];
	    Cache[ii] = NULL;
	}
    }
    if (Cache != NULL) {
	delete[] Cache; 
	Cache = NULL;
    }
    NumData = 0;
    DataInfo.Zap();
}


inline int IsPhysical (int view)
{
    return (view == EVM_Physical ? TRUE : FALSE);
}

ev_BitMapCache::
ev_BitMapCache (EV_BitMapContainer *bitmap) : BitMaps (), ActiveCache (NULL), 
	ViewIndex (EVM_Logical), MemDesc (NULL), Site (0), BMTransactions ()
{
   for (int ii = EVM_Logical; ii <= EVM_Physical; ii++) {
	ZoomLevel[ii] = 0;
	NumCaches[ii] = 0;
	LevelCaches[ii] = NULL;
   }
   if (bitmap != NULL)
	SetBitMap (*bitmap);
}

ev_BitMapCache::
ev_BitMapCache (const EV_BitMapContainer **bitmaps, int nmaps) : BitMaps (), 
		ActiveCache (NULL), ViewIndex (EVM_Logical), MemDesc (NULL), Site (0), BMTransactions ()
{
   for (int ii = EVM_Logical; ii <= EVM_Physical; ii++) {
	ZoomLevel[ii] = 0;
	NumCaches[ii] = 0;
	LevelCaches[ii] = NULL;
   }
   if ((bitmaps != NULL) && (nmaps > 0))
	SetBitMap (bitmaps, nmaps);
}

ev_BitMapCache::
ev_BitMapCache (const ev_BitMapCache &other) : BitMaps (), ActiveCache (NULL), 
				ViewIndex (other.ViewIndex), MemDesc (NULL), Site (0), BMTransactions ()
{
   for (int ii = EVM_Logical; ii <= EVM_Physical; ii++) {
	ZoomLevel[ii] = 0;
	NumCaches[ii] = 0;
	LevelCaches[ii] = NULL;
   }
    int nother = other.NumBitMaps ();
    if (nother > 0) {
	const EV_BitMapContainer **bitmaps = (const EV_BitMapContainer **) other.BitMaps.GetArray ();
	if (bitmaps != NULL)
	    SetBitMap (bitmaps, nother);
    }
}
       
int ev_BitMapCache:: /* returns the zoom level for the current view 6-12-01 VG */
GetZoomLevel()
{
    return ZoomLevel[ViewIndex];
}

boolean ev_BitMapCache::
SetZoomLevel (int zoom)
{
    int new_zoom = zoom;
    if (new_zoom < 0)
	new_zoom = 0;
    if (new_zoom >= NumCaches[ViewIndex])
	new_zoom = NumCaches[ViewIndex] - 1;
    if ((new_zoom != ZoomLevel[ViewIndex]) && (NumCaches[ViewIndex] > 0)) {
	if (LevelCaches[ViewIndex][new_zoom] == NULL) {
	    tr_assert (LevelCaches[ViewIndex][0] != NULL);
	    LevelCaches[ViewIndex][new_zoom] = new ev_BitMapLevelCache ();
	    LevelCaches[ViewIndex][new_zoom] -> BuildDataCache (new_zoom, *LevelCaches[ViewIndex][0]);
	}
	ZoomLevel[ViewIndex] = new_zoom;
	ActiveCache = LevelCaches[ViewIndex][ZoomLevel[ViewIndex]];
	return TRUE;
    }
    return FALSE;
}

boolean ev_BitMapCache::
IncZoomLevel ()
{
    return SetZoomLevel (ZoomLevel[ViewIndex] + 1);
}

boolean ev_BitMapCache::
DecZoomLevel ()
{
    return SetZoomLevel (ZoomLevel[ViewIndex] - 1);
}

int ev_BitMapCache::
NumDataBits () const
{
   if (ActiveCache != NULL)
	return ActiveCache -> NumDataBits ();
   return 0;
}

const char *ev_BitMapCache::
GetLabel(int bit_number) const
{
    if (ActiveCache != NULL)
	return ActiveCache -> GetLabel (bit_number);
    return "";
}

int ev_BitMapCache::
GetZAddr (int bit_number) const
{
    if (ActiveCache != NULL)
	return ActiveCache -> GetZAddr (bit_number);
    return 0;
}

int ev_BitMapCache::
GetIo (int bit_number) const
{
    if (ActiveCache != NULL)
	return ActiveCache -> GetIo (bit_number);
    return 0;
}

ev_BitMapDataCache *ev_BitMapCache::
GetDataCache (int zoom_level, int data_bit) const
{
    int SaveZoom = ZoomLevel[ViewIndex];
    ((ev_BitMapCache *) this) -> SetZoomLevel (zoom_level);
    if (ActiveCache != NULL) {
	ev_BitMapDataCache *cache = ActiveCache -> GetDataCache (data_bit);
	((ev_BitMapCache *) this) -> SetZoomLevel (SaveZoom);
	return cache;
    }
    return NULL;
}

ev_BitMapDataCache *ev_BitMapCache::
GetDataCache (int data_bit) const
{
    if (ActiveCache != NULL) {
	return ActiveCache -> GetDataCache (data_bit);
    }
    return NULL;
}

boolean ev_BitMapCache::
SetViewMode (EV_BitMapViewType view)
{
    if (view != ViewIndex) {
	ViewIndex = view;
	ActiveCache = LevelCaches[ViewIndex][ZoomLevel[ViewIndex]];
	return TRUE;
    }
    return FALSE;
}

EV_BitMapViewType ev_BitMapCache::
GetViewMode () const
{
    return ViewIndex;
}

void ev_BitMapCache::
SetBitMap (const EV_BitMapContainer &BM)
{
    Zap ();
    // 32_to_64_porting
    BitMaps[0] = (intptr_t) &BM;
    BMTransactions[0] = BM.GetTransactionCount ();
    Site = EV_CURTP -> GetDisplayableSite ();
    for (int ii = EVM_Logical; ii <= EVM_Physical; ii++) {
	ViewIndex = EV_BitMapViewType (ii);
    	ZoomLevel[ViewIndex] = 0;
    	ev_BitMapLevelCache *LC = new ev_BitMapLevelCache ();
    	tr_assert (LC != NULL);
    	int outer_zoom = LC -> BuildDataCache (ViewIndex, BM);
    	NumCaches[ViewIndex] = outer_zoom + 1;
    	LevelCaches[ViewIndex] = new ev_BitMapLevelCache *[NumCaches[ViewIndex]];
    	memset (LevelCaches[ViewIndex], char (NULL), NumCaches[ViewIndex] * sizeof (ev_BitMapLevelCache *));
    	LevelCaches[ViewIndex][0] = LC;
    	SetZoomLevel (outer_zoom);
    }
    PickViewSetting ();
    ActiveCache = LevelCaches[ViewIndex][ZoomLevel[ViewIndex]];
}

void ev_BitMapCache::
SetBitMap (const EV_BitMapContainer **bitmaps, int nmaps)
{
    if ((nmaps > 0) && (bitmaps != NULL)) {
	for (int ii = 0; ii < nmaps; ii++) {
	    if (bitmaps[ii] != NULL)
		AddBitMap (*bitmaps[ii]);
	}
	RegenCache ();
    }
}

boolean ev_BitMapCache::
AddBitMap (const EV_BitMapContainer &BM)
{
    int nummaps = BitMaps.LargestDefined () + 1;
    // 32_to_64_porting
    int match = (intptr_t) &BM;
    for (int ii = 0; ii < nummaps; ii++)
	if (BitMaps[ii] == match)
	     return FALSE;
    if (nummaps > 0) {
	EV_BitMapContainer **bms = (EV_BitMapContainer **) BitMaps.GetArray ();
	tr_assert (bms[0] != NULL);
	const evM_AddressPack &First = bms[0] -> GetPackInfo ();
	const evM_AddressPack &Added = BM.GetPackInfo ();
	if (BM.GetPackInfo () != First) {
	    char buff1[1024];
	    sprintf (buff1, "Unable to add Bitmap %s to composite. Config[%d X, %d Y, %d Z, %d DA, %d R, %d C]",
			EV_NS (BM.GetName ()), Added.GetXYZD ().GetNumX (), Added.GetXYZD ().GetNumY (),
			Added.GetXYZD ().GetNumX (), Added.GetXYZD ().GetNumY (),
			Added.GetRowCol ().GetNumR (), Added.GetRowCol ().GetNumC ());
	    char buff2[1024];
	    sprintf (buff2, "Composite (first Bitmap %s) Config[%d X, %d Y, %d Z, %d DA, %d R, %d C]",
			EV_NS (bms[0] -> GetName ()), First.GetXYZD ().GetNumX (), First.GetXYZD ().GetNumY (),
			First.GetXYZD ().GetNumX (), First.GetXYZD ().GetNumY (),
			First.GetRowCol ().GetNumR (), First.GetRowCol ().GetNumC ());
	    tr_error_handler (ERR_ADVISORY, APG_SELECT, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2);
	    return FALSE;
	}
    }
    BitMaps[nummaps] = match;
    BMTransactions[nummaps] = BM.GetTransactionCount ();
    Site = 0;		/* will cause cache to be dirty */
    return TRUE;
}

int ev_BitMapCache::
NumBitMaps () const
{
    return BitMaps.LargestDefined () + 1;
}

void ev_BitMapCache::
RegenCache ()
{
    int num = BitMaps.LargestDefined () + 1;
    if (num > 0) {
			/* Backup and restore the BitMap pointers */
    	int32 *Arr = new int32[num + 1];
	tr_assert (Arr != NULL);
	memcpy (Arr, BitMaps.GetArray(), num * sizeof (int32));
    	int32 *TRC = new int32[num + 1];
	tr_assert (TRC != NULL);
	memcpy (TRC, BMTransactions.GetArray (), num * sizeof (int32));
    	Zap ();
	BitMaps.PreSize (num);
	memcpy (BitMaps.GetArray (), Arr, num * sizeof (int32));
	BMTransactions.PreSize (num);
	memcpy (BMTransactions.GetArray (), TRC, num * sizeof (int32));
	delete [] Arr;
	Arr = NULL;
	delete [] TRC;
	TRC = NULL;
	Site = EV_CURTP -> GetDisplayableSite ();

	const EV_BitMapContainer **BMs = (const EV_BitMapContainer **) BitMaps.GetArray ();
	tr_assert (BMs != NULL);
    	for (int ii = EVM_Logical; ii <= EVM_Physical; ii++) {
	    ViewIndex = EV_BitMapViewType (ii);
    	    ZoomLevel[ViewIndex] = 0;
    	    ev_BitMapLevelCache *LC = new ev_BitMapLevelCache ();
    	    tr_assert (LC != NULL);
    	    int outer_zoom = LC -> BuildDataCache (ViewIndex, BMs, num);
    	    NumCaches[ViewIndex] = outer_zoom + 1;
    	    LevelCaches[ViewIndex] = new ev_BitMapLevelCache *[NumCaches[ViewIndex]];
    	    memset (LevelCaches[ViewIndex], char (NULL), NumCaches[ViewIndex] * sizeof (ev_BitMapLevelCache *));
    	    LevelCaches[ViewIndex][0] = LC;
    	    SetZoomLevel (outer_zoom);
    	}
    	PickViewSetting ();
    	ActiveCache = LevelCaches[ViewIndex][ZoomLevel[ViewIndex]];
    }
}

void ev_BitMapCache::
PickViewSetting ()
{
    ViewIndex = EVM_Logical;
    int num = BitMaps.LargestDefined () + 1;
    if (num > 0) {
    	const EV_BitMapContainer **BMs = (const EV_BitMapContainer **) BitMaps.GetArray ();
	tr_assert (BMs != NULL);
	for (int ii = 0; ii < num; ii++) {
	    if (BMs[ii] != NULL) {
		if (BMs[ii] -> IsGlobalBitMap ()) {
		    ViewIndex = EVM_Physical;
		    return;
		}
		else {
		    const EV_MemoryDescriptor *MDesc = BMs[ii] -> GetDescriptor ();
		    if (MDesc != NULL) {
			ViewIndex = MDesc -> GetRealDefaultView ();
			return;
		    }
		}
	    }
	}
    }
}

unsigned32 ev_BitMapCache::
GetMaxNumFails () const
{
    if (ActiveCache != NULL)
	return ActiveCache -> GetMaxNumFails ();
    return 0; 
}

boolean ev_BitMapCache::
PhysicalAvailable () const
{
    return TRUE;	/* Temporary */
}

int ev_BitMapCache::
GetDensity () const
{
    return ev_GetDensity (ZoomLevel[ViewIndex]);
}

int ev_BitMapCache::
GetAddrPerCell () const
{
    return ev_GetAMultiplier (ZoomLevel[ViewIndex]);
}

void ev_BitMapCache::
Zap ()
{
    EV_BitMapViewType SaveIndex = ViewIndex;
    for (int view = EVM_Logical; view <= EVM_Physical; view++) {
	ViewIndex = EV_BitMapViewType (view);
    	for (int ii = 0; ii < NumCaches[ViewIndex]; ii++) {
	    if (LevelCaches[ViewIndex][ii] != NULL) {
	    	delete LevelCaches[ViewIndex][ii];
	    	LevelCaches[ViewIndex][ii] = NULL;
	    }
    	}
    	if (LevelCaches[ViewIndex] != NULL) {
	    delete[] LevelCaches[ViewIndex];
	    LevelCaches[ViewIndex] = NULL;
    	}
    	NumCaches[ViewIndex] = 0;
    	ActiveCache = NULL;
    	ZoomLevel[ViewIndex] = 0;
    }
    BitMaps.Zap ();
    BMTransactions.Zap ();
    MemDesc = NULL;
    ViewIndex = SaveIndex;
    Site = 0;
}

/* ***************************************************************************** */

#endif		/* #if !defined(TPA) */
