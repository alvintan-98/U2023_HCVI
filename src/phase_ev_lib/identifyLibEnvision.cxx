// Provide library usage identification.
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include <iostream>
using namespace LTXC;
namespace {
    const char *libName="envision";
    class envisionIdentify {
        Cosmos::ThreadTagger tag;
        bool eFlg;
    public:
        envisionIdentify():
            eFlg(Cosmos::EnvAccess::getInt("UTL_IDENTIFY_LIBLOAD", 0))
        {
            if (tag)  tag<<"lib"<<libName<<".so loaded, this="<<this<<std::endl; // ProcessName and Id part of tagger filename
            if (eFlg) std::cout<<"lib"<<libName<<".so loaded, this="<<this
                               <<" Process="<<Cosmos::ProcessInfo::getProcessName()
                               <<" Pid="<<Cosmos::ProcessInfo::getProcessId()
                               <<std::endl;
        }
        ~envisionIdentify() {
            if (tag)  tag<<"lib"<<libName<<".so unloaded, this="<<this<<std::endl;
            if (eFlg) std::cout<<"lib"<<libName<<".so unloaded, this="<<this
                               <<" Process="<<Cosmos::ProcessInfo::getProcessName()
                               <<" Pid="<<Cosmos::ProcessInfo::getProcessId()
                               <<std::endl;
        }
    };
    envisionIdentify idSelf; // Trigger identify on library load / unload.
}
