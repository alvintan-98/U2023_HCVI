#pragma once

#include "details/CompileTime.h"
#include "DisplayGUIError.h"
#include <vector>
#include <string>
#include <functional>
#include <exception>

// For always licensing a program, use the following:

// Usage, in global namespace:
//
// LICENSE_CHECK("Development");                // For Development / Engineering feature license
// LICENSE_CHECK("Production");                 // For Production feature license
// LICENSE_CHECK("Production", "Development");  // For (Development / Engineering) OR Production feature license
// LICENSE_CHECK("FusionGem");                  // For FusionGem / SecsGem feature license
// LICENSE_CHECK("Examinator");                 // For Examinator / Galaxy feature license

// This variable is used in the licensing checking code and unit test to verify things are licensed
// as well as to determine what features to check for.
// The variable name '__TMP592__' was chosen as something that would look more like a compiler
// generated thing. This is to hide it from prying eyes.

#define LICENSE_FEATURES_FUNC __TMP592__
#define LICENSE_FAILURE_FUNC __TMP595__
#define LICENSE_HASH_VARNAME1 __TMP593__
#define LICENSE_HASH_VARNAME2 __TMP594__

// This macro will take the constant strings and turn them into encrypted strings at compile time+runtime
// The encryption happens at runtime, but is done a single character at a time and so nothing will
// show up in 'strings' or virtual memory matching the feature name.
// We use a function as it's generating non-POD data. Otherwise, if it were a global variable, we can't
// guarantee order of initialization between this translation unit and the licensing checker.

// The purpose of this macro is to define a feature or list of features required to run the current process.
// The features are checked prior to main() executing and may terminate the process early if no license is available.
// For multiple features, the behavior is to do an OR of the features, using the first one available for checkout.
// The STGCORE_LC_LINK_CHECK bit is there to ensure that any process using this macro also links in the licensing code.
// Otherwise there's not much point in using this macro.
// LICENSE_HASH_VARNAME# are used for unit testing. Version 1 is used when constexpr is available and is the best
// Version 2 is a backup for GCC 4.4. Eventually we can get rid of it. For now, it imposes a requirement that
// the first feature name in the list be at least 3 characters long as we're going to read a uint32_t from that location
// in the unit test and check that it is what we expect. NOTE: This version does add strings of the licenses associated
// with the executable, but they're worthless from a malicious point of view - editing them won't change anything.

// FIXME_U1803 - Remove the VARNAME2 code from here and the licensing unit test.

// This macro is used for turning the __VA_ARGS__ into a single string. ie: "\"Production\", \"Development\""
#define LICENSE_CONCAT_FEATURE_NAMES(features...) \
    #features

// Forces the right static lib symbols to be linked in
namespace stgcore { namespace Licensing { namespace details {
    intptr_t linkCheck();
}}}

#define LICENSE_CHECK(...)                                                                                                                  \
    const std::vector<std::string> LICENSE_FEATURES_FUNC()                                                                                  \
    {                                                                                                                                       \
        constexpr auto t = stgcore::Licensing::details::make_obfuscated_tuple(__VA_ARGS__);                                                 \
        return stgcore::Licensing::details::tuple_to_vector(t);                                                                             \
    }                                                                                                                                       \
    extern "C"                                                                                                                              \
    {                                                                                                                                       \
        uint32_t LICENSE_HASH_VARNAME1   = stgcore::Licensing::details::lhash(LICENSE_CONCAT_FEATURE_NAMES(__VA_ARGS__));                   \
        char     LICENSE_HASH_VARNAME2[] = LICENSE_CONCAT_FEATURE_NAMES(__VA_ARGS__);                                                       \
    }                                                                                                                                       \
    static_assert(sizeof(LICENSE_CONCAT_FEATURE_NAMES(__VA_ARGS__)) >= sizeof(uint32_t), "Feature name needs to be at least 3 characters"); \
    extern bool STGCORE_LC_LINK_CHECK;                                                                                                      \
    static bool STGCORE_LC_LINK_CHECK_TMP __attribute__((unused)) = STGCORE_LC_LINK_CHECK;                                                  \
    static auto STGCORE_LC_LINK_CHECK_PTR                         = stgcore::Licensing::details::linkCheck();

#define NO_LICENSE_CHECK()                                                                        \
    const std::vector<std::string> LICENSE_FEATURES_FUNC() { return std::vector<std::string>(); } \
    extern "C"                                                                                    \
    {                                                                                             \
        uint32_t LICENSE_HASH_VARNAME1   = 0;                                                     \
        char     LICENSE_HASH_VARNAME2[] = "None";                                                \
    }                                                                                             \
    extern bool STGCORE_LC_LINK_CHECK;                                                            \
    static bool STGCORE_LC_LINK_CHECK_TMP __attribute__((unused)) = STGCORE_LC_LINK_CHECK;        \
    static auto STGCORE_LC_LINK_CHECK_PTR                         = stgcore::Licensing::details::linkCheck();

#define LICENSE_FAILURE_HANDLER(handler)                        \
    std::function<void(std::exception&)> LICENSE_FAILURE_FUNC() \
    {                                                           \
        return (handler);                                       \
    }

#define LICENSE_CHECK_WITH_GUI_ERROR(...)            \
    LICENSE_CHECK(__VA_ARGS__);                      \
    LICENSE_FAILURE_HANDLER([](std::exception& ex) { \
        stgcore::Licensing::DisplayGUIError(ex);     \
        exit(1);                                     \
    });
