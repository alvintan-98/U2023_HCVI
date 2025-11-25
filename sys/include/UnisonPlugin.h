#pragma once
#include <vector>
#include <string>
#include <set>

namespace UTL {
    namespace Plugin {
        struct PathInfo
        {
            std::string family;     // family name
            std::string instrument; // instrument name
            std::string libPath;    // path to directory for files
        };

        struct ToolInfo
        {
            std::string name;
            std::string path;
        };

        // $CUSTOMER_DIR/plugins/config/required/<family>/<version>/<library>
        // Tester type configurator plugin libraries go here. These are built-in configurators.
        // The family is one of PHX, DMD, ICIP, RACK, Xseries.
        // This is the former plugins/hw/required path.
        std::vector<std::string> GetSystemConfiguratorPaths(const std::string& family = "");

        // $CUSTOMER_DIR/plugins/config/optional/<family>/<instrument name>/<version>/< library>
        // Built-in config drivers go here. Only config libraries whose name match the name 
        // from the board EEPROMS in the tester are loaded. The family is one of PHX, DMD,
        // ICPI, RACK, or Xseries. This includes both the config drivers from the 
        // unison_addons path and those under plugins/hw/optional in the former build.
        std::vector<std::string> GetInstrumentConfiguratorPaths(const std::string& family = "", const std::string& instrument = ""); 

        // $CUSTOMER_DIR/plugins/idrivers/required/<family>/<instrument name or "apps" or "diag">/<version>/<library>
        // These are the built-in idrivers. All are loaded and then the unused ones are unloaded.
        // Family in this case is VI, DIGITAL, TMU, DSP, RF, etc. These are the items from
        // $CUSTOMER_DIR/idrivers in the former build.
        std::vector<PathInfo> GetRequiredInstrumentDriverPaths(const std::string& family = "", const std::string& instrument = ""); 

        // $CUSTOMER_DIR/plugins/idrivers/optional/<family>/<instrument name or "tailor", "apps" or "diag">/< version>/< library>
        // They are loaded if the corresponding config drivers are loaded.
        // These are the idrivers from the unison_addons path in the former build.
        std::vector<std::string> GetOptionalInstrumentDriverPaths(const std::string& family = "", const std::string& instrument = ""); 

        // $CUSTOMER_DIR/plugins/generic/optional/<instrument_name>/<version>/<library>
        // These are the adrivers contents of unison_addons in the build.
        // They are currently located at "<build path>/unison_addons/<instrument name>/<OS name>/$ARCH_NAME/plugins" directories.
        // Note that those directories also have an include subdirectory that should go to the new location as well. 
        std::vector<std::string> GetRequiredGenericPluginPaths(const std::string& name = ""); 

        // $CUSTOMER_DIR/plugins/support/<instrument_name>/<version>/ 
        // This is the content of a "<build path>/unison_addons/<instrument name>/<OS name>/$ARCH_NAME/support" directory. 
        std::vector<std::string> GePluginSupportPaths(const std::string &name = ""); 

        // $CUSTOMER_DIR/plugins/diagnostics/una/<instrument_name>/<version>/ 
        // This is the content of a "<build path>/diagnostics/<instrument name directory. 
        std::vector<std::string> GetDiagnosticUNAPaths(const std::string& instrument = ""); 

        // $CUSTOMER_DIR/plugins/diagnostics/tasks/<instrument_name>/<version>/ 
        // This is the xml content of a "<build path>/unison/dcv/tasks/<instrument name>/ or
        // "<build path>/unison_addons/<instrument name>/<OS name>/$ARCH_NAME/diagnostics" directory. 
        std::vector<std::string> GetDiagnosticTaskPaths(const std::string& instrument = ""); 

        // $CUSTOMER_DIR/plugins/diagnostics/tasklibs/<instrument_name>/<version>/ 
        // This is the shared library (utso, so) content of a "<build path>/unison/dcv/tasklibs/<instrument name>/  or
        // "<build path>/unison_addons/<instrument name>/<OS name>/$ARCH_NAME/diagnostics" directory. 
        std::vector<std::string> GetDiagnosticTasklibPaths(const std::string& instrument = ""); 

        // $CUSTOMER_DIR/plugins/diagnostics/patterns/<instrument_name>/<version>/ 
        //This is the content of a "<build path>/unison/dcv/patterns/<instrument name>/ directory. 
        std::vector<std::string> GetDiagnosticPatternPaths(const std::string& instrument = ""); 

        // $CUSTOMER_DIR/plugins/diagnostics/smcplus/<instrument_name>/<version>/ 
        //This is the content of a "<build path>/unison/dcv/smcplus/<instrument name>/ directory. 
        std::vector<std::string> GetDiagnosticSMCPlusPaths(const std::string& instrument = ""); 

        // $CUSTOMER_DIR/plugins/tools/<tool_name>/<version>/ 
        //This is the content of a "<build path>/gui_tools/<tool name>/ directory. 
        std::vector<ToolInfo> GetToolPaths(const std::string& name = "");


        // Calls the above routines and concatenates the result
        std::vector<std::string> GetAllPaths();

        // Turns on TPRA mode and all above get path funcions will work from this list
        void SetPaths(const std::vector<std::string> &fileList);

        // Returns all files under the given paths recursively
        std::vector<std::string> GetPathFiles(const std::string &path, const std::string &extension = "");
        std::vector<std::string> GetPathFiles(const std::vector<std::string> &paths, const std::string &extension = "");

        // Returns first path file that matches fileName
        std::string FindPathFile(const std::vector<std::string> &pathFiles, const std::string &fileName);

        // Returns all releasePath/plugins/diagnostic/tasks paths
        std::vector<std::string> GetReleaseDiagnosticTaskPaths(const std::string& releasePath);

        // Returns true if path includes diagnostics/tasks
        bool IsDiagnosticTaskPath(const std::string &path);

        // Returns directories under path
        std::vector<std::string> GetDirListing(const std::string &path);

        // Returns architecture name
        std::string GetArchName();

        // GetTesterDirectory returns a path to the tester directory
        // It first trys $LTXHOME/testers/$LTX_TESTER, 
        // then /opt/ltx/ltx_os/testers/$LTX_TESTER
        // It will return an empty string if none of these exist as a directory
        std::string GetTesterDirectory();
        
        std::set<std::string> getPackages(const std::string &filename, const std::string &release);
        std::set<std::string> getReleasePackages();
    }
}
