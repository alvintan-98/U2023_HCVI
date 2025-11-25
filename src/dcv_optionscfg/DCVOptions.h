#pragma once
#include <vector>
#include <string>
#include <map>

#pragma GCC visibility push(default)
namespace stgcore { namespace DCVConfigOptions {

    template <class T>
    struct Operators
    {
        bool operator==(T const& ot) const
        {
            T const& derived = static_cast<T const&>(*this);
            return !(derived < ot || ot < derived);
        }

        bool operator!=(T const& ot) const
        {
            T const& derived = static_cast<T const&>(*this);
            return derived < ot || ot < derived;
        }

        bool operator>(T const& ot) const
        {
            T const& derived = static_cast<T const&>(*this);
            return ot < derived;
        }
    };

    struct Instruments : Operators<Instruments>
    {
        Instruments();
        bool operator<(Instruments const&) const;
        std::map<std::string, bool> enabled_tasks;

        struct HSI2x : Operators<HSI2x>
        {
            HSI2x();
            bool operator<(HSI2x const&) const;

            bool enable_cphy_calibration;
        } hsi2x;

         struct DPIN96 : Operators<DPIN96>
        {
            DPIN96();
            bool operator<(DPIN96 const&) const;

            bool enable_high_voltage_leakage_chk;
        } dpin96;
   };

    struct Options : Operators<Options>
    {
        bool operator<(Options const&) const;

        Instruments instruments;
    };

    // Finds dcv_options.cfg in /opt/ltx/site, /opt/ltx_nic/settings and parses the file
    // Individual settings in /opt/ltx_nic/settings take precedence over /opt/ltx/site
    // May throw an exception if the file syntax is invalid
    Options Parse();
    // Reads the passed in file
    Options Parse(std::string const& file);

    void                            AddPath(std::string&&);
    void                            ClearPaths(); // will reset any defined paths for the files
    std::vector<std::string> const& GetPaths();
}}
#pragma GCC visibility pop
