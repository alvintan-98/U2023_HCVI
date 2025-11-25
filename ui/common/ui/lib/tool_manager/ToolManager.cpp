#include "ToolManager.h"
#include <iostream>
#include "InternalToolManager.h"
#include "boost/filesystem/config.hpp"
#include "boost/filesystem/convenience.hpp"
#include <string>
#include "boost/filesystem/operations.hpp"
#include "UnisonPlugin.h"
#include "../idl/ParentCommunicator.h"
#include "uipc/UipcObject.h"
#include "comm_utils/TraceLog.h"

#include <fstream>

#include "pugixml.hpp"
#include "include/pugiconfig.hpp"

#include <boost/algorithm/string.hpp>
#include <boost/tokenizer.hpp>
#include <boost/scope_exit.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include <boost/thread/locks.hpp>
#include <boost/container/flat_map.hpp>

namespace fs = boost::filesystem;
using namespace LTXC;

// vfork/execlp/pipes:
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

#include <signal.h>

namespace ToolManagerMutex
{
    static boost::recursive_mutex & GetMutex()
    {
        static boost::recursive_mutex * _instance = NULL;
        return _instance ? *_instance : *(_instance = new boost::recursive_mutex());
    }
    static boost::recursive_mutex & dummyInitializer = GetMutex();
}


namespace LTXC { namespace GUI {
 
    using namespace ToolManagerHelpers;
    using namespace ToolManagerMutex;


    struct LaunchPointPIDs
    {
        std::vector<pid_t> pids;

        static LaunchPointPIDs & instance()
        {
            static LaunchPointPIDs * _instance = NULL;
            return _instance ? *_instance : *(_instance = new LaunchPointPIDs());
        }
    };

    struct ToolPathInfo
    {
        std::string name;
        std::string path;
    };

    struct ToolManager::ToolManagerImpl
    {
        typedef ToolManager::LaunchPoint LaunchPoint;
        typedef ToolManager::Plugin Plugin;
        // Map of: parent_tool_name -> pair: map for object type to index, and vector of LaunchPoints
        typedef boost::container::flat_map<std::string, size_t> objecttype_map_type;
        typedef std::vector<LaunchPoint> launchpoint_vector_type;
        typedef std::pair<objecttype_map_type, launchpoint_vector_type> launchpoint_pair_type;
        typedef boost::container::flat_map<std::string, launchpoint_pair_type> parent_map_type;

        parent_map_type parentLaunchPointMap;

        // Plugin data
        boost::container::flat_map<std::string, std::vector<Plugin>> pluginsMap;

        // Dependencies data - ie. tool1 depends on plugin1, plugin2
        boost::container::flat_map<std::string, std::vector<std::string>> dependenciesMap;
        // Map of tool name to directory path
        boost::container::flat_map<std::string, std::string> toolPaths;

        std::vector<pid_t> pids;

        void clear()
        {
            parentLaunchPointMap.clear();
            toolPaths.clear();
            dependenciesMap.clear();
            pluginsMap.clear();
        }

        const launchpoint_vector_type & getParentToolVector(std::string const & parent_tool_name) const
        {
            auto it = parentLaunchPointMap.lower_bound(parent_tool_name);
            if ( it != parentLaunchPointMap.end() && !(parentLaunchPointMap.key_comp()(parent_tool_name, it->first)))
            {
                return it->second.second;
            }
            throw std::runtime_error("LaunchPoints not found");
        }

        const ToolManager::LaunchPoint & getLaunchPoint(const std::string & parent_tool_name, const std::string & object_type) const
        {
            auto it = parentLaunchPointMap.lower_bound(parent_tool_name);
            if ( it != parentLaunchPointMap.end() && !(parentLaunchPointMap.key_comp()(parent_tool_name, it->first)))
            {
                const auto & data = it->second;
                const auto & objectMap = data.first;
                // parent tool found in map, now find object type:
                auto it = objectMap.lower_bound(object_type);
                if ( it != objectMap.end() && !(objectMap.key_comp()(object_type, it->first)))
                {
                    return data.second[it->second];
                }
            }

            throw std::runtime_error("LaunchPoint not found");
        }

        const std::vector<std::string> & getDependencies(std::string const & name) const
        {
            auto it = dependenciesMap.find(name);
            if (it != dependenciesMap.end())
            {
                return it->second;
            }
            throw std::runtime_error("Tool not found");
        }

        const std::string & getToolPath(std::string const & name) const
        {
            auto it = toolPaths.find(name);
            if (it != toolPaths.end())
            {
                return it->second;
            }
            throw std::runtime_error("Tool not found");
        }

        std::string getLibraryPaths(std::string const & tool_name) const
        {
            std::stringstream strm;

            const char * LD_LIBRARY_PATH = getenv("LD_LIBRARY_PATH");
            const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR") ? : "/opt/ltx/ltx_os";

            auto depIt = dependenciesMap.find(tool_name);
            if (depIt != dependenciesMap.end())
            {
                for(auto const & dependency : depIt->second)
                {
                    auto pathIt = toolPaths.find(dependency);
                    if (pathIt == toolPaths.end())
                        continue;
                    
                    strm << pathIt->second << ":";
                }
            }
            strm << CUSTOMER_DIR << "/$LIB/";
            if (LD_LIBRARY_PATH)
                strm << ":" << LD_LIBRARY_PATH;
            return std::move(strm.str());
        }

        void parseParents(pugi::xml_document & doc, std::string const & addon_name, std::string const & execution_path)
        {
            using namespace pugi;

            xml_node nodes = doc.child("parents");
            if (!nodes)
                return;

            // Tools list:
            for (xml_node_iterator it = nodes.begin(); it != nodes.end(); ++it)
            {
                std::string parent_tool_name = it->name();

                auto & data = parentLaunchPointMap[parent_tool_name];

                for (pugi::xml_node launch_point = it->child("launch_point"); launch_point; launch_point = launch_point.next_sibling("launch_point"))
                {
                    xml_node object_type = launch_point.child("object_type");
                    xml_node menu_item = launch_point.child("menu_item");
                    xml_node command = launch_point.child("command");
                    xml_node tool_name = launch_point.child("tool_name");
                    xml_node instance = launch_point.child("instance");

                    std::string menu_item_str = menu_item.child_value();
                    std::string command_str = command.child_value();

                    if (!(menu_item_str.empty() || command.empty()))
                    {
                        LaunchPoint pt = LaunchPoint(
                                parent_tool_name, 
                                tool_name.child_value(), 
                                execution_path,
                                menu_item_str,
                                command_str,
                                object_type.child_value(),
                                addon_name,
                                boost::iequals(instance.child_value(), "Single")
                            );

                        if (object_type)
                        {
                            data.first[pt.GetObjectType()] = data.second.size();
                        }
                        data.second.push_back(pt);
                    }
                    else
                    {
                        stgcore::CommUtils::TraceLog::error("tool-manager") << "LaunchPoint is missing menu_item or command text. XML Path: \"" 
                                 << launch_point.path()
                                 << "\" at offset " << launch_point.offset_debug() << std::endl;
                    }
                }
            }
        }

        const std::vector<Plugin> & getPluginVector(std::string const & parent_tool_name) const
        {
            auto it = pluginsMap.lower_bound(parent_tool_name);
            if ( it != pluginsMap.end() && !(pluginsMap.key_comp()(parent_tool_name, it->first)))
                return it->second;

            throw std::runtime_error("Plugins not found");
        }

        std::vector<std::string> parseToolNames(pugi::xml_document & doc) const
        {
            using namespace pugi;
            std::vector<std::string> ret;

            xml_node nodes = doc.child("tools");
            if (!nodes)
                return ret;

            for (pugi::xml_node tool = nodes.child("tool"); tool; tool = tool.next_sibling("tool"))
            {
                std::string name = tool.child_value();
                if (!name.empty())
                    ret.push_back(name);
            }

            return ret;
        }

        void parsePlugins(pugi::xml_document & doc, fs::path const & path)
        {
            using namespace pugi;

            xml_node nodes = doc.child("plugins");
            if (!nodes)
                return;

            std::vector<std::string> tools = parseToolNames(doc);
            if (tools.empty())
            {
                stgcore::CommUtils::TraceLog::error("tool-manager") << "XML [" << path << "] has <plugins> tag but no tools (<tools><tool>name</tool></tools>) tags" << std::endl;
                return;
            }
            fs::path directory = path.parent_path();

            std::vector<Plugin> plugins;

            // Tools list:
            for (pugi::xml_node node = nodes.child("plugin"); node; node = node.next_sibling("plugin"))
            {
                std::string plugin_name = node.attribute("name").value();

                xml_node file_item = node.child("library");
                xml_node type_item = node.child("type");

                std::string file_str = (directory / file_item.child_value()).string();
                std::string type_str = type_item.child_value();

                plugins.emplace_back(plugin_name, file_str, type_str, directory.string());
            }

            for(auto & tool : tools)
            {
                std::vector<Plugin> & toolPlugins = pluginsMap[tool];
                toolPlugins.insert(toolPlugins.end(), plugins.begin(), plugins.end());
            }
        }

        void parseDependencies(pugi::xml_document & doc, std::string const & name, fs::path const & path)
        {
            using namespace pugi;

            fs::path directory = path.parent_path();

            // Track the directory of the tool
            toolPaths[name] = directory.string();

            xml_node nodes = doc.child("dependencies");
            if (!nodes)
                return;

            auto & dependencies = dependenciesMap[name];
            // Tools list:
            for (pugi::xml_node node = nodes.child("dependency"); node; node = node.next_sibling("dependency"))
            {
                std::string dependency = node.child_value();
                if (dependency.empty())
                    continue;
                dependencies.emplace_back(std::move(dependency));
            }
        }

        void loadConfigFile(ToolPathInfo const & tool)
        {
            fs::path path = tool.path;
            std::string execution_path = path.parent_path().string();
            using namespace pugi;

            xml_document doc;
            xml_parse_result result = doc.load_file(tool.path.c_str());

            if (result)
            {
                stgcore::CommUtils::TraceLog::info("tool-manager") << "Read XML file: " << path << std::endl;

                parseParents(doc, tool.name, execution_path);
                parsePlugins(doc, path);
                parseDependencies(doc, tool.name, path);
            }
            else
            {
                stgcore::CommUtils::TraceLog::error("tool-manager") << "XML [" << path << "] at offset [" <<  result.offset << "] Parse errors: " << result.description() << std::endl;
            }
        }

        static const std::vector<pid_t> & GetPids()
        {
            return ToolManager::GetInstance()->_impl->pids;
        }
    };

    ToolManager::ToolManager() : _impl(new ToolManager::ToolManagerImpl())
    {

    }
    ToolManager::~ToolManager()
    {
        delete _impl;
    }
    
    const std::string& ToolManager::LaunchPoint::GetExecutionPath() const
    {
        return execution_path;
    }
    const std::string& ToolManager::LaunchPoint::GetMenuItem() const
    {
        return menu_item;
    }
    const std::string& ToolManager::LaunchPoint::GetCommand() const
    {
        return command;
    }
    const std::string& ToolManager::LaunchPoint::GetObjectType() const
    {
        return object_type;
    }

    ToolManager::LaunchPoint::LaunchPoint(
        const std::string& parent_tool_name, 
        const std::string& tool_name, 
        const std::string& execution_path,
        const std::string& menu_item,
        const std::string& command,
        const std::string& object_type,
        const std::string& addon_name,
        bool single_instance) 
    : 
        parent_tool_name(parent_tool_name),
        tool_name(tool_name),
        execution_path(execution_path),
        menu_item(menu_item),
        command(command),
        object_type(object_type),
        addon_name(addon_name),
        single_instance(single_instance)
    {
    }

    fs::path FindExecutable(const ToolManager::LaunchPoint & point)
    {
        typedef boost::tokenizer<boost::char_separator<char> > tokenizer;

        if (point.GetCommand().empty())
        {
            throw std::runtime_error("No command specified");
        }

        // Split the command to grab the first word
        std::string exe;
        {
            boost::char_separator<char> sep(" ");
            tokenizer tok(point.GetCommand(), sep);
            tokenizer::iterator start =  tok.begin();
            exe = *start;
        }
        // Given that command was not empty, this shouldn't be either.
        if (exe.empty())
        {
            throw std::runtime_error("No command specified");
        }

        // Absolute path:
        if (exe[0] == '/')
        {
            fs::path exePath = exe;
            if (fs::is_regular_file(exePath))
            {
                int status = access(exePath.c_str(), X_OK);
                if (!status)
                {
                    return exePath;
                }
                else
                {
                    throw std::runtime_error(std::string("Access denied: ") + exe + " is not executable");
                }
            }
            else
            {
                throw std::runtime_error(std::string("File not found: ") + exe);
            }
        }

        // Relative path:
        std::string PATH = getenv("PATH") ? : "";
        std::vector<fs::path> paths;
        paths.reserve(10);
        paths.push_back(point.GetExecutionPath());

        // split $PATH into fs::paths
        {
            boost::char_separator<char> sep(":");
            tokenizer tok(PATH, sep);
            tokenizer::iterator start =  tok.begin();
            copy(start, tok.end(), std::back_inserter(paths));
        }

        errno = 0;
        fs::path lastError;
        for(fs::path const & path : paths)
        {
            fs::path exePath = path / exe;
            if (fs::is_regular_file(exePath))
            {
                int status = access(exePath.c_str(), X_OK);
                if (!status)
                {
                    return exePath;
                }
                lastError = exePath;
            }
        }
        if (!lastError.empty())
        {
            throw std::runtime_error(std::string("Access denied: ") + lastError.string() + " is not executable");
        }
        else
        {
            throw std::runtime_error(std::string("File not found: ") + exe + ". Searched $PATH and " + point.GetExecutionPath());
        }
    }

    pid_t Exec(const ToolManager::LaunchPoint & point,
               const char * LD_LIBRARY_PATH)
    {
        const char * cexec = "launch_3p_tool";
        const char *cargv[4];
        cargv[0] = cexec;
        cargv[1] = point.GetExecutionPath().c_str();
        cargv[2] = point.GetCommand().c_str();
        cargv[3] = NULL;

        // Save the old LD_LIBRARY_PATH
        // Set the new one
        // Restore the old one when leaving Exec
        struct Cleanup
        {
            ~Cleanup()
            {
                setenv("LD_LIBRARY_PATH", path, 1);
            }
            const char * path;
        } _cleanup __attribute__((unused)) { getenv("LD_LIBRARY_PATH") ? : "" };

        setenv("LD_LIBRARY_PATH", LD_LIBRARY_PATH, 1);

        // See the accepted answer of: http://stackoverflow.com/questions/1584956/how-to-handle-execvp-errors-after-fork
        // for an example of the pipe usage
        int pipefds[2] = {0};

        if (TEMP_FAILURE_RETRY(pipe(pipefds)))
        {
            throw std::runtime_error("Pipe creation failed");
        }
        if (TEMP_FAILURE_RETRY(fcntl(pipefds[1], F_SETFD, TEMP_FAILURE_RETRY(fcntl(pipefds[1], F_GETFD)) | FD_CLOEXEC)))
        {
            TEMP_FAILURE_RETRY(close(pipefds[0]));
            TEMP_FAILURE_RETRY(close(pipefds[1]));
            throw std::runtime_error("Pipe setup failed");
        }

        pid_t pid = 0;
        switch((pid = TEMP_FAILURE_RETRY(vfork())))
        {
            // Error
            case -1:
            {
                throw std::runtime_error("vfork failed");
            }
            // Child
            case 0:
            {
                TEMP_FAILURE_RETRY(close(pipefds[0]));

                ssize_t count = 0;
                int val = 0;
                while ((count = TEMP_FAILURE_RETRY(read(pipefds[0], &val, sizeof(errno)))) == -1)
                    if (errno != EAGAIN && errno != EINTR) break;

                TEMP_FAILURE_RETRY(execvp(cexec, const_cast<char *const *>(cargv)));
                TEMP_FAILURE_RETRY(write(pipefds[1], &errno, sizeof(int))); // tell the pipe there was an error
                _exit(127); // _exit, vfork requires immediately exiting
            }
            // Parent
            default:
            {
                TEMP_FAILURE_RETRY(close(pipefds[1]));

                // make sure this executes even if an exception happens:
                BOOST_SCOPE_EXIT( (&pipefds)(&pid)(&point)(&cexec) ) {
                    TEMP_FAILURE_RETRY(write(pipefds[0], &pid, sizeof(int))); // tell the pipe to continue

                    ssize_t count = 0;
                    int err = 0;

                    while ((count = TEMP_FAILURE_RETRY(read(pipefds[0], &err, sizeof(errno)))) == -1)
                        if (errno != EAGAIN && errno != EINTR) break;
                    
                    TEMP_FAILURE_RETRY(close(pipefds[0]));

                    if (count)
                    {
                        throw std::runtime_error(std::string("Failed to launch tool via: ") + cexec + " " + point.GetCommand() + ". " + strerror(err));
                    }
                } BOOST_SCOPE_EXIT_END;
                // Create the PID file immediately, before the exec above is run
                // This is to enforce TerminateToolInstances finds a file if called before the tool executes
                
                fs::path pidDir = GetTesterSubdirPath("pid");
                std::stringstream strm;
                strm << pid;
                fs::path file = pidDir / strm.str();
                std::ofstream pidFile(file.c_str());
                if (pidFile)
                {
                    pidFile << "ToolManager";
                }
                else
                {
                    throw std::runtime_error(std::string("Could not create pid file: ") + file.string());
                }

                // Scope exit will happen here regardless of the above
            }
        }

        return pid;
    }

    /// Launch the tool. 
    /// First check if there is an instance up and if so,
    /// talk to it through UIPC.
    /// If not, run the command from the execution
    /// directory and return status. 
    /// The object name will be plugged into the command 
    /// string if applicable.
    /// An empty string will be returned on success, 
    /// otherwise the string will contain an error message.
    std::string ToolManager::LaunchPoint::LaunchTool() const
    {
        std::string retVal;
        try
        {
            Uipc::RemoteServer* uipcServer = new Uipc::RemoteServer("", tool_name);
            ParentCommunicatorServer* server = 
                new ParentCommunicatorServer(*uipcServer, "top");
            server->Activate();
            delete uipcServer;
            delete server;
            return retVal;
        }    
        catch (Uipc::CommsException &exp)
        {
            // No instance is up so we should start one next.
        }
        
        try
        {
            boost::lock_guard<boost::recursive_mutex> lock(GetMutex());

            fs::path path = FindExecutable(*this);
            std::string LD_LIBRARY_PATH = ToolManager::GetInstance()->_impl->getLibraryPaths(addon_name);
            pid_t pid = Exec(*this, LD_LIBRARY_PATH.c_str());
            ToolManager::GetInstance()->_impl->pids.push_back(pid);
            
            // Wait for the tool to come up if it's a single instance so that we 
            // don't open multiple instances by accident. It helps the unit test also.
            if (single_instance)
            {
                bool tool_up = false;

                // Keep trying until the tool starts up.

                while (!tool_up)
                {
                    try 
                    {
                        Uipc::RemoteServer uipcServer("", tool_name);
                        tool_up = true;
                    }
                    catch (Uipc::CommsException &exp)
                    {
                        // We don't want a busy loop while we wait.
                        usleep(1000);
                    }
                }  
            }                  
            
        }
        catch(std::exception & ex)
        {
            std::stringstream err;
            err << "Failed to launch " + GetMenuItem() << ". " << ex.what() << ". Please check your environment or config file: " << (fs::path(GetExecutionPath()) / "config.xml");
            retVal = err.str();
        }
        return retVal;
    }
    std::string ToolManager::LaunchPoint::LaunchTool(const std::string& object_name) const
    {
        std::string retVal;
        try
        {
            Uipc::RemoteServer* uipcServer = new Uipc::RemoteServer("", tool_name);
            ParentCommunicatorServer* server = 
                new ParentCommunicatorServer(*uipcServer, "top");
            server->ActivateObject(object_type, object_name);
            delete uipcServer;
            delete server;
            return retVal;
        }    
        catch (Uipc::CommsException &exp)
        {
            // No instance is up so we should start one next.
        }
        
        if (!command.empty())
        {
            std::string cmd = command;
            boost::algorithm::replace_all(cmd, "#", object_name);
            LaunchPoint newPoint(*this);
            newPoint.command = cmd;
            retVal = newPoint.LaunchTool();
            return retVal;
        }
        return retVal;
    }


    // Obtain singleton instance:
    ToolManager* ToolManager::GetInstance()
    {
        static ToolManager * _instance = NULL;
        boost::lock_guard<boost::recursive_mutex> lock(GetMutex());

        if (_instance)
            return _instance;
        else
        {
            _instance = new ToolManager();
            return _instance;
        }
    }

    std::vector<ToolPathInfo> findConfigFiles()
    {
        std::vector<UTL::Plugin::ToolInfo> paths = UTL::Plugin::GetToolPaths();

        std::vector<ToolPathInfo> files;
        files.reserve(10);

        for(UTL::Plugin::ToolInfo const & toolInfo : paths)
        {
            fs::path path = toolInfo.path;
            path /= "config.xml";
            if (fs::is_regular_file(path))
            {
                files.push_back(ToolPathInfo{toolInfo.name, path.string()});
            }
        }

        return files;
    }

    // Load release and 3rd party XML config files:
    void ToolManager::LoadConfigFiles()
    {
        boost::lock_guard<boost::recursive_mutex> lock(GetMutex());
        _impl->clear();

        std::vector<ToolPathInfo> configs = findConfigFiles();
        for(auto const & tool : configs)
        {
            _impl->loadConfigFile(tool);
        }
    }
    // Obtain all launch points for a parent tool:
    const std::vector<ToolManager::LaunchPoint>& ToolManager::GetLaunchPoints (const std::string& parent_tool_name) const
    {
        return _impl->getParentToolVector(parent_tool_name);
    }
    // Terminate all instances of the tool
    void ToolManager::TerminateToolInstances() const
    {
        boost::lock_guard<boost::recursive_mutex> lock(GetMutex());
        fs::path PID_DIR = GetTesterSubdirPath("pid");

        for(pid_t pid : _impl->pids)
        {
            std::stringstream strm;
            strm << pid;
            fs::path pidFile = PID_DIR / strm.str();
            if (fs::is_regular_file(pidFile))
            {
                // This will send SIGTERM to the launch_3p_tool process
                // which will catch the signal and kill off all of its children
                TEMP_FAILURE_RETRY(kill(pid, SIGTERM));
            }
        }
        _impl->pids.clear();
    }
    // This is the tool UIPC server the parent tool to communicate with.
    class ParentCommunicatorServerImpl: public ParentCommunicatorServerServant
    {
        ParentCommunicator& Communicator;   
    public:
        ParentCommunicatorServerImpl (ParentCommunicator& communicator):
            Communicator (communicator)
        {}
        void Activate()
        {Communicator.Activate();}  

        virtual void ActivateObject(std::string &&object_type,
                                    std::string &&object_name) override
        {Communicator.Activate (object_type, object_name);}     

        //virtual void Message (std::string &&message) override
        //{Communicator.Message (message);}   
    };

    ParentCommunicator::ParentCommunicator (const std::string& tool_name)
    {
        UipcServer = new Uipc::LocalServer;
        ParentCommunicatorServerImpl* impl = new ParentCommunicatorServerImpl(*this);
        UipcServer->serve(impl, "top");
        UipcServer->publishService(tool_name);
    }

    ParentCommunicator::~ParentCommunicator ()
    {
        delete UipcServer;
    }    

    void ParentCommunicator::Activate ()
    {
    }    

    void ParentCommunicator::Activate (const std::string& object_type, 
                                       const std::string& object_name)
    {
    }    

    void ParentCommunicator::Message (const std::string& message)
    {
    }    

    // Plugin support

    ToolManager::Plugin::Plugin(
        const std::string & name,
        const std::string & file,
        const std::string & type,
        const std::string & path)
        : name(name)
        , file(file)
        , type(type)
        , path(path)
    {
    }


} }
