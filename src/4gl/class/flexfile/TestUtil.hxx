//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: TestUtil.hxx
// Created: Jun 12, 1997
// Description:
//

#ifndef TESTUTIL_HXX
#define TESTUTIL_HXX


//##################################################################################################
//# EVf_FlexTestUtil - used to perform regression tests on the flexfile object. This class
//# is used by creating a new instance for each object you are testing and creating the Execute
//# method to test the object. The EVf_FlexTestUtil class is a friend to all the classes used in the
//# flexfile and thus has access to the internal variables used by the flex file objects. Using
//# the internal contents of the object is the only way to make sure the object is working
//# correctly.
//##################################################################################################
class EVf_FlexTestUtil {
public:
  // ---------------------------------------------------------------------------------
  // Constructor, The test_name is set, this is used to display the test name
  //              as part of the string that gets output by each test. Also initializes
  //              num_tests, num_pass, and num_fail.
  // ---------------------------------------------------------------------------------
  EVf_FlexTestUtil(const char* test_name, int display);
  
  // ---------------------------------------------------------------------------------
  // Destructor
  // ---------------------------------------------------------------------------------
  virtual ~EVf_FlexTestUtil();
  
  // ---------------------------------------------------------------------------------
  // Test the condition supplied by the user, reports the line_num, and message
  // as output if the data member is false. If the test fails and cont is false
  // the testing will stop.
  // ---------------------------------------------------------------------------------
  void test (int line_num, int cond_value, const char* message, int cont = 1);
  
  // ---------------------------------------------------------------------------------
  // displays the summary information
  // ---------------------------------------------------------------------------------
  void summary ();
  
protected:
  int verbose;
  const char* test_name;
  int num_tests;
  int num_fails;
  int num_pass;
  
  // ---------------------------------------------------------------------------------
  // execute the tests for the object under test. Returns the number of errors.
  // ---------------------------------------------------------------------------------
  virtual int Execute() = 0;
  
};


#endif



