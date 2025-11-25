#include "uxi/Uxi.h"
#include "uxi/UxiManager.h"
#include <mutex>
#include <condition_variable>

class ProgramSessionErrorCallback : public LTXC::Uxi::ErrorCallbackServant
{
public:
    ProgramSessionErrorCallback(LTXC::Uxi::UxiManager& manager);

    void Respond();
    void waitMessage();

protected:
    virtual void Message(LTXC::Uxi::TimestampData&&            Timestamp,
                         LTXC::Uxi::ErrorSeverity              Severity,
                         std::string&&                         Text,
                         std::vector<LTXC::Uxi::ErrorButton>&& Buttons,
                         int32_t                               SequenceNumber,
                         int32_t                               Module) override;

    LTXC::Uxi::UxiManager& manager;

private:
    std::vector<LTXC::Uxi::ErrorButton> buttons;
    int32_t                             sequenceNumber;
    bool                                respond;
    std::mutex                          messageMutex;
    std::condition_variable             condVar;
};
