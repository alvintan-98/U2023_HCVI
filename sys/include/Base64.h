#include <string>
#include <vector>


namespace LTXC
{
namespace Base64
{
    std::string encodeUrl(const uint8_t *in, size_t len);

    std::vector<uint8_t> decodeUrl(const std::string &in);
}
}
