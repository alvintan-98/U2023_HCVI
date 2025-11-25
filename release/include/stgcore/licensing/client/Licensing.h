#pragma once
#include <cstdint>
#include <tuple>
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <ctime>
#include <iostream>
#include <functional>

#include "details/CompileTime.h"

#pragma GCC visibility push(hidden)
extern "C"
{
    // This is used by the below SetDiagnosticMode API
    // The symbol name is purposefully poorly named as being in diagnostic mode
    // means hardware licenses always pass.
    // I went with 'LTXC Diagnotic Mode Set On' for what it stands for.
    extern void LTXCDMSO();
}

namespace stgcore { namespace Licensing {
    // Checkout ID type
    // This is a struct for 2 reasons:
    // 1. Prevents ambiguity for parameters to functions.
    // 2. We can provide a conversion to bool for testing successful checkouts.
    struct checkout_id_type
    {
        checkout_id_type() { }
        checkout_id_type(std::string&& value)
            : value(std::move(value))
        {
        }
        checkout_id_type(std::string const& value)
            : value(value)
        {
        }

        std::string value;

        operator bool() const
        {
            return !value.empty();
        }
    };

    // Information on a given license.
    // Includes the name, number in use by this session, number available, and expiration date.
    struct LicenseInfo
    {
        std::string name;
        size_t      used;
        size_t      available;
        struct tm   expiration;
        bool perSession { false };
    };

    // Query to determine the amount of keys available for checkout. Will
    // return an integer from 0 - n indicating the number available. Will
    // throw an exception upon license server error.
    uint32_t NumberOfKeysAvailable(std::string const& key);

    // Query to determine the amount of keys currently checked out. Will
    // return an integer from 0 - n indicating the number checked out. Will
    // throw an exception upon license server error.
    uint32_t NumberOfKeysCheckedOut(std::string const& key);

    // Request to checkout a number of license keys. Will return an arbitrary
    // number greater than zero which is a handle to the checked out
    // license(s) if successful. Will return zero if the request was not
    // fullfilled. Will throw an exception upon license server error.
    // The hardware version is always granted in simulate mode but can
    // be reduced by the restriction license file.
    checkout_id_type CheckoutSWLic(std::string const& key, uint32_t num_keys = 1);

    // Same as above but it marks the keyword as protected (internal) and
    // expects the key to have been obfuscated by LTXC::Obfuscate() with the default encrypt key.
    // The key string will be demangled upon entry, unless obfuscated is false.
    checkout_id_type CheckoutSWLicInternal(std::string const& key, uint32_t num_keys = 1);

    // Request to modify a checkout record. This is provided for program
    // reconfiguration. So the number of keys can be increased or
    // reduced without chance of losing the license due to other usage.
    // Will return new allocation. Will throw an exception upon license
    // server error.
    bool ModifyCheckout(checkout_id_type const& checkout_id, uint32_t new_num_keys, bool internal = false);

    // Request to checkin a previously checked out entitlement based on the
    // entitlement identification number. Will return true if the checkin was
    // valid and the keys made available.
    bool ReleaseCheckout(checkout_id_type const& checkout_id, bool internal = false);

    // Query of checkout. Return keyword and number
    // Returns an empty string and 0 if the id is invalid
    std::pair<std::string, uint32_t> GetCheckoutInfo(checkout_id_type const& checkout_id);

    // Query status of checkout.
    // Returns true if checkout is currently valid, false otherwise.
    // Can become false during runtime if a license fails to get renewed during heartbeats.
    bool GetCheckoutStatus(checkout_id_type const& checkout_id);

    // Test or checkout. If count are already checked out returns true.
    // If not, we try to checkout.
    bool TestAndCheckout(std::string const& key, uint32_t count = 1, bool internal = false);
    bool TestAndCheckoutHW(std::string const& key, uint32_t count = 1);

    // Flags for below
    struct CountedCheckoutFlags
    {
        // Count can be specified and will checkout that many on the FIRST checkout of this feature
        uint32_t count = 1;
        // throws and provides detailed errors, otherwise use valid() to test
        bool detailedErrors = false;
        // Make this act like a hardware checkout, ie. no checkout in simulation
        bool hardware = false;
        // Log this to the license.log file in the tester log directory if there is a tester
        bool log = false;
    };
    // Reference counted license checkout
    struct CountedCheckout
    {
        // GCC bug... https://stackoverflow.com/questions/53408962/try-to-understand-compiler-error-message-default-member-initializer-required-be
        using Flags = CountedCheckoutFlags;
        // Future checkouts of the same feature with different counts will not change or verify the count
        CountedCheckout(std::string const& key, Flags const& flags = {});
        // Like above, but tries a list of keys in order
        CountedCheckout(std::vector<std::string> const& keys, Flags const& flags = {});
        ~CountedCheckout();

        bool valid() const;

        struct Info
        {
            std::string name;
            uint32_t    count;
            bool        real;
        };
        // Get the feature name that was checked out and the count
        Info info() const;

    private:
        struct Impl;
        std::unique_ptr<Impl> impl;
    };

    // Configures the paths to find programLoadPath/license_restrictions.xml
    // and where to write userDataPath/session_licenses.xml and userDataPath/license_description
    // The programLoadPath is typically referred to as the AIODefaultPath in Unison
    // The userDataPath is typically from: UTL::Plugin::GetTesterDirectory()/user_data
    void ConfigureUnisonPaths(std::string const& programLoadPath, std::string const& userDataPath, bool restrictInternal = false);

    // Shortcut for unit tests:
    void LoadLicenseRestrictions(std::string const& programLoadPath, bool restrictInternal = false);

    // Turns off calling the license expiration callback for development
    // And configures CheckForExpiringLicenses to return an empty set of messages
    void DisableExpirationWarnings();

    // Generates a vector of LicenseInfo for the current session.
    std::vector<LicenseInfo> GetLicenseInfo();

    // Identifies if program is in diagnostic mode.
    inline __attribute__((always_inline)) void SetDiagnosticMode() { LTXCDMSO(); }

    // Returns the host ID for use in errors/etc.
    std::string GetHostId();

    // SPR181506 - provides information on licenses expiring soon
    // It will warn 30 days prior to entitlement expiration (this is either 30 days prior to grace period or final expiration if no grace period)
    // And anytime a license is in grace period
    struct ExpiringLicenseData
    {
        bool                     simulation;
        std::vector<std::string> messages;
    };

    ExpiringLicenseData CheckForExpiringLicenses();

    // Sets a callback that will be called whenever the Development license is checked out (ie. when a tool opens).
    // ie. when a tool has: LICENSE_CHECK("Development");
    // But not for utlrt which may check out a development license if no production license is available.
    // It should call the above API to see if there are any expired licenses.
    void SetExpiringLicenseCallbackForDevelopment(std::function<void(bool)>&&);

    // Throws a runtime_error if there are any license sync issues
    void CheckForLicenseErrors();

    // Unit test methods
    bool AreThereUnusedServedFeatures();

    pid_t GetPid();

    // CSV Log file to log check-out and check-in events, required by MIU
    // Log file will get a header if not yet written to: Time Stamp,Action,Program ID,License Key,Number of Licenses,Total Available Licenses
    void SetLogFile(std::string const& logPath);

    // Sets the program id for the above log file, this is the path to the una file
    void SetLogProgramId(std::string const& programId);
    
    // Sets a feature to be logged to the above log file
    void AddLoggedFeature(std::string const& feature);

    // Returns true if program id and log file are set, can be used to poll if the session log is ready
    bool SessionLogReady();

}}
#pragma GCC visibility pop
