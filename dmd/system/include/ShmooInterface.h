#ifndef INCLUDE_EXEUTIL_SHMOOINTERFACE_H_HEADER_INCLUDED_BF9DD3D2
#define INCLUDE_EXEUTIL_SHMOOINTERFACE_H_HEADER_INCLUDED_BF9DD3D2
#include "CSCShmooParam.h"
#include "CSCShmooTestMethod.h"
/**
   Description:
   \n The Shmoo interface class allows for the creation of user defined
   shmoo paramters and tests.
   \n With these API's, the user defines the parameter to be varied
   for the shmoo test and the method for running the test using 
   that parameter. These API's also add the user parameters and test 
   methods to the system so that they are available from the Shmoo & Margin tool GUI.
   \n
   \n Note: Templates exist for writing the code required to implement a user
   shmoo. They are:
   \n $DMD/template/Standard_userShmooParam.h
   \n $DMD/template/Standard_userShmooParam.cpp
   \n $DMD/template/Standard_userShmooTestMethod.h
   \n $DMD/template/Standard_userShmooTestMethod.cpp
   \n
   \n Once the Shmoo Parameters and Shmoo Test Methods are defined, use the
   createParam() and createTestMethod() API's as defined below.
*/
//##ModelId=4060ED3F00CB
class CSCShmooInterface
{
 public:
     virtual ~CSCShmooInterface() {}

  /**
     Adds user customized Shmoo parameters. This must be called inside
     the user_shmoo() User Callback routine. The named parameter will then
     be available from the Shmoo & Margin Tool User tab in the Setups panel
     under the "Name" column.
     \par Synopsis cscExec->Shmoo()->createParam(CSCShmooParam* myShmoo)
     \param[in] myShmoo User shmoo parameter pointer
     \return void
     \par Example
     \code
     int user_shmoo() {

      // UserShmooParam is the class name for user defined parameter.
      UserShmooParam *userParam1 = new UserShmooParam;

      // Standard_userShmooParam1 is the user defined class using the
      // Standard_userShmooParam.h & Standard_userShmooParam.cpp templates
      userParam1 = new Standard_userShmooParam1("StandardParam1");
      cscExec->Shmoo()->createParam(userParam1);

      // Create as many as you like
      UserShmooParam *userParam2 = new UserShmooParam;
      userParam2 = new Standard_userShmooParam2("StandardParam2");
      cscExec->Shmoo()->createParam(userParam2);
     }
     \endcode
  */
   //##ModelId=406213A20269
   virtual void createParam(CSCShmooParam* myShmoo) = 0;

   /**
      Removes a user customize shmoo parameter.
      \par Synopsis cscExec->Shmoo()->removeParam(const std::string &paramName)
      \param[in] paramName The shmoo parameter name to be deleted.
      \return void
   */
   //##ModelId=406218FC0298
   virtual void removeParam(
      const std::string &paramName) = 0;

   /**
      Adds user customized Shmoo test methods. This must be called inside
      the user_shmoo() User Callback routine. The named test method will then
      be available from the Shmoo & Margin Tool Control tab in the "Name" pulldown 
      when the "User Defined" Method is selected.
      \par Synopsis cscExec->Shmoo()->createTestMethod(CSCShmooTestMethod *shmooTest)
      \param[in] shmooTest User shmoo test method pointer
      \return void
      \par Example
      \code
      int user_shmoo() {
         // CSCShmooTestMethod is the class name for the user defined method.
	 CSCShmooTestMethod *userTestMethod;

	 // Standard_userShmooTestMethod is the user defined class using the
	 // Standard_userShmooTestMethod.h & Standard_userShmooTestMethod.cpp templates
	 userTestMethod = new Standard_userShmooTestMethod("StandardTestMethod");
	 cscExec->Shmoo()->createTestMethod(userTestMethod);
      }
      \endcode
   */
   //##ModelId=406219B40258
   virtual void createTestMethod(
      CSCShmooTestMethod *shmooTest) = 0;

   /**
      Removes a user customize shmoo test method
      \par Synopsis cscExec->Shmoo()->removeTestMethod(const std::string &methodName)
      \param[in] methodName - The shmoo method name to be deleted
      \return void
   */
   //##ModelId=40621A440160
   virtual void removeTestMethod(
      const std::string &methodName) = 0;

};



#endif /* INCLUDE_EXEUTIL_SHMOOINTERFACE_H_HEADER_INCLUDED_BF9DD3D2 */
