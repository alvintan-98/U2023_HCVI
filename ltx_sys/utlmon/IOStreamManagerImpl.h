#pragma once

#include "uxi/UxiIf.h"

//-----------------------------------------------------------------------------
//
// This class implements the IOStreamManager servant.
//
//-----------------------------------------------------------------------------

class IOStreamManagerImpl : public LTXC::Uxi::IOStreamManagerServant
{
public:
    IOStreamManagerImpl(const std::string& testerName);
    ~IOStreamManagerImpl();

    // Callable from client processes
    virtual void AddClient(std::string &&ClientName, LTXC::Uxi::IOType Type, std::string &&Path) override;
    virtual void DeleteClient(std::string &&ClientName, LTXC::Uxi::IOType Type) override;
    virtual std::vector<LTXC::Uxi::IOStreamSetup> GetClients() override;
    virtual std::vector<LTXC::Uxi::StreamType> GetStreams(std::string &&ClientName, LTXC::Uxi::IOType Type) override;
    virtual void SetStreams(std::string &&ClientName, LTXC::Uxi::IOType Type, std::vector<LTXC::Uxi::StreamType> &&Types) override;
    virtual void SetDatalogDataviewerDestination(int32_t /* DatalogIndex*/ , std::string &&/* DataviewerName*/ ) override;;
    virtual std::string GetDatalogDataviewerDestination(int32_t /* DatalogIndex*/ ) override;;

private:
    void AddDefaultDataViewer(const std::string& testerName);

};


