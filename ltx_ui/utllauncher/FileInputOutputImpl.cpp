#include "FileInputOutputImpl.h"
#include "TesterHostImpl.h"
#include <fcntl.h>
#include <unistd.h>

using namespace std;
using namespace LTXC::Uii;

namespace
{   
    int convertFlagToBits(FileAccessFlag flag)
    {
        if (flag == FileAccessFlag::Read)
            return O_RDONLY;
        if (flag == FileAccessFlag::Append)
            return O_WRONLY | O_CREAT | O_APPEND;
        if (flag == FileAccessFlag::Truncate)
            return O_WRONLY | O_CREAT | O_TRUNC;
        return 0;
    } 
}

FileInputOutputImpl::FileInputOutputImpl(const std::string &path, FileAccessFlag flag, int32_t mode)
{
    fd = open(path.c_str(), convertFlagToBits(flag), mode);
    if (fd < 0)
        throwErrno("Cannot open file " + path, errno);
}

FileInputOutputImpl::~FileInputOutputImpl()
{
    Close();
}

vector<uint8_t> FileInputOutputImpl::Read(int64_t size)
{
    vector<uint8_t> buffer(size);

    if ((size = read(fd, buffer.data(), size)) < 0)
        throwErrno("Cannot read from file", errno);

    buffer.resize(size);
    return buffer;
}

void FileInputOutputImpl::Write(vector<uint8_t> &&buffer)
{
    if (write(fd, &buffer[0], buffer.size()) < 0)
        throwErrno("Cannot write to file", errno);
}

void FileInputOutputImpl::Close()
{
    if (fd < 0)
        return;
    if (close(fd) < 0)
        throwErrno("Cannot close file", errno);
    fd = -1;
}
