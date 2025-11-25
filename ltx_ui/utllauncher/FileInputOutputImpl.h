#include "uxi/TesterHost.h"

class FileInputOutputImpl : public LTXC::Uii::FileInputOutputServant
{
public:
    FileInputOutputImpl(const std::string & path, LTXC::Uii::FileAccessFlag flag, int32_t mode);
    ~FileInputOutputImpl();

    virtual std::vector<uint8_t> Read(int64_t size) override;
    virtual void Write(std::vector<uint8_t> &&buffer) override;
    virtual void Close() override;

private:
    int fd;
};
