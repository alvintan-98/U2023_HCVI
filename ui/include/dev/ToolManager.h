#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief ToolManager API
    @ingroup UI */

#include <string>
#include <vector>

namespace LTXC { 

namespace Uipc { 
class LocalServer;
}

namespace GUI {


/// Tool launch points and execution manager
class ToolManager
{
private:
    ToolManager();
    ~ToolManager();
public:
    /// Representation of a launch point object in config.xml
    /// Instantiated by ToolManager.
    class LaunchPoint
    {
    public:
        /// Construct a LaunchPoint
        /** This is done by ToolManager and does not need to be used directly */
        LaunchPoint(
            const std::string& parent_tool_name, 
            const std::string& tool_name, 
            const std::string& execution_path,
            const std::string& menu_item,
            const std::string& command,
            const std::string& object_type = "",
            const std::string& addon_name = "",
            bool single_instance = false);


        /// Get the execution path
        /** This is the tool/ directory where the config.xml was found */
        const std::string& GetExecutionPath() const;
        /// Get the menu item - menu_item tag
        const std::string& GetMenuItem() const;
        /// Get the command - command tag
        /** The command supports environment variables and will search
            the execution path first, followed by $PATH */
        const std::string& GetCommand() const;
        /// Get the object type - object_type tag
        const std::string& GetObjectType() const;

		/// Launch the tool.
        /** Run the command from the execution directory and return status.
		    An empty string will be returned on success, otherwise the string will contain an error message. */
        std::string LaunchTool() const;
        /// Launch the tool.
        /** Run the command from the execution directory and return status.
            The object name will be plugged into the command string if applicable.
            An empty string will be returned on success, otherwise the string will contain an error message. */
        std::string LaunchTool(const std::string& object_name) const;


    private:
        std::string parent_tool_name;
        std::string tool_name;
        std::string execution_path;
        std::string menu_item;
        std::string command;
        std::string object_type;
        std::string addon_name;
        bool		single_instance;
    };

    /// Obtain singleton instance of the ToolManager
    static ToolManager * GetInstance();
    
    /// Load release and 3rd party XML config files
    /** This will also log all located config.xml files to the ui.log file
        in the tester log directory. */
    void LoadConfigFiles();

    /// Obtain all launch points for a parent tool
    /** If parent_tool_name is not found, a std::runtime_error exception is thrown. */
    const std::vector<LaunchPoint>& GetLaunchPoints (const std::string& parent_tool_name) const;


    /// Terminate tools started by this process
    /** This will send a SIGTERM to all tools started by this process.
        Tools started by other processes will be unaffected. */
    void TerminateToolInstances() const;

    /// Plugin support follows

    /// Representation of a plugin
    class Plugin
    {
    public:
        Plugin(const std::string & name,
               const std::string & file,
               const std::string & type,
               const std::string & path);

    private:
        std::string name;
        std::string file;
        std::string type;
        std::string path;
    };


public:
    class ToolManagerImpl;
private:
	friend class LaunchPoint;
    ToolManagerImpl * _impl;
};

/// Object to subclass in the tool to receive messages from the parents.
/** Instantiating this object will ensure there is only one instance of the
	the tool and the parents can communicate with it. */ 
class ParentCommunicator
{
// @cond INTERNAL
	Uipc::LocalServer *UipcServer;
// @endcond

public:	

	/// Constructor. It starts a UIPC server for the given tool name.
    /**	The tool name must match the name specified in the config.xml file.
    	This is the name of the tool itself, not its parent name. */
	ParentCommunicator (const std::string& tool_name);
    
	/// Destructor. It shuts down the UIPC server.
	~ParentCommunicator ();

	/// Raise the tool window to the top and get the mouse and keyboard focus. 
    /** This call originates from the LaunchPoint::LaunchTool() call in a
    	parent if an instance of the tool is detected. */
	virtual void Activate();

	/// Raise the tool window to the top and open the given object in it. 
    /** This call originates from the LaunchPoint::LaunchTool(object_name) 
    	call in a parent if an instance of the tool is detected. */
	virtual void Activate (const std::string& object_type, 
    					   const std::string& object_name);

	/// Process a message from a parent tool.
	virtual void Message (const std::string& message);
};
    

} }
