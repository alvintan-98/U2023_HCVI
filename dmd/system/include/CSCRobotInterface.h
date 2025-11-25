#ifndef _CSC_ROBOT_INTERFACE_H_

#include <map>
#include <string>
#include <vector>

// Robot interface class.
class CSCRobotInterface
{
public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual ~CSCRobotInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
     Sets the robot type.
     \par Synopsis cscExec->Robot()->setType(const std::string& type)
     \param[in] type the robot type
     \par Example 
     cscExec->Robot()->setType("Delta Flex");
    */
    virtual void setType(const std::string& type) = 0;

    /**
     Returns the robot type.
     \par Synopsis cscExec->Robot()->getType()
     \return std::string - robot type
     \par Example 
     \code
     std::string type;
     type = cscExec->Robot()->getType();
     std::cout << "Robot Type: " << type << std::endl;
     \endcode
    */
    virtual std::string getType() const = 0;

    /**
     Returns the type names of the supported robots.
     \par Synopsis cscExec->Robot()->getTypeNames(std::vector<std::string>& names
     \param[out] names The list of robot type names
     \par Example 
     \code
     std::vector<std::string>names;
     cscExec->Robot()->getTypeNames(names);
     std::cout << "Supported robot type names:" << std::endl;
     for (std::vector<std::string>::const_iterator namePos =
         names.begin(); namePos != names.end(); ++namePos) {
	     std::cout << "    " << *namePos << std::endl;
     }
     \endcode
    */
    virtual void getTypeNames(std::vector<std::string>& names) const = 0;

    /**
     Returns the supported robot commands.  Commands can be executed with invokeCommand().
     \par Synopsis cscExec->Robot()->getCommands(std::vector<std::string>& commands)
     \param[out] commands The list of robot commands
     \par Example 
     \code
     std::vector<std::string>commands;
     cscExec->Robot()->getCommands(commands);
     std::cout << "Supported robot commands:" << std::endl;
     for (std::vector<std::string>::const_iterator commandPos =
         commands.begin(); commandPos != commands.end(); ++commandPos) {
	     std::cout << "    " << *commandPos << std::endl;
     }
     \endcode
    */
    virtual void getCommands(std::vector<std::string>& commands) const = 0;

    /**
     Returns the supported robot command parameters.
     \par Synopsis cscExec->Robot()->getCommandParameters(std::vector<std::string>& params)
     \param[out] params The list of robot command parameters
     \par Example 
     \code
     std::vector<std::string>params;
     cscExec->Robot()->getCommandParameters(params);
     std::cout << "Supported robot command parameters:" << std::endl;
     for (std::vector<std::string>::const_iterator paramPos =
          params.begin(); paramPos != params.end(); ++paramPos) {
	      std::cout << "    " << *paramPos << std::endl;
     }
     \endcode
     */
    virtual void getCommandParameters(std::vector<std::string>& params)
      const = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    /**
     Invokes the robot command.
     \par Synopsis cscExec->Robot()->invokeCommand(const std::string& command, bool background = false)
     \param[in] command
     \param[in] background
    */
    virtual void invokeCommand(const std::string& command,
	  bool background = false) = 0;

    /**
     Invokes the robot command for the specified site.
     \par Synopsis cscExec->Robot()->invokeCommand(const std::string& command, unsigned int site, bool background = false)
     \param[in] command
     \param[in] site
     \param[in] background
     */
    virtual void invokeCommand(const std::string& command, unsigned int site,
	  bool background = false) = 0;

    /**
     Invokes the robot command.
     \par Synopsis cscExec->Robot()->invokeCommand(const std::string& command, const std::string& param, bool background = false)
     \param[in] command
     \param[in] param
     \param[in] background
    */
    virtual void invokeCommand(const std::string& command,
	  const std::string& param, bool background = false) = 0;

    /**
     Invokes the robot command.
     \par Synopsis cscExec->Robot()->invokeCommand(const std::string& command, const std::string& param, unsigned int site, bool background = false)
     \param[in] command
     \param[in] param
     \param[in] site
     \param[in] background
    */
    virtual void invokeCommand(const std::string& command,
	  const std::string& param, unsigned int site, bool background = false)
	  = 0;

    /**
     Invokes the robot command.
     \par Synopsis cscExec->Robot()->invokeCommand(const std::string& command, const std::vector<unsigned int>& sites, bool background = false)
     \param[in] command
     \param[in] sites
     \param[in] background
    */
    virtual void invokeCommand(const std::string& command,
	  const std::vector<unsigned int>& sites, bool background = false) = 0;

    /**
     Invokes the robot command.
     \par Synopsis cscExec->Robot()->invokeCommand(const std::string& command, const std::string& param, const std::vector<unsigned int>& sites, bool background = false)
     \param[in] command
     \param[in] param
     \param[in] sites
     \param[in] background
    */
    virtual void invokeCommand(const std::string& command,
	  const std::string& param, const std::vector<unsigned int>& sites,
	  bool background = false) = 0;

    /**
     Sets robot parameters.
     \par Synopsis cscExec->Robot()->set(const std::string& token, signed int value)
     \param[in] token
     \param[in] value
    */
    virtual void set(const std::string& token, signed int value) = 0;

    /**
     Sets robot parameters.
     \par Synopsis cscExec->Robot()->set(const std::string& token, signed int value, unsigned int site)
     \param[in] token
     \param[in] value
     \param[in] site
    */
    virtual void set(const std::string& token, signed int value,
	  unsigned int site) = 0;

    /**
     Sets robot parameters.
     \par Synopsis cscExec->Robot()->set(const std::string& token, signed int value, const std::vector<unsigned int>& sites)
     \param[in] token
     \param[in] value
     \param[in] sites
     */
    virtual void set(const std::string& token, signed int value,
	  const std::vector<unsigned int>& sites) = 0;

    /**
     Sets robot parameters.
     \par Synopsis cscExec->Robot()->set(const std::string& token, const std::string& value)
     \param[in] token
     \param[in] value
    */
    virtual void set(const std::string& token, const std::string& value) = 0;

    /**
     Sets robot parameters.
     \par Synopsis cscExec->Robot()->set(const std::string& token, const std::string& value, unsigned int site)
     \param[in] token
     \param[in] value
     \param[in] site
    */
    virtual void set(const std::string& token, const std::string& value,
	  unsigned int site) = 0;

    /**
     Sets robot parameters.
     \par Synopsis cscExec->Robot()->set(const std::string& token, const std::string& value, const std::vector<unsigned int>& sites)
     \param[in] token
     \param[in] value
     \param[in] sites
     */
    virtual void set(const std::string& token, const std::string& value,
	  const std::vector<unsigned int>& sites) = 0;

    /**
     Returns robot parameters.
     \par Synopsis cscExec->Robot()->get(const std::string& token)
     \param[in] token
     \return std::string - value
    */
    virtual std::string get(const std::string& token) const = 0;

    /**
     Returns robot parameters.
     \par Synopsis cscExec->Robot()->get(const std::string& token, unsigned int site)
     \param[in] token
     \param[in] site
     \return std::string - value
    */
    virtual std::string get(const std::string& token, unsigned int site)
	  const = 0;

    /**
     Returns robot parameters.
     \par Synopsis cscExec->Robot()->get(const std::string& token, const std::vector<unsigned int>& sites)
     \param[in] token
     \param[in] sites
     \return std::map<unsigned int,std::string> - map a values indexed by site number
    */
    virtual std::map<unsigned int,std::string>get(const std::string& token,
	  const std::vector<unsigned int>& sites) const = 0;

    /**
     Returns robot parameters.
     \par Synopsis cscExec->Robot()->getAllSites(const std::string& token)
     \param[in] token
     \return std::map<unsigned int,std::string> - map a values indexed by site number
    */
    virtual std::map<unsigned int,std::string>getAllSites(
	  const std::string& token) const = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
};

#define  _CSC_ROBOT_INTERFACE_H_
#endif //_CSC_ROBOT_INTERFACE_H_
