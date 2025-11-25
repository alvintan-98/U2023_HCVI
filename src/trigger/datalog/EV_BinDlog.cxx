//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_BinDlog.cxx  --
//
//////////////////////////////////////////////////////////////////////

#include <dlog/EV_BinDlog.hxx>
#include <include/hash.hxx>
#include <Multisite.hxx>
#include <Bin.hxx>

#if NEVER
class BinHashElement
  : public LL_ENTRY
{
  public:
    BinHashElement(EVO_Bin* bin);
    void Setup(EVO_Bin* bin);

    virtual INT     compare (TEXT *);
  private:
    char SoftBinName[EV_DlogBase::BUFSIZE];
    char Description[EV_DlogBase::BUFSIZE];
    int SoftBinNumber;
    int HardBinNumber;
    int MaxCount;
    char OverFlow[EV_DlogBase::BUFSIZE];
    int Count[ev_MaxSite+1];
    int FinalCount[ev_MaxSite+1];

    virtual INT     compare (const LL_ENTRY *);
    virtual INT     compare (INT);
    virtual INT     compare (VOID *value, WORD num);

};

BinHashElement::
BinHashElement(EVO_Bin* bin)
  : LL_ENTRY(),
    SoftBinNumber(0),
    HardBinNumber(0),
    MaxCount(0)
{
    strcpy(SoftBinName, EV_NS(bin->GetFullName()));
    Setup(bin);
}

INT BinHashElement::
compare(TEXT* name)
{
    return strcmp(SoftBinName, EV_NS(name));
}

void BinHashElement::
Setup(EVO_Bin* bin)
{
    if (bin != NULL)
    {
        strcpy(Description, EV_NS(bin->GetComment()));
        SoftBinNumber = bin->GetSoftBinNumber();
        HardBinNumber = bin->GetHWBin();
        MaxCount = bin->GetMaxCount();
        for (int ii = 0; ii <= ev_MaxSite; ii++)
        {
            Count[ii] = 0;
            FinalCount[ii] = 0;
        }
    }
}

DEFINE_HASH(BinHashElement, BinHashElement_HASH);

static BinHashElement_HASH BinHash;
static BinHashElement* SiteBins[ev_MaxSite+1];

EV_BinDlog::
EV_BinDlog(EVO_Bin* bin, ev_SiteNumber site)
{
    const char* bin_name = bin->GetFullName();
    BinHashElement* element = BinHash.lookup((char*)bin_name);
    if (element == NULL)
        element == new BinHashElement(bin);
    element->Setup(bin);
    SiteBins[site] = element;
}

void EV_BinDlog::
Reset()
{
    memset(SiteBins, 0, sizeof(SiteBins));
}
#endif

//
// Local Variables:
// c-file-style: "envision"
// End:
//

