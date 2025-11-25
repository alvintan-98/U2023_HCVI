#include "TestToolDebugSessionImpl.h"
#include "uipc/Serialize.h"
#include <sstream>

LTXC::Uipc::SVs::BasicVar TestToolDebugSessionImpl::get(std::string &&input)
{
    std::istringstream strm(input);
    uint64_t address;
    strm >> std::hex >> address; 
    return LTXC::MakeUipc(*(UTL::BasicVar*)(address));
}

