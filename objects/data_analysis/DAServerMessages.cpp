#include <primitives.h>
#include <ev_timer.hxx>
#include <rtm.hxx>
#include <UTLErrorHandler.hxx>

#include <utl_PlotWS.h>
#include <BIFGroupRegistry.h>
#include <DAMessageClasses.h>
#include <UnisonGlobals.h>
#include <BasicVarInterface.h>
#include <ExternalVarSupport.h>
#include <ExternalVarSerializeSupport.h>
#include <templates/Traits.h>
#include <boost/unordered_map.hpp>
#include <boost/serialization/map.hpp>
#include <functional>
#include <cosmlib/socket/Socket.h>
#include <stdexcept>
#include <DASyntaxMode.h>
using namespace LTXC::Cosmos;
using namespace UTL;
using namespace boost::archive;
using namespace std;
char outbuf[1024];

class SentDataRecord
{
private:
    BasicVar value; // the stored value
public:
    SentDataRecord ();
    SentDataRecord (BasicVar value_arg) : value(value_arg) {};
    const BasicVar GetValue() { return value; }
    void SetValue (BasicVar value_arg) { value = value_arg; }
};

class SentDataCache
{
    static int current_handle;
    static map <int, SentDataRecord*> cache;

public:
    static void ClearCache()
    {
        for (map <int, SentDataRecord*>::iterator cacheIter = cache.begin(); 
              cacheIter != cache.end(); cacheIter++)
            if (cacheIter->second)
                delete cacheIter->second;
        cache.erase (cache.begin(), cache.end());
    }
    static int AddRecord () { 
        cache[++current_handle] = new SentDataRecord (); 
        return current_handle;
    }
    static int AddRecord (BasicVar value) { 
        cache[++current_handle] = new SentDataRecord (value); 
        return current_handle; 
    }
    static void RemoveRecord (int handle)
    {
        if (cache.count(handle) > 0 && cache[handle])
            delete cache[handle];
        cache.erase(handle);
    }
    static bool RecordExists (int handle) { return (cache.count(handle) > 0 && cache[handle]->GetValue().Valid()); }
    static BasicVar GetDataValue (int handle)
    {
        if (cache.count(handle) > 0)
            return cache[handle]->GetValue();
        return UTL_VOID;
    }
    static int SetDataValue (int handle, BasicVar value)
    {
        if (cache.count(handle) > 0)
        {
            cache[handle]->SetValue(value);
            return handle;
        }
        else
            return -1;
    }
};

int SentDataCache::current_handle = 0;
map<int, SentDataRecord*> SentDataCache::cache;
void DAClearDataCache() { SentDataCache::ClearCache(); }

BasicVar GenerateTabularThumbData (BasicVar ot)
{
    BasicVar rval = UTL_VOID;
    return rval;
}

BasicVar GeneratePlotThumbData (BasicVar ot)
{
    BasicVar rval = UTL_VOID;
    return rval;
}

void DASVGetStuffData (DASVGetResponseMsg &msg, int DataFlags, BasicVar ot)
{
    bitset<MaxDataTypes> mask(0);

    // Execute plug-ins here if requested




    for (int type = 0; type < MaxDataTypes; type++)
    {
        if (DataFlags & (0x1 << type))
        {
            if (mask.test(FullData)) // if we have full data, we don't need thumbnails
                break;
            BasicVar thumbData;
            switch (type)
            {
            case FullData:         thumbData = ot; break;
            case TabularThumbData: thumbData = GenerateTabularThumbData (ot); break;
            case PlotThumbData:    thumbData = GeneratePlotThumbData (ot); break;
            }
            if (thumbData.Valid()) // if we got valid thinned data, use it
            {
                msg.var[type] = thumbData;
                mask.set(type);
            }
            else                   // else set the full data
            {
                msg.var[FullData] = ot;
                mask.set(FullData);
            }
        }
    }
    msg.mask = (DataTypeMask)mask.to_ulong();
}

//
// This function handles SV Get requests. It can be invoked by either Totalview or a socket request.
const char * DASVGet (const BasicVar *var, DAResponseMessageHdr msgHdr, DASVGetResponseMsg msg, int CacheHandle, int DataFlags, int port, bool getFromCache, bool fromSocket = false)
{
    double start = ev_GetTime();
    try
    {
        outbuf[0]='\0';
 
        BasicVar emptyVar;
        if (var == NULL)
            var = &emptyVar;
        const BasicVar & value = *var;

        if (getFromCache)
        {   // send data from the cache
            if (SentDataCache::RecordExists (msg.CacheHandle))
            {
                msg.msg_status = DAMsgDataFromCache; // out-of-context cached value
            }
            else
                msg.msg_status = DAMsgCacheInvalid; // out-of-context cached value
        }
        else if (value.Valid()) 
        {   // passed in SV handle is valid, requested SV is in context
            BasicVar cacheBv = SentDataCache::GetDataValue (CacheHandle);

            const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr&>(value);
            const utl_StdHdr & cachehd = reinterpret_cast<const utl_StdHdr&>(cacheBv);

            bool cacheDataSame = false;


            if (CacheHandle >= 0)
            {
                if (msg.ptr == NULL) // SV cache check
                    cacheDataSame = (SentDataCache::RecordExists(CacheHandle) && hd.RD.GetPtr() == cachehd.RD.GetPtr() && hd.RD.Type == cachehd.RD.Type && hd.RD.Cfg == cachehd.RD.Cfg);
                else // primitive cache check
                    cacheDataSame = (SentDataCache::RecordExists(CacheHandle) && hd.RD.Type == cachehd.RD.Type && hd.RD.Cfg == cachehd.RD.Cfg && value == cacheBv);
            }
            if (!cacheDataSame)
            {   // send new data
                if (msg.CacheHandle < 0)
                    msg.CacheHandle = SentDataCache::AddRecord (value);
                else
                    msg.CacheHandle = SentDataCache::SetDataValue (msg.CacheHandle, value);

                DASVGetStuffData (msg, DataFlags, value); // stuff requested types into the var array
                msg.msg_status = DAMsgNewDataAvailable;   // fresh value
            }
            else
            {
                msg.msg_status = DAMsgDataUnchanged; // no change to value
            }
        }
        else // value is out of context
        {
            if (msg.msg_status == DAMsgUnknown) // if we haven't set it yet
            msg.msg_status = fromSocket ? DAMsgFailedStatus : DAMsgOutOfContext; // if fromSocket, it was deleted, else out-of-context for debugger, no update
        }

        Socket *socket = new Socket("localhost", port);
        if (!socket)
              throw std::runtime_error ("Socket is NULL, should never happen");
        {   // make sure that binary_oarchive goes out of scope before the socket
            binary_oarchive oa(*socket);
            oa << msgHdr;
            oa << msg;
        }
        delete socket;
    }
    catch (std::exception &e)
    {
        const char *funcName = "DASVGet Exception:";
        ostringstream errMsg;
        errMsg << funcName << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
        sprintf (outbuf, "DASVGet:%s", errMsg.str().c_str());
    }
    return outbuf;
}

template<class T, UTL::SV_TYPE TYPE>
struct PrimitiveConvert
{
    static void execute(BasicVar & bv, void * iptr, int dim1, int dim2)
    {
        T * ptr = static_cast<T*>(iptr);
        if (dim2 <= 0)
        {
            if (dim1 <= 0)
            {
                const UTL::SV_CONFIG CFG = SV_SCALAR_S;
                typedef sv_traits::types<TYPE,CFG> TYPES;
                typedef typename TYPES::external_type EXT;
                bv = EXT(*ptr);
            }
            else
            {
                // SV_ARRAY_S1D
                const UTL::SV_CONFIG CFG = SV_ARRAY_S1D;
                typedef sv_traits::types<TYPE,CFG> TYPES;
                typedef typename TYPES::external_type EXT;
                typedef typename TYPES::data_type DT;

                EXT temp(dim1);
                DT * start = NULL, * end = NULL;
                if (UTL_SV_Helpers::GetPointers(temp,start,end))
                {
                    std::copy(ptr, ptr + (end - start), start);
                    bv = temp;
                }
                else
                    bv = UTL::UTL_VOID;
            }
        }
        else
        {
            // SV_ARRAY_S2D
            const UTL::SV_CONFIG CFG = SV_ARRAY_S2D;
            typedef sv_traits::types<TYPE,CFG> TYPES;
            typedef typename TYPES::external_type EXT;
                typedef typename TYPES::data_type DT;

            EXT temp(dim1,dim2);
            DT * start = NULL, * end = NULL;
            if (UTL_SV_Helpers::GetPointers(temp,start,end))
            {
                std::copy(ptr, ptr + (end - start), start);
                bv = temp;
            }
            else
                bv = UTL::UTL_VOID;
        }
    }

};

typedef std::function<void (BasicVar & bv, void * ptr, int dim1, int dim2)> callback_func_type;
typedef boost::unordered_map<std::string,callback_func_type> callback_map_type;

callback_map_type initCallbacks()
{
    //using namespace std::placeholders;
    callback_map_type _map;
    _map["int"]             = &PrimitiveConvert<int,         UTL::SV_INT   >::execute;
    _map["unsigned int"]    = &PrimitiveConvert<unsigned,    UTL::SV_UINT  >::execute;
    _map["bool"]            = &PrimitiveConvert<bool,        UTL::SV_BOOL  >::execute;
    _map["float"]           = &PrimitiveConvert<float,       UTL::SV_FLOAT >::execute;
    _map["double"]          = &PrimitiveConvert<double,      UTL::SV_FLOAT >::execute;
    _map["$string const *"] = &PrimitiveConvert<const char *,UTL::SV_STRING>::execute;
    _map["$string *"]       = &PrimitiveConvert<const char *,UTL::SV_STRING>::execute;
    return _map;
}
callback_map_type callbackMap = initCallbacks();

void GetDimensionsAndTypeFromString(std::string input, std::string &type, int &dim1, int &dim2)
{
    dim1 = 0;
    dim2 = 0;
    type = "";
    size_t brackPos = input.find('[');
    if (brackPos != std::string::npos)
    {
        type = input.substr(0,brackPos);

        size_t endBrack = input.find(']', brackPos);
        dim1 = atoi(input.substr(brackPos+1,endBrack-1).c_str());
        if (input.size() > endBrack+1)
        {
            brackPos = input.find('[',endBrack);
            if (brackPos != std::string::npos)
            {
                endBrack = input.find(']', brackPos);
                if (input.size() <= endBrack+1)
                    dim2 = atoi(input.substr(brackPos+1,endBrack-1).c_str());
            }
        }
    }
    else
        type = input;
}


// NOTE:  This function is called from TotalView/GDB.  Do NOT remove.  SPR 161280 RM 04/12/2016
extern "C" const char * DASVRequestData (int MessageHandle, bool isUnisonVar, int dataFlags, int port, bool getFromCache, int cacheHandle, const char * ctype, const char * size, void * ptr)
{
    DAResponseMessageHdr msgHdr(MessageHandle, DASVGetRequestType);
    DASVGetResponseMsg msg;

	// The following block is used to dereference a GlobalSV to the SV within it so it is supported on the Plot. The information
	// available in the ctype is the derived class so only the beginning of the naming can be used. To compensate the size of
	// the class is used just in case another object starting with "struct UTL::Global" comes along.
    string ctypeString = ctype ? ctype : "";
    if ((ctype != NULL) && (ptr != NULL) && (ctypeString.find("UTL::Global") != string::npos) && (size != NULL) && (strcmp(size, "4 bytes") == 0))
    {
	const BasicVar &SV = ((const BaseGlobalVar *)ptr) -> GetValue();
	void *new_ptr = (void *)(&SV);
	msg.ptr = new_ptr;
	msg.ctype = "BasicVar";
	msg.size = "";
	return DASVGet((BasicVar *)new_ptr, msgHdr, msg, cacheHandle,dataFlags,port,getFromCache);
    }
    if (isUnisonVar || ptr == NULL)
    {
        msg.ptr = ptr;
        msg.ctype = "BasicVar";
        msg.size = "";
        return DASVGet((BasicVar *)ptr, msgHdr, msg, cacheHandle,dataFlags,port,getFromCache);
    }
    else
    {
        msg.ptr = ptr;
        msg.ctype = ctype;
        msg.size = size;
        BasicVar bv;

        std::string typeStr = ctype;

        int dim1 = 0, dim2 = 0;
        std::string type;
        GetDimensionsAndTypeFromString (typeStr, type, dim1, dim2);
        if (type == "$string const *" || type == "$string *")
            msg.ptr = NULL; // don't allow writes to const char *
        callback_map_type::iterator it = callbackMap.find(type);
        if (it == callbackMap.end())
        {
            msg.msg_status = DAMsgUnsupportedType; // dunno what this is
            return DASVGet(NULL, msgHdr, msg,cacheHandle,dataFlags,port,getFromCache);
        }

        it->second(bv,ptr,dim1,dim2);
        return DASVGet(&bv, msgHdr, msg,cacheHandle,dataFlags,port,getFromCache);

    }
}

//
// This function handles SV Get requests that came in via socket.
void DASVGetRequestHandler (DARequestMessageHdr &header, binary_iarchive &ia)
{
    DASVGetRequestMsg request;
    ia >> request;
    DAResponseMessageHdr msgHdr(header.RequestHandle, DASVGetRequestType);
    DASVGetResponseMsg msg;
    const UTL::BasicVar & bv = utl_DataPlot::GetData(request.hd);
    DASVGet (&bv, msgHdr, msg, request.CacheHandle, request.mask, header.port, request.getFromCache, true);
}

template <class PtrType, class SVPrim>
bool
CopySVDataToPointer (const BasicVar & var, PtrType *ptr, int dim1, int dim2)
{
    if (!var.Valid())
        throw std::runtime_error ("var invalid");

    if (!ptr)
        throw std::runtime_error ("void pointer");

    int ndim,count1,count2,count3;
    UTL::SV_TYPE type;
    UTL::SV_CONFIG cfg;
    if (!UTL_SV_Helpers::GetVarSetup(var, type, cfg, ndim, count1, count2, count3))
        throw std::runtime_error ("var invalid");

    if (cfg == UTL::SV_SCALAR_S && count1 == 1 && count2 == dim2)
    {
        if (dim1 != 0 && dim1 != 1)
            throw std::runtime_error ("dimensions don't match");
    }
    else if (count1 != dim1 || count2 != dim2)
        throw std::runtime_error ("dimensions don't match");

    int expected_size = 1 * ((dim1 == 0) ? 1 : dim1) * ((dim2 == 0) ? 1 : dim2);

    const SVPrim *s, *e;
    UTL_SV_Helpers::GetPointers (var, s, e);

    if (expected_size != (e-s))
        throw std::runtime_error ("sizes don't match");

    for (int index = 0; index < expected_size; index++)
        ptr[index] = (PtrType)s[index];

    return true;
}

void DASVSetRequestHandler (DARequestMessageHdr &header, binary_iarchive &ia)
{
    DASVSetRequestMsg request;
    DAResponseMessageHdr msgHdr(header.RequestHandle, DASVSetRequestType);
    DASVSetResponseMsg msg;
    ia >> request;
    if (request.ctype != "BasicVar") // if the type is not BasicVar, it's a primitive set request
    {
        try
        {
            int dim1 = 0, dim2 = 0;
            std::string type;
            GetDimensionsAndTypeFromString (request.ctype, type, dim1, dim2);
            if (type == "int")               CopySVDataToPointer<int,int> (request.var, (int*)request.ptr, dim1, dim2);
            else if (type == "unsigned int") CopySVDataToPointer<unsigned int,unsigned int> (request.var, (unsigned int*)request.ptr, dim1, dim2);
            else if (type == "bool")         CopySVDataToPointer<bool,bool> (request.var, (bool*)request.ptr, dim1, dim2);
            else if (type == "float")        CopySVDataToPointer<float,double> (request.var, (float*)request.ptr, dim1, dim2);
            else if (type == "double")       CopySVDataToPointer<double,double> (request.var, (double*)request.ptr, dim1, dim2);
            else
                throw std::runtime_error ("type not supported");
            msg.msg_status = DAMsgSuccess;
        }
        catch (std::exception &e)
        {
            msg.msg_status = DAMsgFailedStatus;
        }
    }
    else if (request.ptr)
    {
        BasicVar *dstVar = reinterpret_cast<BasicVar *>(request.ptr);
        if (dstVar && dstVar->Valid())
        {
            *dstVar = request.var;
            msg.msg_status = DAMsgSuccess;
        }
    }

    Socket *socket = new Socket("localhost", header.port);
    if (!socket)
          throw std::runtime_error ("Socket is NULL, should never happen");
    {   // make sure that binary_oarchive goes out of scope before the socket
     binary_oarchive oa(*socket);
     oa << msgHdr;
     oa << msg;
    }
     delete socket;
}

void DASVGetSyntaxModeList (DARequestMessageHdr &header, binary_iarchive &ia)
{
    try
    {
        DASyntaxModeListRequestMsg request;
        ia >> request;

        DAResponseMessageHdr msgHdr(header.RequestHandle, DASyntaxModeListRequestType);
        DASyntaxModeListResponseMsg msg;
        if (DASyntaxModeRegistry == NULL)
            DASyntaxModeRegistry = new SyntaxModeRegistry;

        if (!DASyntaxModeRegistry)
            throw std::runtime_error ("SyntaxModeRegistry is NULL, should never happen");

        DASyntaxModeRegistry->Update();

        if (request.transaction_count < DASyntaxModeRegistry->GetTransactionCount())
        {
            msg.msg_status = DAMsgNewDataAvailable;
            msg.smr = *DASyntaxModeRegistry;
        } 
        else
            msg.msg_status = DAMsgDataUnchanged;


        Socket *socket = new Socket("localhost", header.port);
        if (!socket)
             throw std::runtime_error ("Socket is NULL, should never happen");
        {   // make sure that binary_oarchive goes out of scope before the socket
         binary_oarchive oa(*socket);
         oa << msgHdr;
         oa << msg;
        }
         delete socket;
    }
    catch (std::exception &e)
    {
        const char *funcName = "DASVGetSyntaxModeList Exception:";
        ostringstream errMsg;
        errMsg << funcName << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
    }
}

void DASyntaxModeOperation (DARequestMessageHdr &header, binary_iarchive &ia)
{
    try
    {
        DASyntaxModeOperationRequestMessage request;
        ia >> request;

        DAResponseMessageHdr msgHdr(header.RequestHandle, DASyntaxModeListRequestType);
        DASyntaxModeOperationResponseMessage msg;

        bool rval = true;
        switch (request.op)
        {
        case DASyntaxModeDeletePlot:  
            {
            DataPlot plot(request.SyntaxModePlotHandle);
            rval = plot.IsInFinder();
            if (rval)
                plot.ResetPlot();
            break;
            }
        case DASyntaxModeDeleteWorkspace: 
            {
            utl_BasePlotHolder *ws = utl_BasePlotHolder::GetWorkspacePtr(request.SyntaxModeWorkspaceHandle);
            rval = (ws != NULL);
            if (ws)
                ws->SetShowInFinder(false);
            break;
            }
        case DASyntaxModeNoOperation:     
        default:
            rval = true;
        }
        if (rval)
            msg.msg_status = DAMsgSuccess;
        else
            msg.msg_status = DAMsgFailedStatus;

        Socket *socket = new Socket("localhost", header.port);
        if (!socket)
              throw std::runtime_error ("Socket is NULL, should never happen");
        {   // make sure that binary_oarchive goes out of scope before the socket
         binary_oarchive oa(*socket);
         oa << msgHdr;
         oa << msg;
        }
         delete socket;
    }
    catch (std::exception &e)
    {
        const char *funcName = "DASyntaxModeOperation Exception:";
        ostringstream errMsg;
        errMsg << funcName << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
    }
}



//
// Entry function for server messages. This gets called from
// the main_thread select loop
bool DA_MessageHandler(int sock_fd)
{
    try
        {
        DARequestMessageHdr header;
        if (sock_fd == -1)
            throw std::runtime_error ("Illegal socket id");

        Socket sock(sock_fd);                   // iostream reading from socket
        if (sock.rdbuf()->in_avail() == 0)     // no data on socket
            throw std::runtime_error ("Socket disconnected");

        SharedMemory::lock shmLock; // acquire the semaphore
        while (sock.rdbuf()->in_avail() > 0 && !sock.fail())
        {
            binary_iarchive ia(sock);
            ia >> header;
            switch (header.type)
            {
            case DASVGetRequestType: DASVGetRequestHandler (header, ia); break;
            case DASVSetRequestType: DASVSetRequestHandler (header, ia); break;
            case DASyntaxModeListRequestType: DASVGetSyntaxModeList (header, ia); break;
            case DASyntaxModeOperationRequestType: DASyntaxModeOperation (header, ia); break;
            default: throw std::runtime_error ("Unknown DA request type.");
            }
        }
        if (sock.fail())
            throw std::runtime_error ("Error on socket stream");
    }
    catch (std::exception &e)
    {
        const char *funcName = "DA_MessageHandler Exception:";
        ostringstream errMsg;
        errMsg << funcName << e.what();
//        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
        return FALSE;
    }
    return TRUE;
}

