#ifndef IDESUPPORT_H
#define IDESUPPORT_H
// ***************************************************************************** 
// File: 	IdeSupport.h
// Author: 	Mark Deome
// Description:	Storage object and services to transport structure variable content
//		to and from the Unison IDE and the utlrt process.

#include <VarSupport.h>
#include <SharedString.hxx>

enum UTL_IDE_TASK {
    UTL_IDE_NO_TASK,
    UTL_IDE_READ_VAR,
    UTL_IDE_READ_VAR_ASYNC,
    UTL_IDE_WRITE_VAR,
    UTL_IDE_WRITE_VAR_ASYNC,
    UTL_IDE_EXIT_SERVICE,
    UTL_IDE_DCV_COMPILE_FINISHED
};

#define UTL_IDE_NUM_DIMS 3

class UTL_IDEVarSiteDataParent : public BaseSharedObject
{
protected:
	UTL::SITE Site;
	UTL::SV_TYPE Type;
	int Length;
	int Dims[UTL_IDE_NUM_DIMS];
	shmptr Data;
public:
	UTL::SITE GetSite() const 			{ return Site; }
	UTL::SV_TYPE GetType() const			{ return Type; }
	void SetType(UTL::SV_TYPE type)		{ Type = type; }
	int GetLength() const			{ return Length; }
	int GetDimensionSize(int dim) const
	{
	    if ((dim >= 0) && (dim < (sizeof(Dims)/sizeof(int))))
		return Dims[dim];
	    return 0;
	}
	void SetDimensions(const int *dims = NULL, int len = 0)
	{
	    memset(Dims, char(0), sizeof(Dims));
	    int rlen = (dims == NULL) ? 0 : (len > (sizeof(Dims)/sizeof(int))) ? (sizeof(Dims)/sizeof(int)) : len;
	    if (rlen > 0)
	    	memcpy(Dims, dims, rlen * sizeof(int));
	}
	void *GetDataPtr() 			{ return (void *)Data.dref(); }
	const void *GetDataPtr() const 		{ return (const void *)Data.dref(); }
	int *GetDims()				{ return Dims; }
	const int *GetDims() const		{ return Dims; }
protected:
	UTL_IDEVarSiteDataParent(UTL::SITE site = UTL::SITE_1) : BaseSharedObject(), Site(site), Type(UTL::SV_TYPE_NONE), Length(0), Data()	
	{ 
	    SetDimensions(); 
	}
	UTL_IDEVarSiteDataParent(const UTL_IDEVarSiteDataParent &ot) : BaseSharedObject(), Site(ot.Site), Type(ot.Type), Length(ot.Length), Data()
	{
	    SetDimensions(ot.Dims, sizeof(ot.Dims) / sizeof(int));
	}
        virtual void FreeData() = 0;
        virtual void ReallocData(size_t size) = 0;
	virtual void CopyData(int len, const shmptr &ot) = 0;
};

template<class ST>
class UTL_IDEVarSiteData : public UTL_IDEVarSiteDataParent {
    public:
	UTL_IDEVarSiteData(UTL::SITE site = UTL::SITE_1) : UTL_IDEVarSiteDataParent(site)
	{ 
	    SetDimensions(); 
	}
	UTL_IDEVarSiteData(const UTL_IDEVarSiteData &ot) : UTL_IDEVarSiteDataParent(ot)
	{
	    CopyData(this->Length * sizeof(ST), ot.Data);
	}
	~UTL_IDEVarSiteData()
	{
	    FreeData();
            // Set length after so ReallocData/FreeData know length for special cases like Strings
	    Length = 0;
	}

	UTL_IDEVarSiteData &operator = (const UTL_IDEVarSiteData &ot)
	{
	    CopyData(this->Length * sizeof(ST), ot.Data);
	    return *this;
	}

	void SetLength(int len)
	{
	    if (len > 0)
		ReallocData(len * sizeof(ST));
	    else
		FreeData();
            // Set length after so ReallocData/FreeData know length for special cases like Strings
	    this->Length = len;
	}

	void SetData(int len, const ST *data)
	{
	    if (len > 0) {
                ReallocData(len * sizeof(ST));
		memcpy(this->Data.dref(), data, len * sizeof(ST));
	    }
	    else
		FreeData();
            // Set length after so ReallocData/FreeData know length for special cases like Strings
	    this->Length = len;
	}
	ST *GetData() 				{ return (ST *)this->Data.dref(); }
	const ST *GetData() const 		{ return (const ST *)this->Data.dref(); }

    private:
        void FreeData()
        {
            Data.free();
        }

        void ReallocData(size_t size)
        {
            Data.realloc(size,BASE_SHMINFO);
        }

	void CopyData(int len, const shmptr &ot)
	{
	    const char *odata = (const char *)ot.dref();
	    if ((odata != NULL) && (len > 0)) {
		ReallocData(len);
		char *data = (char *)Data.dref();
		memcpy(data, odata, len);
	    }
	    else if (odata != NULL)
		FreeData();
	}
};

typedef UTL_IDEVarSiteData<int> UTL_IDEPinSiteData;
typedef UTL_IDEVarSiteData<int> UTL_IDEIntSiteData;
typedef UTL_IDEVarSiteData<unsigned> UTL_IDEUnsignedSiteData;
typedef UTL_IDEVarSiteData<double> UTL_IDEFloatSiteData;
typedef UTL_IDEVarSiteData<bool> UTL_IDEBoolSiteData;
typedef UTL_IDEVarSiteData<int> UTL_IDEEnumSiteData;
typedef UTL_IDEVarSiteData<SharedString> UTL_IDEStringSiteData;

template<> inline void UTL_IDEStringSiteData::
FreeData()
{
    SharedString * ptr = GetData();
    for (int ii = 0; ii < this->Length; ++ii)
        ptr[ii].~SharedString();

    Data.free();
}

template<> inline void UTL_IDEStringSiteData::
ReallocData(size_t size)
{
    SharedString * ptr = GetData();
    for (int ii = 0; ii < this->Length; ++ii)
        ptr[ii].~SharedString();

    Data.realloc(size,BASE_SHMINFO);
}

template<> inline void UTL_IDEStringSiteData::
CopyData(int len,  const shmptr &ot)
{
    const SharedString *odata = (const SharedString *)ot.dref();
    if ((odata != NULL) && (len > 0)) {
        SharedString * ptr = GetData();
        ReallocData(len);
        for(size_t ii = 0; ii < len; ++ii)
            ptr[ii].SetString(odata[ii].GetFullString(),BASE_SHMINFO);
    }
    else if (odata != NULL)
        FreeData();
}

// ***************************************************************************** 

class UTL_IDEData : public BaseSharedObject {
    public:
	UTL_IDEData(UTL::BasicVar *ptr = NULL);
	UTL_IDEData(const UTL_IDEData &);
	~UTL_IDEData();

	UTL_IDEData &operator = (const UTL_IDEData &);

	void SetVarPtr(UTL::BasicVar * ptr)		{ VarPtr = ptr; NumSites = 0; SetValid(false); }
	UTL::BasicVar* GetVarPtr() const		{ return VarPtr; }

	void SetTask(UTL_IDE_TASK task);
	UTL_IDE_TASK GetTask() const			{ return Task; }

	int GetNumSites() const				{ return NumSites; }
	UTL::SV_TYPE GetType() const				{ return Type; }
	UTL::SV_CONFIG GetConfig() const			{ return Config; } // 123340

	UTL_IDEPinSiteData *GetPinData(int index);
	const UTL_IDEPinSiteData *GetPinData(int index) const;
	UTL_IDEIntSiteData *GetIntData(int index);
	const UTL_IDEIntSiteData *GetIntData(int index) const;
	UTL_IDEEnumSiteData *GetEnumData(int index);
	const UTL_IDEEnumSiteData *GetEnumData(int index) const;
	UTL_IDEUnsignedSiteData *GetUnsignedData(int index);
	const UTL_IDEUnsignedSiteData *GetUnsignedData(int index) const;
	UTL_IDEFloatSiteData *GetFloatData(int index);
	const UTL_IDEFloatSiteData *GetFloatData(int index) const;
	UTL_IDEBoolSiteData *GetBoolData(int index);
	const UTL_IDEBoolSiteData *GetBoolData(int index) const;
	UTL_IDEStringSiteData *GetStringData(int index);
	const UTL_IDEStringSiteData *GetStringData(int index) const;

	void SetupData(int nsites, UTL::SV_TYPE type);
        // Allocates new shared data
        // NElems = number of items in the data set
	void SetupData(int nsites, UTL::SV_TYPE type, UTL::SV_CONFIG cfg, int NElems); 

	void SendCommand(UTL_IDE_TASK task = UTL_IDE_NO_TASK);

	void Execute();
	void Zap();
	int IsValid() const { return ValidFlag; }

    private:
        UTL::BasicVar * VarPtr;
	UTL_IDE_TASK Task;
	UTL::SV_TYPE Type;
	int NumSites;
	ShmptrArray Arr;
	int ValidFlag;  
	UTL::SV_CONFIG Config;  // 123340

	void CopyData(int nsites, UTL::SV_TYPE type, const UTL_IDEData &ot);
	void ReadVar();
	void WriteVar();
	void SetValid( int vv ) { ValidFlag = vv; }
};

#endif		/* #ifndef IDESUPPORT_H */
