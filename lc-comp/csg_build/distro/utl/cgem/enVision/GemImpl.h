#pragma once

#include "uxi/UxiIf.h"
#include <mutex>


//-----------------------------------------------------------------------------
//
// This class implements the Gem servant.
//
//-----------------------------------------------------------------------------

class GemImpl : public LTXC::Uxi::GemServant
{
public:
    GemImpl();
    ~GemImpl();

    // Callable from client processes

    virtual void AddRecipe(std::string &&PpId, std::string &&Body) override;
    virtual std::string GetRecipe(std::string &&PpId) override;
    virtual void DeleteRecipe(std::string &&PpId) override;
    virtual std::vector<std::string> GetRecipeList() override;
    virtual void AckMessageReceived(unsigned int MessageId) override;
    virtual void SendMessageToHost(std::string &&Message) override;
    virtual LTXC::Uxi::GemControlState GetControlState() override;
    void SetControlState(LTXC::Uxi::GemControlState State);
    LTXC::Uxi::GemControlState GetDefaultControlState();
    void SetDefaultControlState(LTXC::Uxi::GemControlState State);
    LTXC::Uxi::GemLinkState GetLinkState() override;
    void EnableLinkState(bool Enabled) override;
    LTXC::Uxi::GemLinkState GetDefaultLinkState() override;
    void EnableDefaultLinkState(bool Enabled) override;
    LTXC::Uxi::GemSpoolState GetSpoolState() override;
    //virtual bool IsLocal() override;

    static std::shared_ptr<GemImpl> const& instance();

private:
    std::mutex mtx;
};


