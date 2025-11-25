#pragma once
namespace LTXC
{
    template<class T>
    inline std::string GetTemplateTypeName(bool includeNamespaces = true)
    {
        std::string name = __PRETTY_FUNCTION__;
        auto pos = name.find('=');
        std::string ret = name.substr(pos+2,name.length() - (pos+3));
        if (!includeNamespaces)
        {
            auto colonPos = ret.find_last_of(':');
            if (colonPos != std::string::npos)
                ret = ret.substr(colonPos+1);
        }
        return ret;
    }
}
