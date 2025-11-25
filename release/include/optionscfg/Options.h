#pragma once
#include <vector>
#include <string>

#pragma GCC visibility push(default)
namespace stgcore { namespace CustomerConfigOptions {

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

    struct Analytics : Operators<Analytics>
    {
        Analytics();
        bool operator<(Analytics const&) const;

        bool        collect_crash_reports;
        bool        collect_usage_data;
        bool        collect_core_dumps;
        bool        capture_screenshot;
        bool        write_actions_realtime;
        std::string ftp_site;
        std::string ftp_username;
        std::string ftp_password;
        std::string ftp_directory;
    };

    struct Datalog : Operators<Datalog>
    {
        Datalog();
        bool operator<(Datalog const&) const;
        std::string enhanced_char_set;
    };

    struct ModeControls : Operators<ModeControls>
    {
        ModeControls();
        bool operator<(ModeControls const&) const;

        bool verify_bin;
        bool force_verify_bin;
        bool disable_wafer_increment;
        bool force_disable_wafer_increment;
    };

    struct UserControls : Operators<UserControls>
    {
        UserControls();
        bool operator<(UserControls const&) const;

        bool disable_single_cpu_check;
        bool        force_tpra_to_defined_arch;
        std::string tpra_file_directory;
    };

    struct ProductionControls : Operators<ProductionControls>
    {
        ProductionControls();
        bool operator<(ProductionControls const&) const;

        bool enable_cal_expired_check;
        bool treat_cal_expired_warnings_as_errors;
    };

    struct Licensing : Operators<Licensing>
    {
        Licensing();
        bool operator<(Licensing const&) const;

        bool disable_expiration_warnings;
    };

    struct Options : Operators<Options>
    {
        bool operator<(Options const&) const;

        Analytics          analytics;
        Datalog            datalog;
        Licensing          licensing;
        ModeControls       mode_controls;
        UserControls       user_controls;
        ProductionControls production_controls;
    };

    // Finds options.cfg in /opt/ltx/site, $HOME/.ltx/options.cfg, $PROGRAM_DIR/local_options.cfg
    Options Parse();
    // Reads the passed in file
    Options Parse(std::string const& file);

    // This will search the cmdline of the current process to find "-load /path/to/program/program.una"
    // and search for local_options.cfg in it
    void AddProgramPath();

    void                            AddPath(std::string&&);
    void                            ClearPaths();   // will reset any defined paths for the files
    std::vector<std::string> const& GetPaths();
}}
#pragma GCC visibility pop
