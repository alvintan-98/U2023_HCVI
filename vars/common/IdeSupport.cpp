#include <SharedString.hxx>
#include "utl_PinML.h"
#include "VarInternals.h"

using namespace UTL;

// ***************************************************************************** 
// IDE service

static char DBStrs[8][8192];
static int DBI = 0;

static char *GetDBStr()
{
    DBI++;
    return DBStrs[(DBI - 1) & 7];
}

int UTL_GetVirtualMemorySize(const utl_SVHdr &hd)
{
    const UTL::BasicVar & var = reinterpret_cast<const UTL::BasicVar &>(hd);
    if (var.Valid()) {
	switch(hd.RD.Type) {
	    case SV_INT:
	    {
		const int *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop))
		    return (stop - start) * sizeof(const int);
	    }
	    break;
	    case SV_UINT:
	    {
		const unsigned *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop))
		    return (stop - start) * sizeof(const unsigned);
	    }
	    break;
	    case SV_FLOAT:
	    {
		const double *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop))
		    return (stop - start) * sizeof(const double);
	    }
	    break;
	    case SV_BOOL:
	    {
		const bool *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop))
		    return (stop - start) * sizeof(const bool);
	    }
	    break;
	    case SV_PIN:
	    {
		if (hd.RD.Cfg == SV_SCALAR_M)			// PinM
		    return sizeof(int);
		else if (hd.RD.Cfg == SV_LIST_M) {
		    utl_PinML *rec = (utl_PinML *)hd.RD.GetPtr();
                    if (rec)
                        return ((rec -> GetNumPins() + 1) * sizeof(int));	// one extra for group pgid
		}
	    }
	    break;
	    case SV_ENUM:
	    {
		const int *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop))
		    return (stop - start) * sizeof(const int);
	    }
	    break;
            case SV_STRING:
	    {
                if (hd.RD.Cfg == SV_SCALAR_S)
                {
                    const std::string *start = NULL, *stop = NULL;
                    if (GetPointers(var, start, stop))
                        return (stop - start) * sizeof(const SharedString);
                }
                else
                {
                    const StringS *start = NULL, *stop = NULL;
                    if (GetPointers(var,start, stop))
                        return (stop - start) * sizeof(const SharedString);
                }
	    }
	    break;
	    case SV_OBJECT:
	    case SV_TYPE_NONE:
	    case SV_MAX_TYPE:
	    default:
		break;
	}
    }
    return 0;
}

// Multisite
int UTL_GetVirtualMemorySize(const utl_SVHdr &hd, SITE site)
{
    const UTL::BasicVar & var = reinterpret_cast<const UTL::BasicVar &>(hd);
    if (hd.RD.GetPtr()) {
	if (hd.RD.Type == SV_PIN) {
	    if (utl_Sites::GetFirstActiveSite() == site)
	    	return UTL_GetVirtualMemorySize(hd);
	    return 0;
	}
	const utl_SVHdr *hdr = hd.RD.GetPtr() -> GetSiteHdr(site);
	if ((hdr != NULL) && (hdr -> IsObject() == false))
	    return UTL_GetVirtualMemorySize(*hdr);
    }
    return 0;
}

int UTL_GetDimensionSizes(const utl_SVHdr &hd, int *dims, int dimsize)
{
    const UTL::BasicVar & var = reinterpret_cast<const UTL::BasicVar &>(hd);
    if (var.Valid() && (dims != NULL) && (dimsize > 0))
    {
	memset(dims, char(0), dimsize * sizeof(int));
        if (hd.RD.Cfg == UTL::SV_SCALAR_S || hd.RD.IsInHdr)
        {
            dims[0] = 1;
            return 1;
        }
        else if (hd.RD.GetPtr())
        {
            int ndims = hd.RD.GetPtr() -> GetDimension(0);
            if ((dims != NULL) && (dimsize > 0))
                for (int ii = 0; ii < ndims; ii++)
                    dims[ii] = hd.RD.GetPtr() -> GetDimension(ii + 1);
            return ndims;
        }
    }
    return 0;
}

// Multisite
int UTL_GetDimensionSizes(const utl_SVHdr &hd, SITE site, int *dims, int dimsize)
{
    const UTL::BasicVar & var = reinterpret_cast<const UTL::BasicVar &>(hd);
    if (hd.RD.GetPtr()) {
	if (hd.RD.Type == SV_PIN) {
	    if (utl_Sites::GetFirstActiveSite() == site)
	    	return UTL_GetDimensionSizes(hd, dims, dimsize);
	    return 0;
	}
	const utl_SVHdr *hdr = hd.RD.GetPtr() -> GetSiteHdr(site);
	if ((hdr != NULL) && (hdr -> IsObject() == false))
	    return UTL_GetDimensionSizes(*hdr, dims, dimsize);
    }
    if ((dims != NULL) && (dimsize > 0))
	memset(dims, char(0), dimsize * sizeof(int));
    return 0;
}

bool UTL_GetVirtualMemory(const utl_SVHdr &hd, void *data, int num_bytes)
{
    const UTL::BasicVar & var = reinterpret_cast<const UTL::BasicVar &>(hd);
    if (var.Valid() && (num_bytes > 0)) {
	switch(hd.RD.Type) {
	    case SV_INT:
	    {
		const int *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop)) {
		    int nbytes = (stop - start) * sizeof(const int);
		    if (num_bytes < nbytes)
			nbytes = num_bytes;
		    memcpy(data, start, nbytes);
		    return true;
		}
	    }
	    break;
	    case SV_UINT:
	    {
		const unsigned *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop)) {
		    int nbytes = (stop - start) * sizeof(const unsigned);
		    if (num_bytes < nbytes)
			nbytes = num_bytes;
		    memcpy(data, start, nbytes);
		    return true;
		}
	    }
	    break;
	    case SV_FLOAT:
	    {
		const double *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop)) {
		    int nbytes = (stop - start) * sizeof(const double);
		    if (num_bytes < nbytes)
			nbytes = num_bytes;
		    memcpy(data, start, nbytes);
		    return true;
		}
	    }
	    break;
	    case SV_BOOL:
	    {
		const bool *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop)) {
		    int nbytes = (stop - start) * sizeof(const bool);
		    if (num_bytes < nbytes)
			nbytes = num_bytes;
		    memcpy(data, start, nbytes);
		    return true;
		}
	    }
	    break;
	    case SV_PIN:
	    {
		if (hd.RD.Cfg == SV_SCALAR_M) {			// PinM
		    if (num_bytes >= sizeof(int)) {
			int pgid = hd.RD.GetPgid();
			memcpy(data, &pgid, sizeof(int));
			return true;
		    }
		}
		else if (hd.RD.Cfg == SV_LIST_M) {
		    utl_PinML *rec = (utl_PinML *)hd.RD.GetPtr();
                    if (rec)
                    {
                        int nbytes = ((rec -> GetNumPins() + 1) * sizeof(int));	// one extra for group pgid
                        if (num_bytes < nbytes)
                            nbytes = num_bytes;
                        int arr[4096];
                        arr[0] = rec -> GetPgid();
                        int nleft = (nbytes / sizeof(int)) - 1;
                        for (int ii = 0; ii < nleft; ii++)
                            arr[ii + 1] = utl_PinMCast((*rec)[ii]).GetPgid();
                        memcpy(data, arr, nbytes);
                        return true;
                    }
		}
	    }
	    break;
	    case SV_ENUM:
	    {
		const int *start = NULL, *stop = NULL;
		if (GetPointers(var, start, stop)) {
		    int nbytes = (stop - start) * sizeof(const int);
		    if (num_bytes < nbytes)
			nbytes = num_bytes;
		    memcpy(data, start, nbytes);
		    return true;
		}
	    }
	    break;
	    case SV_STRING:
	    {
                if (hd.RD.Cfg == SV_SCALAR_S)
                {
                    const std::string *start = NULL, *stop = NULL;
                    if (GetPointers(var, start, stop)) {
                        size_t count = (stop - start);
                        size_t nbCount = num_bytes / sizeof(SharedString);
                        if (nbCount < count)
                            count = nbCount;
                        SharedString * strData = (SharedString*)data;
                        for(size_t it = 0; it < count; ++it,++strData,++start)
                            new(strData) SharedString((*start).c_str(),BASE_SHMINFO);
                        return true;
                    }
                }
                else
                {
                    const StringS *start = NULL, *stop = NULL;
                    if (GetPointers(var, start, stop)) {
                        size_t count = (stop - start);
                        size_t nbCount = num_bytes / sizeof(SharedString);
                        if (nbCount < count)
                            count = nbCount;
                        SharedString * strData = (SharedString*)data;
                        for(size_t it = 0; it < count; ++it,++strData,++start)
                            new(strData) SharedString((const char*)(*start),BASE_SHMINFO);
                        return true;
                    }
                }
	    }
	    break;
	    case SV_OBJECT:
	    case SV_TYPE_NONE:
	    case SV_MAX_TYPE:
	    default:
		break;
	}
    }
    return false;
}

// Multisite
bool UTL_GetVirtualMemory(const utl_SVHdr &hd, SITE site, void *data, int num_bytes)
{
    const UTL::BasicVar & var = reinterpret_cast<const UTL::BasicVar &>(hd);
    if (hd.RD.GetPtr()) {
	if (hd.RD.Type == SV_PIN) {
	    if (utl_Sites::GetFirstActiveSite() == site)
	    	return UTL_GetVirtualMemory(hd, data, num_bytes);
	    return false;
	}
	const utl_SVHdr *hdr = hd.RD.GetPtr() -> GetSiteHdr(site);
	if ((hdr != NULL) && (hdr -> IsObject() == false))
	    return UTL_GetVirtualMemory(*hdr, data, num_bytes);
    }
    return false;
}

bool UTL_SetVirtualMemory(utl_SVHdr &hd, const void *data, int num_bytes)
{
    UTL::BasicVar & var = reinterpret_cast<UTL::BasicVar &>(hd);
    if (var.Valid() && (num_bytes > 0)) {
	switch(hd.RD.Type) {
	    case SV_INT:
	    {
		int *start = NULL, *stop = NULL;
                if (GetPointers(var,start,stop)) {
		    int nbytes = (stop - start) * sizeof(const int);
		    if (num_bytes > nbytes)
                        return false;
		    memcpy(start, data, num_bytes);
		    return true;
		}
	    }
	    break;
	    case SV_UINT:
	    {
		unsigned *start = NULL, *stop = NULL;
                if (GetPointers(var,start,stop)) {
		    int nbytes = (stop - start) * sizeof(const unsigned);
		    if (num_bytes > nbytes)
                        return false;
		    memcpy(start, data, num_bytes);
		    return true;
		}
	    }
	    break;
	    case SV_FLOAT:
	    {
		double *start = NULL, *stop = NULL;
                if (GetPointers(var,start,stop)) {
		    int nbytes = (stop - start) * sizeof(const double);
		    if (num_bytes > nbytes)
                        return false;
		    memcpy(start, data, num_bytes);
		    return true;
		}
	    }
	    break;
	    case SV_BOOL:
	    {
		bool *start = NULL, *stop = NULL;
                if (GetPointers(var,start,stop)) {
		    int nbytes = (stop - start) * sizeof(const bool);
		    if (num_bytes > nbytes)
                        return false;
		    memcpy(start, data, num_bytes);
		    return true;
		}
	    }
	    break;
	    case SV_PIN:
            break;
	    case SV_ENUM:
	    {
		int *start = NULL, *stop = NULL;
                if (GetPointers(var,start,stop)) {
		    int nbytes = (stop - start) * sizeof(const int);
		    if (num_bytes > nbytes)
                        return false;
		    memcpy(start, data, num_bytes);
		    return true;
		}
	    }
	    break;
	    case SV_STRING:
	    {
                if (hd.RD.Cfg == SV_SCALAR_S)
                {
                    std::string *start = NULL, *stop = NULL;
                    if (GetPointers(var,start,stop)) {
                        size_t count = (stop - start);
                        size_t nbCount = num_bytes / sizeof(SharedString);
                        if (nbCount < count)
                            count = nbCount;
                        SharedString * strData = (SharedString*)data;
                        for(size_t it = 0; it < count; ++it,++strData,++start)
                        {
                            if (strData)
                                (*start) = (const char *)(*strData);
                        }
                        return true;
                    }
                }
                else
                {
                    StringS *start = NULL, *stop = NULL;
                    if (GetPointers(var,start,stop)) {
                        size_t count = (stop - start);
                        size_t nbCount = num_bytes / sizeof(SharedString);
                        if (nbCount < count)
                            count = nbCount;
                        SharedString * strData = (SharedString*)data;
                        for(size_t it = 0; it < count; ++it,++strData,++start)
                        {
                            if (strData)
                                (*start) = (const char *)(*strData);
                        }
                        return true;
                    }
                }
	    }
	    break;
	    case SV_OBJECT:
	    case SV_TYPE_NONE:
	    case SV_MAX_TYPE:
	    default:
		break;
	}
    }
    return false;
}

// Multisite
bool UTL_SetVirtualMemory(utl_SVHdr &hd, SITE site, const void *data, int num_bytes)
{
    const UTL::BasicVar & var = reinterpret_cast<const UTL::BasicVar &>(hd);
    if (hd.RD.GetPtr()) {
	if (hd.RD.Type == SV_PIN) {
	    if (utl_Sites::GetFirstActiveSite() == site)
	    	return UTL_SetVirtualMemory(hd, data, num_bytes);
	    return false;
	}
	utl_SVHdr *hdr = hd.RD.GetPtr() -> GetSiteHdr(site);
	if ((hdr != NULL) && (hdr -> IsObject() == false))
	    return UTL_SetVirtualMemory(*hdr, data, num_bytes);
    }
    return false;
}

// extern "C" prevents name mangling, allowing totalview to call it without needing debug symbols
extern "C" const char * UTL_SvGuiToolTip(const hdr_handle * ihd)
{
    char *str = GetDBStr();
    if (ihd)
    {
        const hdr_handle & HD = *ihd;
        const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr&>(HD);
        if (!hd.RD.IsObj)
        {
            const BasicVar & ot = reinterpret_cast<const BasicVar&>(HD);
            if ( ot.Valid() ) // 123340
            {
                std::stringstream strm;
                strm << ot;
                // SPR138687
                if (ot.GetType() == UTL::SV_PIN && ot.GetConfig() == UTL::SV_SCALAR_M)
                {
                    const PinM & pin = reinterpret_cast<const PinM&>(ot);
                    int sites = ActiveSites.GetNumSites();
                    if (sites)
                    {
                        strm << std::endl;
                        bool cutOffAt30 = (sites > 32);
                        int count = 0;
                        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1,++count)
                        {
                            // Keeps the last line from ending with std::endl
                            if (count != 0)
                                strm << std::endl;

                            // If > 32 sites, only display first 30 then display ...
                            if (cutOffAt30 && count == 30)
                            {
                                strm << "      ...";
                                break;
                            }
                            UTL::SITE site = *s1;
                            strm << "    " << std::setw(4) << std::right << (int)site << ": " << pin.GetChannelName(site);
                        }
                    }
                }
                snprintf(str,8192,"%s",strm.str().c_str());
                return str;
            }
        }
        else
        {
            const Object & ot = reinterpret_cast<const Object&>(HD);
            if ( ot.Valid() ) // 123340
            {
                std::stringstream strm;
                strm << ot;
                snprintf(str,8192,"%s",strm.str().c_str());
                return str;
            }
        }
    }

    strcpy(str, (const char *)"UTL_VOID"); // 125069 
    return str;
}

// extern "C" prevents name mangling, allowing totalview to call it without needing debug symbols
extern "C" const char * UTL_SvGuiDisplay(const hdr_handle * ihd)
{
    char *str = GetDBStr();
    int size = sizeof(hdr_handle) / sizeof(long long unsigned);
    if (ihd)
    {
        const hdr_handle & hd = *ihd;
        const BasicVar & ot = (const BasicVar&)hd;
        if ( ot.Valid() ) // 123340
        {
            long long unsigned arr[size];
            memcpy(arr, &ot, sizeof(hdr_handle));
            if(size == 8) // 32_to_64_porting
                sprintf(str, "%llu %llu %llu %llu %llu %llu %llu %llu", arr[0], arr[1], arr[2], arr[3], arr[4], arr[5], arr[6], arr[7]);
            else
                sprintf(str, "%llu %llu %llu %llu", arr[0], arr[1], arr[2], arr[3]);
            return str;
        }
    }

    if(size == 8)
        strcpy(str, (const char *)"0 0 0 0 0 0 0 0");
    else
        strcpy(str, (const char *)"0 0 0 0");
    return str;
}

// ***************************************************************************** 

int *UTL_GetInternalMemory(IntS1D &var, int &num_elements)
{
    int *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}

const int *UTL_GetInternalMemory(const IntS1D &var, int &num_elements)
{
    const int *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}


unsigned *UTL_GetInternalMemory(UnsignedS1D &var, int &num_elements)
{
    unsigned *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}

const unsigned *UTL_GetInternalMemory(const UnsignedS1D &var, int &num_elements)
{
    const unsigned *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}


double *UTL_GetInternalMemory(FloatS1D &var, int &num_elements)
{
    double *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}

const double *UTL_GetInternalMemory(const FloatS1D &var, int &num_elements)
{
    const double *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}

int *UTL_GetInternalMemory(IntS2D &var, int &num_elements)
{
    int *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}

const int *UTL_GetInternalMemory(const IntS2D &var, int &num_elements)
{
    const int *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}


unsigned *UTL_GetInternalMemory(UnsignedS2D &var, int &num_elements)
{
    unsigned *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}

const unsigned *UTL_GetInternalMemory(const UnsignedS2D &var, int &num_elements)
{
    const unsigned *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}


double *UTL_GetInternalMemory(FloatS2D &var, int &num_elements)
{
    double *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}

const double *UTL_GetInternalMemory(const FloatS2D &var, int &num_elements)
{
    const double *Start = NULL, *Stop = NULL;
    if (GetPointers(var, Start, Stop))
    {
	num_elements = (Stop - Start);
	return Start;
    }
    num_elements = 0;
    return NULL;
}
