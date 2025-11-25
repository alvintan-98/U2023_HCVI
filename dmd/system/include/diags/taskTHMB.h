#ifndef __THMB_TASK_H__
#define __THMB_TASK_H__

//////////////////////////////////////////////////////////////////
//
//      An example of Task class.
//      (Actually, to creatre a new task, you may copy this file
//      with another name, change XXX below to your task name and
//      start to customize it
//
//////////////////////////////////////////////////////////////////

#include "dcTaskBase.h"
#include "CTHMBDiagTools.h"
#include <string>

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Testclass for version number tests
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class taskTHMBTestVersionRegister: public CSCTHMBTaskBase
{
   std::string m_strSerNumber;
   std::string m_strRevNumber;

 public:
   // Construction/destruction
   taskTHMBTestVersionRegister();
   virtual ~taskTHMBTestVersionRegister();

   // Overrided:
   virtual void registerTask();
   virtual bool test();
}; // TestVersionRegister

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Testclass for ADC Interface Voltage tests
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class taskTHMBTestADCInterfaceVoltage: public CSCTHMBTaskBase
{
   std::string m_strSerNumber;
   std::string m_strRevNumber;

 public:
   // Construction/destruction
   taskTHMBTestADCInterfaceVoltage();
   virtual ~taskTHMBTestADCInterfaceVoltage();

   // Overrided:
   virtual void registerTask();
   virtual bool test();
}; // TestADCInterfaceVoltage

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Testclass for Input Output
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class taskTHMBTestSetInputOutput: public CSCTHMBTaskBase
{
   std::string m_strSerNumber;
   std::string m_strRevNumber;

 public:
   taskTHMBTestSetInputOutput();
   virtual ~taskTHMBTestSetInputOutput();
   
   // Overrided:
   virtual void registerTask();
   virtual bool test();
}; // TestSetInputOutput

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Testclass for AND/OR Event bundeling/qualification
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/*class taskTHMBAndOrEventTest: public CSCTHMBTaskBase
{
   std::string m_strSerNumber;
   std::string m_strRevNumber;

 public:
   taskTHMBAndOrEventTest();
   virtual ~taskTHMBAndOrEventTest();

   // Overrided:
   virtual void registerTask();
   virtual bool test();
}; // AndOrEventTest*/

#endif // __THMB_TASK_H__
