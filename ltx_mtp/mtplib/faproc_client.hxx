/******************************************************************
 *		Copyright 2010, LTX-Credence Corporation
 *
 *	Author: Jim Panopulos
 *	faproc_client.hxx
 *
 *
 *      04-27-2010  Jim Panopulos  Created.
 *
 ******************************************************************/
#ifndef faproc_client_HXX
#define faproc_client_HXX
#include "include/sock_ipc.hxx"
#include <evxa/EVX_Types.hxx>
#include <string>
#include <vector>
#include <memory>
#include <mutex>
#include <atomic>


//class FAPROC_CLIENT
//	This class is the client side of the faproc RPC.
//	The methods send out the various commands and the
//	associated data to the server
//
namespace LTXC {
    namespace Uipc { class RemoteServer; }
    namespace Uxi { class Famodule; }
}
class FAPROC_CLIENT
{
private:

    SOCK_IPC *sipc; // this is the connection to faproc
    int hd;
    IPC_MSG msg;
    int dest;
    std::string testername;

    // The following members are not implemented!
    FAPROC_CLIENT();
    FAPROC_CLIENT(const FAPROC_CLIENT&);
    FAPROC_CLIENT& operator=(const FAPROC_CLIENT&);

    void AttemptUxiConnection();
    bool can_connect_to_uxi_famodule();

    // private functions
    void wait_for_reply(WORD expected_reply_cmd, STS &sts);
    void msg_command(const WORD &command, STS &sts);

    std::mutex                                  uipcMutex;
    std::atomic<bool> usingUxi;
    std::shared_ptr<LTXC::Uipc::RemoteServer>   famoduleServerObj;
    std::shared_ptr<LTXC::Uxi::Famodule>       famoduleObj;

public:
    FAPROC_CLIENT(char *testerName, int headNum, STS &sts);
    virtual ~FAPROC_CLIENT();

    virtual void invoke(const std::string &command, STS &sts);
    virtual void invoke(const std::string &command, const unsigned int site, STS &sts);
    virtual void invoke(const std::string &command, const std::string &param, STS &sts);
    virtual void invoke(const std::string &command, const std::string &param, const unsigned int site, STS &sts);
    virtual void set(const std::string &token, const signed int value, STS &sts);
    virtual void set(const std::string &token, const signed int value, const unsigned int site, STS &sts);
    virtual void set(const std::string &token, const std::string &value, STS &sts);
    virtual void set(const std::string &token, const std::string &value, const unsigned int site, STS &sts);
    virtual void get(const std::string &token, std::string &value, STS &sts);
    virtual void get(const std::string &token, const unsigned int site, std::string &value, STS &sts);
    virtual void get(const std::string &token, signed int &value, STS &sts);
    virtual void get(const std::string &token, const unsigned int site, signed int &value, STS &sts);
    virtual void get_equipment_list(std::vector<std::string> &equipList, STS &sts);
    virtual void set_server_connection(const EVX_FAPROC_SERVER_CONNECTION connection, STS &sts);
    virtual void load_user_library(const std::string &libName, const int priority, STS &sts);
    virtual void unload_user_library(const std::string &libName, STS &sts);
    virtual void get_user_library_list(std::vector<std::string> &libList, STS &sts);
    virtual void send_command(const std::string &command, const std::string &s_param1, const unsigned int l_param2, const bool b_param3, STS &sts);

};   // class FAPROC_CLIENT

#endif // faproc_client_HXX

