
// Phx_tests.h
// Created  2010-07-02,  B. White

// This file contains function signatures and external declarations for
// Phoenix-specific DCV tests that reside in the system physical driver.
// See also Phx_tests.cpp

#if !defined(_PHX_TESTS_H_)
#define _PHX_TESTS_H_

class dcvGenericTest {
   public:
      dcvGenericTest() {};
      virtual ~dcvGenericTest() {};
      virtual void  init() = 0;
      virtual int   runTest() = 0;
      virtual void  cleanup() = 0;
};

class dcv_SimpleTest : public dcvGenericTest {
   public:
      virtual void  init()  {};
      virtual int   runTest();  // inherited
      virtual void  cleanup()  {};
};

#endif
