#pragma once
#include <string>
#include <stdexcept>

namespace stgcore
{
    enum class Privacy
    {
        Inherit,
        Public,
        Private
    };

    inline std::string to_string(Privacy privacy)
    {
        std::string rval;
        switch (privacy)
        {
            case Privacy::Inherit: return "Inherit";
            case Privacy::Public: return "Public";
            case Privacy::Private: return "Private";
            default: return "";
        }
    }

    inline Privacy privacy_from_string(const std::string& privacy)
    {
        if (privacy == "Inherit")
            return Privacy::Inherit;
        else if (privacy == "Public")
            return Privacy::Public;
        else if (privacy == "Private")
            return Privacy::Private;
        throw std::runtime_error((std::string(__PRETTY_FUNCTION__) + " unknown string.").c_str());
    }

    inline std::ostream& operator<< (std::ostream& out, Privacy privacy)
    {
        out << to_string(privacy);
        return out;
    }
}