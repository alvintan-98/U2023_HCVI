#pragma once

#include <string>
#include <map>

namespace LTXC
{
// This class is reads and store a set of configuration
// settings parsed in from a file.

class ServerSettings
{
public:
    // Gets the global ServerSettings singleton.

    static const ServerSettings &instance();

    // Constructs the settings based on the contents of the specified file.

    ServerSettings(const std::string &filePath);
    ~ServerSettings();
    
    // Get value of a setting named by the key.
    // Returns an empty string if the entry does not exist.

    std::string get(const std::string &key) const;

    // Add a value to the settings. Overrides the
    // existing value if it was already set.

    void set(const std::string &key, const std::string &value);

    // Merge another settings object into this one. Duplicate settings
    // found in the other object with ovveride settings in this object.

    ServerSettings &operator+=(const ServerSettings &rhs);

private:
    ServerSettings();

    void parse(const std::string& filePath);

    std::map<std::string, std::string> keyToValueMap;
};
}
