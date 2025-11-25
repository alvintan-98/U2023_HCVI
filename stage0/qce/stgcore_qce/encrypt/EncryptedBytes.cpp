#include "EncryptedBytes.h"
#include "Encryption_AES256CTR.h"
#include <vector>
#include <boost/archive/iterators/base64_from_binary.hpp>
#include <boost/archive/iterators/binary_from_base64.hpp>
#include <boost/archive/iterators/transform_width.hpp>
#include <boost/utility/string_view.hpp>

namespace {
    std::string toBase64(boost::string_view inStr)
    {
        std::string outStr;
        using namespace boost::archive::iterators;
        typedef base64_from_binary<transform_width<boost::string_view::iterator, 6, 8>> transform_iterator_type;

        std::copy(
            transform_iterator_type(inStr.begin()),
            transform_iterator_type(inStr.end()),
            std::back_inserter(outStr));

        return outStr;
    }

    std::vector<char> fromBase64(boost::string_view inStr)
    {
        std::vector<char> outStr;
        using namespace boost::archive::iterators;
        typedef transform_width<binary_from_base64<boost::string_view::iterator>, 8, 6> transform_iterator_type;

        std::copy(
            transform_iterator_type(inStr.begin()),
            transform_iterator_type(inStr.end()),
            std::back_inserter(outStr));

        return outStr;
    }
}
namespace stgcore { namespace Encryption {
    std::string ToBase64(boost::string_view data)
    {
        union IVecUnion {
            std::array<char, Encryption_AES256CTR::aes_iv_size> bytes;
            Encryption_AES256CTR::aes_iv_type                   value;
        } ivec;

        Encryption_AES256CTR enc(EncryptionKeyContext::CurrentThreadContext());
        enc.setIV();
        ivec.value = enc.getIV();
        // Create an array that can store the IV + encrypted ciphertext
        std::vector<char> output(data.size() + ivec.bytes.size());
        // Copy the IV into the array
        std::copy(ivec.bytes.begin(), ivec.bytes.end(), output.begin());
        // Encrypt the input data into the array after the IV
        enc.processIn(data.data(), data.size(), output.data() + ivec.bytes.size());
        // Convert to base64 and return
        return toBase64(boost::string_view {output.data(), output.size()});
    }

    std::string FromBase64(boost::string_view text)
    {
        union IVecUnion {
            std::array<char, Encryption_AES256CTR::aes_iv_size> bytes;
            Encryption_AES256CTR::aes_iv_type                   value;
        } ivec;

        std::string output;
        if (text.empty())
            return output;

        // Decode the text from base64 to IV+ciphertext
        std::vector<char> data = fromBase64(text);

        // Ensure the input is at least long enough to extract the IV
        if (data.size() < sizeof(ivec.bytes))
            throw std::runtime_error("Error: Data cannot be decrypted.");

        Encryption_AES256CTR enc(EncryptionKeyContext::CurrentThreadContext());
        // Extract the IV from the data
        std::copy(data.begin(), data.begin() + ivec.bytes.size(), ivec.bytes.begin());
        enc.setIV(ivec.value);

        std::vector<char> decryptedBytes(data.size() - ivec.bytes.size());
        enc.processOut(data.data() + sizeof(ivec.bytes), decryptedBytes.size(), decryptedBytes.data());
        output.assign(decryptedBytes.begin(), decryptedBytes.end());

        return output;
    }
}}