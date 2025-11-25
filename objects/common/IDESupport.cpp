// ***************************************************************************** 
// File: IDESupport.cpp
// ***************************************************************************** 

#include <GhostExec.hxx>
#include <IDESupport.h>


using namespace UTL;

// ***************************************************************************** 

static int UTL_IDE_GetDataSize(SV_TYPE type)
{
    switch(type) {
	case SV_INT: return sizeof(int);
	case SV_ENUM: return sizeof(int);
	case SV_PIN: return sizeof(int);
	case SV_UINT: return sizeof(unsigned);
	case SV_FLOAT: return sizeof(double);
	case SV_BOOL: return sizeof(bool);
	case SV_STRING: return sizeof(SharedString);
	case SV_OBJECT:
	default:
	break;
    }
    return 0;
}

static BaseSharedObject *AllocVarStorage(SV_TYPE type, SITE site, int Nbytes, void *&ptr, int *&dims)
{
    ptr = NULL;
    if (Nbytes < 1)
	return NULL;

    switch(type) {
	case SV_INT:
	{
	    int nvals = Nbytes / sizeof(int);
	    UTL_IDEIntSiteData *data = new(BASE_SHMINFO) UTL_IDEIntSiteData(site);
	    data -> SetLength(nvals);
	    ptr = data -> GetData();
	    dims = data -> GetDims();
	    return data;
	}
	break;
	case SV_ENUM:
	{
	    int nvals = Nbytes / sizeof(int);
	    UTL_IDEEnumSiteData *data = new(BASE_SHMINFO) UTL_IDEEnumSiteData(site);
	    data -> SetLength(nvals);
	    ptr = data -> GetData();
	    dims = data -> GetDims();
	    return data;
	}
	break;
	case SV_PIN:
	{
	    int nvals = Nbytes / sizeof(int);
	    UTL_IDEPinSiteData *data = new(BASE_SHMINFO) UTL_IDEPinSiteData(site);
	    data -> SetLength(nvals);
	    ptr = data -> GetData();
	    dims = data -> GetDims();
	    return data;
	}
	break;
	case SV_UINT:
	{
	    int nvals = Nbytes / sizeof(unsigned);
	    UTL_IDEUnsignedSiteData *data = new(BASE_SHMINFO) UTL_IDEUnsignedSiteData(site);
	    data -> SetLength(nvals);
	    ptr = data -> GetData();
	    dims = data -> GetDims();
	    return data;
	}
	break;
	case SV_FLOAT:
	{
	    int nvals = Nbytes / sizeof(double);
	    UTL_IDEFloatSiteData *data = new(BASE_SHMINFO) UTL_IDEFloatSiteData(site);
	    data -> SetLength(nvals);
	    ptr = data -> GetData();
	    dims = data -> GetDims();
	    return data;
	}
	break;
	case SV_BOOL:
	{
	    int nvals = Nbytes / sizeof(bool);
	    UTL_IDEBoolSiteData *data = new(BASE_SHMINFO) UTL_IDEBoolSiteData(site);
	    data -> SetLength(nvals);
	    ptr = data -> GetData();
	    dims = data -> GetDims();
	    return data;
	}
	break;
	case SV_STRING:
	{
	    int nvals = Nbytes / sizeof(SharedString);
	    UTL_IDEStringSiteData *data = new(BASE_SHMINFO) UTL_IDEStringSiteData(site);
	    data -> SetLength(nvals);
	    ptr = data -> GetData();
	    dims = data -> GetDims();
	    return data;
	}
	break;
	case SV_OBJECT:
	default:
	break;
    }
    return NULL;
}

// ***************************************************************************** 

UTL_IDEData::
UTL_IDEData(UTL::BasicVar *ptr) : BaseSharedObject(), VarPtr(ptr), Task(UTL_IDE_NO_TASK), Type(SV_TYPE_NONE), NumSites(0), Arr(BASE_SHMINFO), ValidFlag(false), Config(SV_CONFIG_NONE)
{
}

UTL_IDEData::
UTL_IDEData(const UTL_IDEData &ot) : BaseSharedObject(), VarPtr(ot.VarPtr), Task(ot.Task), Type(ot.Type), NumSites(ot.NumSites), Arr(BASE_SHMINFO), ValidFlag(ot.ValidFlag), Config(ot.Config)
{
    CopyData(NumSites, Type, ot);
}

void UTL_IDEData::
CopyData(int nsites, SV_TYPE type, const UTL_IDEData &ot)
{
    SetupData(nsites, type);
    for (int ii = 0; ii < nsites; ii++) { 
	switch(type) {
    	    case SV_INT:
		if ((GetIntData(ii) != NULL) && (ot.GetIntData(ii) != NULL))
		     *(GetIntData(ii)) = *(ot.GetIntData(ii));
		break;
    	    case SV_UINT:
		if ((GetUnsignedData(ii) != NULL) && (ot.GetUnsignedData(ii) != NULL))
		     *(GetUnsignedData(ii)) = *(ot.GetUnsignedData(ii));
		break;
    	    case SV_FLOAT:
		if ((GetFloatData(ii) != NULL) && (ot.GetFloatData(ii) != NULL))
		     *(GetFloatData(ii)) = *(ot.GetFloatData(ii));
		break;
    	    case SV_BOOL:
		if ((GetBoolData(ii) != NULL) && (ot.GetBoolData(ii) != NULL))
		     *(GetBoolData(ii)) = *(ot.GetBoolData(ii));
		break;
    	    case SV_ENUM:
		if ((GetEnumData(ii) != NULL) && (ot.GetEnumData(ii) != NULL))
		     *(GetEnumData(ii)) = *(ot.GetEnumData(ii));
		break;
    	    case SV_PIN:
		if ((GetPinData(ii) != NULL) && (ot.GetPinData(ii) != NULL))
		     *(GetPinData(ii)) = *(ot.GetPinData(ii));
		break;
    	    case SV_STRING:
		if ((GetStringData(ii) != NULL) && (ot.GetStringData(ii) != NULL))
		     *(GetStringData(ii)) = *(ot.GetStringData(ii));
		break;
    	    case SV_OBJECT:
		break;
	}
    }
}

UTL_IDEData::
~UTL_IDEData()
{
    Zap();
}

UTL_IDEData &UTL_IDEData::
operator = (const UTL_IDEData &ot)
{
    SetValid(false);
    Zap();
    VarPtr = ot.VarPtr;
    CopyData(ot.NumSites, ot.Type, ot);
    SetValid(true);

    return *this;
}

void UTL_IDEData::
SetTask(UTL_IDE_TASK task)
{
    Task = task;
}

void UTL_IDEData::
Zap()
{
    for (int ii = 0; ii < NumSites; ii++) {
	if (GetIntData(ii) != NULL)
	    delete GetIntData(ii);
	else if (GetEnumData(ii) != NULL)
	    delete GetEnumData(ii);
	else if (GetUnsignedData(ii) != NULL)
	    delete GetUnsignedData(ii);
	else if (GetFloatData(ii) != NULL)
	    delete GetFloatData(ii);
	else if (GetBoolData(ii) != NULL)
	    delete GetBoolData(ii);
	else if (GetPinData(ii) != NULL)
	    delete GetPinData(ii);
        else if (GetStringData(ii) != NULL)
            delete GetStringData(ii);
	Arr[ii].Zap();
    }
    NumSites = 0; // clear number of sites too  
    Type = SV_TYPE_NONE;
    Config = SV_CONFIG_NONE;
}

UTL_IDEPinSiteData *UTL_IDEData::
GetPinData(int index)
{
  if ((Type == SV_PIN) && (index >= 0) &&  (index < NumSites))
    return (UTL_IDEPinSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
    return (UTL_IDEPinSiteData *)Arr[0].dref();
  return NULL;
}

const UTL_IDEPinSiteData *UTL_IDEData::
GetPinData(int index) const
{
    if ((Type == SV_PIN) && (index >= 0) && (index < NumSites)) 
	return (const UTL_IDEPinSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (const UTL_IDEPinSiteData *)Arr[0].dref();
    return NULL;
}

UTL_IDEIntSiteData *UTL_IDEData::
GetIntData(int index)
{
  if ((Type == SV_INT) && (index >= 0) && (index < NumSites))
	return (UTL_IDEIntSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (UTL_IDEIntSiteData *)Arr[0].dref();
    return NULL;
}

const UTL_IDEIntSiteData *UTL_IDEData::
GetIntData(int index) const
{
  if ((Type == SV_INT) && (index >= 0) && (index < NumSites))
	return (const UTL_IDEIntSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (const UTL_IDEIntSiteData *)Arr[0].dref();
    return NULL;
}

UTL_IDEEnumSiteData *UTL_IDEData::
GetEnumData(int index)
{
  if ((Type == SV_ENUM) && (index >= 0) && (index < NumSites))
	return (UTL_IDEEnumSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (UTL_IDEEnumSiteData *)Arr[0].dref();
    return NULL;
}

const UTL_IDEEnumSiteData *UTL_IDEData::
GetEnumData(int index) const
{
  if ((Type == SV_ENUM) && (index >= 0) && (index < NumSites))
	return (const UTL_IDEEnumSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (const UTL_IDEEnumSiteData *)Arr[0].dref();
    return NULL;
}

UTL_IDEUnsignedSiteData *UTL_IDEData::
GetUnsignedData(int index)
{
  if ((Type == SV_UINT) && (index >= 0) && (index < NumSites))
	return (UTL_IDEUnsignedSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (UTL_IDEUnsignedSiteData *)Arr[0].dref();
    return NULL;
}

const UTL_IDEUnsignedSiteData *UTL_IDEData::
GetUnsignedData(int index) const
{
  if ((Type == SV_UINT) && (index >= 0) && (index < NumSites))
	return (const UTL_IDEUnsignedSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (const UTL_IDEUnsignedSiteData *)Arr[0].dref();
    return NULL;
}

UTL_IDEFloatSiteData *UTL_IDEData::
GetFloatData(int index)
{
  if ((Type == SV_FLOAT) && (index >= 0) && (index < NumSites))
	return (UTL_IDEFloatSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (UTL_IDEFloatSiteData *)Arr[0].dref();
    return NULL;
}

const UTL_IDEFloatSiteData *UTL_IDEData::
GetFloatData(int index) const
{
  if ((Type == SV_FLOAT) && (index >= 0) && (index < NumSites))
	return (const UTL_IDEFloatSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (const UTL_IDEFloatSiteData *)Arr[0].dref();
    return NULL;
}

UTL_IDEBoolSiteData *UTL_IDEData::
GetBoolData(int index)
{
  if ((Type == SV_BOOL) && (index >= 0) && (index < NumSites))
	return (UTL_IDEBoolSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (UTL_IDEBoolSiteData *)Arr[0].dref();
    return NULL;
}

const UTL_IDEBoolSiteData *UTL_IDEData::
GetBoolData(int index) const
{
  if ((Type == SV_BOOL) && (index >= 0) && (index < NumSites))
	return (const UTL_IDEBoolSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (const UTL_IDEBoolSiteData *)Arr[0].dref();
    return NULL;
}

UTL_IDEStringSiteData *UTL_IDEData::
GetStringData(int index)
{
  if ((Type == SV_STRING) && (index >= 0) && (index < NumSites))
	return (UTL_IDEStringSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (UTL_IDEStringSiteData *)Arr[0].dref();
    return NULL;
}

const UTL_IDEStringSiteData *UTL_IDEData::
GetStringData(int index) const
{
  if ((Type == SV_STRING) && (index >= 0) && (index < NumSites))
	return (const UTL_IDEStringSiteData *)Arr[index].dref();
  if (Config == SV_SCALAR_S) 
	return (const UTL_IDEStringSiteData *)Arr[0].dref();
    return NULL;
}

void UTL_IDEData::
SetupData(int nsites, SV_TYPE type)
{
    SetValid(false); 
    Zap();
    NumSites = nsites;
    Type = type;
}

void UTL_IDEData::
SetupData(int nsites, SV_TYPE type, SV_CONFIG cfg, int nelems)
{
    SetupData(nsites,type);
    if (nelems > 0)
    {
        int nbytes = UTL_IDE_GetDataSize(Type)*nelems;
	Config = cfg;
        switch(cfg) {
            case SV_SCALAR_S:
            case SV_ARRAY_S1D:
            case SV_ARRAY_S2D:
            case SV_ARRAY_S3D:
            case SV_LIST_S:
            {
                void *data = NULL;
                int *dims = NULL;
                BaseSharedObject *obj = AllocVarStorage(Type, NO_SITES, nbytes, data, dims);
                if ((obj != NULL) && (data != NULL) && (dims != NULL))
                {
                    Arr[0] = *obj;
                    SetValid(true);
                }
            }
            break;
            case SV_SCALAR_M:
            case SV_ARRAY_M1D:
            case SV_ARRAY_M2D:
            case SV_ARRAY_M3D:
            case SV_LIST_M:
            {
                int si = 0;
                for (int sn = SITE_1; sn < MAX_SUPPORTED_SITES; sn++) {
                    SITE site = SITE(sn);
                    void *data = NULL;
                    int *dims = NULL;
                    BaseSharedObject *obj = AllocVarStorage(Type, site, nbytes, data, dims);
                    if ((obj != NULL) && (data != NULL) && (dims != NULL))
                        Arr[si++] = *obj;
                    SetValid(true);
                }
            }
            break;
            case SV_CONFIG_NONE:
            default:
               break;
        }
    }
}

void UTL_IDEData::
SendCommand(UTL_IDE_TASK task)
{
    //fprintf ( stderr, "UTL_IDEData::SendCommand(task=%d) handle=%g\n", (int)task, (double)GetHandle() );
    if (task != UTL_IDE_NO_TASK)
	SetTask(task);
    switch(Task) {
	case UTL_IDE_READ_VAR:
	case UTL_IDE_WRITE_VAR:
    	    EV_MsgToGhost(EXEC_UNISON_IDE, this, TRUE);
	    break;
        case UTL_IDE_READ_VAR_ASYNC:  // try it async
    	case UTL_IDE_WRITE_VAR_ASYNC:
    	    EV_MsgToGhost(EXEC_UNISON_IDE, this, TRUE);	// This cannot be async as the overall engine will change this class at the same time utlrt is trying to use it. Bad design
	    break;
    	case UTL_IDE_EXIT_SERVICE:
	    EV_Command(EXEC_CONTINUE);
	    break;
    	case UTL_IDE_DCV_COMPILE_FINISHED:
    	    EV_MsgToGhost(UNLOAD_UDS_LIBRARY, this, TRUE);
    	    break;
	default:
	    break;
    }
      //fprintf ( stderr, "UTL_IDEData::SendCommand(%d) Task=%d done\n", (int)task, (int)Task );
}

void UTL_IDEData::
Execute()
{
    //fprintf ( stderr, "UTL_IDEData::Execute() Task=%d, handle=%g\n", (int)Task, (double)GetHandle() );
    switch(Task) {
    	case UTL_IDE_READ_VAR:
    	case UTL_IDE_READ_VAR_ASYNC:
	    ReadVar();
	    break;
    	case UTL_IDE_WRITE_VAR:
    	case UTL_IDE_WRITE_VAR_ASYNC:
	    WriteVar();
	    break;
    	case UTL_IDE_EXIT_SERVICE:
	default:
	    break;
    }
    //fprintf ( stderr, "UTL_IDEData::Execute() done\n" );
}


void UTL_IDEData::
ReadVar()
{
    if (!VarPtr)
        return;
    //  fprintf ( stderr, "UTL_IDEData::ReadVar() VarPtr = %X\n", VarPtr );
    SetValid(false);
    Zap();
    const utl_SVHdr &hd = UTL_SV_Helpers::GetHeader(*VarPtr);

    if ( !hd.IsValid() ) // add check for valid HD 150224
      return;

    Type = hd.RD.Type;
    Config = hd.RD.Cfg;

//      fprintf ( stderr, "UTL_IDEData::ReadVar() type=%d, config=%d sites=%d\n", 
//        (int)Type, (int)Config, NumSites );

    switch(hd.RD.Cfg) {
	case SV_SCALAR_S:
	case SV_ARRAY_S1D:
	case SV_ARRAY_S2D:
	case SV_ARRAY_S3D:
	case SV_LIST_S:
	{
    	    int nbytes = UTL_GetVirtualMemorySize(hd);
	    if (nbytes > 0) {
		void *data = NULL;
		int *dims = NULL;
		BaseSharedObject *obj = AllocVarStorage(Type, NO_SITES, nbytes, data, dims);
		if ((obj != NULL) && (data != NULL) && (dims != NULL)) {
		    Arr[0] = *obj;
		    UTL_GetVirtualMemory(hd, data, nbytes);
		    UTL_GetDimensionSizes(hd, dims, UTL_IDE_NUM_DIMS);
		}
	    }
	    NumSites = 1;
	}
	break;
	case SV_SCALAR_M:
	case SV_ARRAY_M1D:
	case SV_ARRAY_M2D:
	case SV_ARRAY_M3D:
	case SV_LIST_M:
	{
	    int si = 0;
	    for (int sn = SITE_1; sn < MAX_SUPPORTED_SITES; sn++) {
		SITE site = SITE(sn);
    	    	int nbytes = UTL_GetVirtualMemorySize(hd, site);
		if (nbytes > 0) {
		    void *data = NULL;
		    int *dims = NULL;
		    BaseSharedObject *obj = AllocVarStorage(Type, site, nbytes, data, dims);
		    if ((obj != NULL) && (data != NULL) && (dims != NULL)) {
		    	Arr[si++] = *obj;
		    	UTL_GetVirtualMemory(hd, site, data, nbytes);
		    	UTL_GetDimensionSizes(hd, site, dims, UTL_IDE_NUM_DIMS);
		    }
		}
	    }
	    NumSites = si;
	}
	break;
	case SV_CONFIG_NONE:
	default:
	   break;
    }
    SetValid(true);
    // fprintf ( stderr, "UTL_IDEData::ReadVar() end Sites=%d\n", NumSites );
}

void UTL_IDEData::
WriteVar()
{
    if (!VarPtr)
        return;
    //fprintf ( stderr, "UTL_IDEData::WriteVar() starts for handle %g\n", (double)GetHandle() );
    //SetValid(false);
    //Zap();
    utl_SVHdr &hd = UTL_SV_Helpers::GetHeader(*VarPtr);
    Type = hd.RD.Type;
    Config = hd.RD.Cfg;
    // fprintf ( stderr, "UTL_IDEData::WriteVar() type=%d, config=%d sites=%d, handle=%g\n", 
    // (int)Type, (int)Config, NumSites, (double)GetHandle() );
    switch(hd.RD.Cfg) {
	case SV_SCALAR_S:
	case SV_ARRAY_S1D:
	case SV_ARRAY_S2D:
	case SV_ARRAY_S3D:
	case SV_LIST_S:
	{
    	    int nbytes = UTL_GetVirtualMemorySize(hd);
	    if (nbytes > 0) {
		UTL_IDEVarSiteDataParent *obj = (UTL_IDEVarSiteDataParent*)Arr[0].dref();
		if (obj) {
		  void * data = obj -> GetDataPtr();
		  int * dims = obj -> GetDims();
		  if ((data != NULL) && (dims != NULL)) {
		    UTL_SetVirtualMemory(hd, data, nbytes);
		  }
		}
	    }
	}
	break;
	case SV_SCALAR_M:
	case SV_ARRAY_M1D:
	case SV_ARRAY_M2D:
	case SV_ARRAY_M3D:
	case SV_LIST_M:
	{
	    int si = 0;
	    for (int sn = SITE_1; sn < NumSites; sn++) {
		SITE site = SITE(sn);
    	    	int nbytes = UTL_GetVirtualMemorySize(hd, site);
		if (nbytes > 0) {
                    UTL_IDEVarSiteDataParent *obj = (UTL_IDEVarSiteDataParent*)Arr[si++].dref();
		    if (obj)
		      {
			void * data = obj -> GetDataPtr();
			int * dims = obj -> GetDims();
			if ((data != NULL) && (dims != NULL)) {
			  UTL_SetVirtualMemory(hd, site, data, nbytes);
			}
		      }
		}
	    }
	}
	break;
	case SV_CONFIG_NONE:
	default:
	   break;
    }
    SetVarPtr(NULL);
    //SetValid(true);
    //fprintf ( stderr, "UTL_IDEData::WriteVar() end Sites=%d, handle=%g\n", NumSites, (double)GetHandle() );
}


