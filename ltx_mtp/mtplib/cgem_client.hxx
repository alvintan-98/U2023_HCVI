/******************************************************************
 *		Copyright 2010, LTX-Credence Corporation
 *
 *	Author: Jim Panopulos
 *	gem_client.hxx
 *
 *
 *      10-31-2012  Jim Panopulos  Created.
 *
 ******************************************************************/
#ifndef CGEM_CLIENT_HXX
#define CGEM_CLIENT_HXX
#include "include/sock_ipc.hxx"
#include <evxa/EVX_Types.hxx>
#include <string>
#include <vector>


//class GEM_CLIENT
//	This class is the client side of the gem RPC.
//	The methods send out the various commands and the
//	associated data to the server
//
class CGEM_CLIENT
{
private:

    SOCK_IPC *sipc; // this is the connection to faproc
    int hd;
    IPC_MSG msg;
    int dest;
    std::string testername;
    

    // The following members are not implemented!
    CGEM_CLIENT();
    CGEM_CLIENT(const CGEM_CLIENT&);
    CGEM_CLIENT& operator=(const CGEM_CLIENT&);

    // private functions
    void wait_for_reply(WORD expected_reply_cmd, STS &sts);
    void msg_command(const WORD &command, STS &sts);
    void deleteRecipeList();
    void createRecipeList(int num_recipe);
    

public:
    CGEM_CLIENT(char *testerName, int headNum, STS &sts);
    ~CGEM_CLIENT();

    void GetStatus(EVX_GemStatus &result, STS &sts);
    void GetRecipeList(std::vector<std::string> &recipeList, EVX_GemStatus &result, STS &sts);
    void UploadRecipe(const std::string &pcPPID, EVX_GemStatus &result, STS &sts);
    void DownloadRecipe(const std::string &pcPPID, EVX_GemStatus &result, STS &sts);
    void CreateRecipe(const std::string &pcPPID, const std::string &pcPPBody, EVX_GemStatus &result, STS &sts);
    void DeleteRecipe(const std::string &pcPPID, EVX_GemStatus &result, STS &sts);
    void LoadRecipe(const std::string &pcPPID, EVX_GemStatus &result, STS &sts);
    void OpenRecipe(const std::string &pcPPID, std::string &strPath, EVX_GemStatus &result, STS &sts);
    void CloseRecipe(const std::string &pcPPID, const std::string &strPath, EVX_GemStatus &result, STS &sts);
    void GetLinkState(EVX_GemLinkState &result, STS &sts);
    void GetDefaultLinkState(EVX_GemLinkState &result, STS &sts);
    void GetControlState(EVX_GemControlState &result, STS &sts);
    void GetDefaultControlState(EVX_GemControlState &result, STS &sts);
    void GetSpoolState(EVX_GemSpoolState &result, STS &sts);
    void SetLinkState(const bool blEnabled, EVX_GemStatus &result, STS &sts);
    void SetDefaultLinkState(const bool blEnabled, EVX_GemStatus &result, STS &sts);
    void SetControlState(const EVX_GemControlState controlState, EVX_GemStatus &result, STS &sts);
    void SetDefaultControlState(const EVX_GemControlState controlState, EVX_GemStatus &result, STS &sts);
    void SendMsgToHost(const std::string &pcMessage, EVX_GemStatus &result, STS &sts);
    void AckMsgReceived(EVX_GemStatus &result, STS &sts);

}; // class GEM_CLIENT

#endif  //GEM_CLIENT_HXX
