#ifndef _CSC_USER_FLAG_INTERFACE_H_
#define _CSC_USER_FLAG_INTERFACE_H_

#include <map>
#include <string>

/**
   Description:
   \n The User Flag interface class allows for the creation of persistent 
   user flags (variables) that can be accessed anywhere in the test program.
   \n The User Flag class is intended to be used in conjunction with
   the command line interface. The values of the flags can be changed from
   the dmd_exe> prompt using the UserFlagSetInt command for example so when the
   flag is read in the test program different code will be executed.
   \n
   \n Note: There are three data types supported: double, int and string. Since
   each type is stored separately the same flag name may be used for each type.
*/
class CSCUserFlagInterface
{
  public:
      virtual ~CSCUserFlagInterface() {}

  /**
     Assigns the specified unsigned int value to the specified user flag.
     \par Synopsis cscExec->UserFlag()->setInt(const std::string &keyword, const unsigned int value)
     \param[in] keyword user flag keyword (variable name)
     \param[in] value value to set
     \return void
     \code
     int user_load() {
         cscExec->UserFlag()->setInt("debug_levels", 0)
	 return 0;
     }

     int user_main() {
         ...
	 if (cscExec->UserFlag()->getInt("debug_levels") == 1) {
	    // do a shmoo or some other debug task
         }
	 ...
     }
     \endcode
  */
  virtual void setInt(const std::string &keyword, const unsigned int value) = 0; 
  
  /**
     Assigns the specified double value to the specified user flag.
     \par Synopsis cscExec->UserFlag()->setDouble(const std::string &keyword, const double value)
     \param[in] keyword user flag keyword (variable name)
     \param[in] value value to set
     \return void
     \see Detailed example in setInt()
  */
  virtual void setDouble(const std::string &keyword, const double value) = 0;

  /**
     Assigns the specified string value to the specified user flag.
     \par Synopsis cscExec->UserFlag()->setString(const std::string &keyword, const std::string &value)
     \param[in] keyword user flag keyword (variable name)
     \param[in] value value to set
     \return void
     \see Detailed example in setInt()
  */
  virtual void setString(const std::string &keyword, const std::string &value) = 0;

  /**
     Returns the value of an unsigned int user flag. The user flag must have
     previously been assigned a value with a call to setInt().
     \par Synopsis cscExec->UserFlag()->getInt(const std::string &keyword)
     \param[in] keyword user flag keyword (variable name)
     \return unsigned int - value of the keyword (variable name)
     \see Detailed example in setInt()
  */
  virtual unsigned int getInt(const std::string &keyword) const = 0;

  /**
     Returns the value of a double user flag. The user flag must have
     previously been assigned a value with a call to setDouble().
     \par Synopsis cscExec->UserFlag()->getDouble(const std::string &keyword)
     \param[in] keyword user flag keyword (variable name)
     \return double - value of the keyword (variable name)
     \see Detailed example in setInt()
  */
  virtual double getDouble(const std::string &keyword) const = 0;

  /**
     Returns the value of a string user flag. The user flag must have
     previously been assigned a value with a call to setString().
     \par Synopsis cscExec->UserFlag()->getString(const std::string &keyword)
     \param[in] keyword user flag keyword (variable name)
     \return std::string - value of the keyword (variable name)
     \see Detailed example in setInt()
  */
  virtual std::string getString(const std::string &keyword) const = 0;

  /**
     Returns true if the int flag has been created with setInt().
     \par Synopsis cscExec->UserFlag()->checkIntExists(const std::string &keyword)
     \param[in] keyword user flag keyword (variable name)
     \return bool true if it exists, false if not
  */
  virtual bool checkIntExists(const std::string &keyword) const = 0;


  /**
	 Returns true if the double flag has been created with setDouble().
	 \par Synopsis cscExec->UserFlag()->checkDoubleExists(const std::string &keyword)
	 \param[in] keyword user flag keyword (variable name)
	 \return bool true if it exists, false if not
  */
  virtual bool checkDoubleExists(const std::string &keyword) const = 0;

  /**
	 Returns true if the string flag has been created with setString().
	 \par Synopsis cscExec->UserFlag()->checkStringExists(const std::string &keyword)
	 \param[in] keyword user flag keyword (variable name)
	 \return bool true if it exists, false if not
  */
  virtual bool checkStringExists(const std::string &keyword) const = 0;

};
#endif
