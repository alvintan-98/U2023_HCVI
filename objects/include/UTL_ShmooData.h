#pragma once
// Support header for ShmooData uipc and OA interaction
namespace UTL { class Shmoo; }
namespace LTXC { namespace Uipc { class Object; } };
namespace LTXC
{
    namespace ObjectAccess
    {
        namespace ShmooData
        {
            void RegisterCallback(LTXC::Uipc::Object const &);
            void UnregisterCallback(LTXC::Uipc::Object const &);
        }
    }
}