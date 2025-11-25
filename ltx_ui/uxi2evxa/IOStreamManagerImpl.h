#include "uxi/idl/UxiIf.h"

//-----------------------------------------------------------------------------
//
// This class implements the IOStreamManager servant.
//
//-----------------------------------------------------------------------------

class IOStreamManagerImpl : public LTXC::Uxi::IOStreamManagerServant
{
public:
    IOStreamManagerImpl(const std::string&  testerName,
                        TestheadConnection* testheadConnection);
    virtual ~IOStreamManagerImpl();

    virtual void                                  AddClient(std::string&& ClientName, LTXC::Uxi::IOType Type, std::string&& Path) CLASS_MEMBER_OVERRIDE;
    virtual void                                  DeleteClient(std::string&& ClientName, LTXC::Uxi::IOType Type) CLASS_MEMBER_OVERRIDE;
    virtual std::vector<LTXC::Uxi::IOStreamSetup> GetClients() CLASS_MEMBER_OVERRIDE;
    virtual std::vector<LTXC::Uxi::StreamType>    GetStreams(std::string&& ClientName, LTXC::Uxi::IOType Type) CLASS_MEMBER_OVERRIDE;
    virtual void                                  SetStreams(std::string&& ClientName, LTXC::Uxi::IOType Type, std::vector<LTXC::Uxi::StreamType>&& Types) CLASS_MEMBER_OVERRIDE;
    virtual void                                  SetDatalogDataviewerDestination(int32_t /* DatalogIndex*/ , std::string &&/* DataviewerName*/ ) CLASS_MEMBER_OVERRIDE;
    virtual std::string                           GetDatalogDataviewerDestination(int32_t /* DatalogIndex*/ ) CLASS_MEMBER_OVERRIDE;
 
    //?? Move into the .cpp file
    static EV_IO_TYPE        UxiIoTypeEvxa(LTXC::Uxi::IOType uxiIO);
    static LTXC::Uxi::IOType EvxaIoTypeUxi(EV_IO_TYPE evxaIo);

    static std::vector<LTXC::Uxi::StreamType> EvxaStreamListUxi(long unsigned int streamList);
    static long unsigned int                  UxiStreamListEvxa(std::vector<LTXC::Uxi::StreamType> streams);

private:
    std::string         testerName;
    TestheadConnection* testheadConnection;
};
