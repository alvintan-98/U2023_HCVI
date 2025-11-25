//
// 	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.
//
// 	Module: TestId.hxx - header file for the TestId class.
//
// 	Created: Don Organ  April 17, 1992
//
// 	This class is the enVision answer to "test-numbers". There is a
// 	document title "enVision 3GL DataLogging" which describes this
// 	concept. It is intended that there be only one object of this class,
// 	and that is in the TestProgram Object.
//

#ifndef TEST_ID_HXX
#define TEST_ID_HXX
#include <sm_chrptr.hxx>

class ev_TestId
{
   public:
      enum DataType
      {
         IsInteger,
         IsString,
         IllegalDataType
      };
      enum IntegerMode
      {
         Concat,
         Add,
         IllegalIntegerMode
      };
      enum TestIdChanges
      { 
         DEFAULT_VALUE = 0x0, 
         DEF_GENERATOR = 0x1, 
         DEF_INT = 0x2, 
         CONCAT_STRING = 0x4, 
         MODE = 0x8
      };

      ev_TestId();
      ~ev_TestId();

      DataType GetMajorIdType() const;
      DataType GetMinorIdType() const;

      const char* GetTestId() const;
      int GetTestIdInt() const;
      const char* GetMajorId() const;
      int GetMajorIdInt() const;
      const char* GetMinorId() const;
      int GetMinorIdInt() const;

      void SetMajorId(const char*);
      void SetMajorId(int);
      void SetMinorId(const char*);
      void SetMinorId(int);

      void SetConcatString(const char*);
      const char* GetConcatString() const;

      void SetMode(IntegerMode);
      IntegerMode GetMode() const;

      int GetNextMajorIdDefault(); // Increments the value.
      int GetMajorIdDefault() const;  // No increment.
      void SetNextMajorIdDefault(int);
      void FormatNextMajorIdDefault(char* buf, int buflen);
      // Deals with type DataType of the major id. Whatever it is, it gets
      // sprintf'd into the given buffer unless it's too long. If it's too long,
      // then buf will contain only a NULL character on exit.
      
      void SetGeneratorString(const char*);
      const char* GetGeneratorString() const;

      TestIdChanges GetFieldChangeStatus() const { return FieldChangeStatus; }
      static const char* Name(DataType);
      static DataType NameToDataType(const char*);

      static const char* Name(IntegerMode);
      static IntegerMode NameToIntegerMode(const char*);

      void DebugDump(FILE *fout=stderr, int indent=0) const;
      void Save (FILE * file = stderr, int indent = 0);

   private:
  
      // diana, spr111884 - replace shared memory strings with fixed size buffers
      // see history comments in TestId.cxx for full explanation -- these sizes were
      // chosen so that with the addition of 1 for the null character, padding is avoided
      enum TestIdConstants {
        MAX_CONCAT_STR_LEN = 3,
        MAX_DEF_GEN_LEN = 7,
        MAX_STRING_ID_LEN = 31
      };
      char MajorIdString[MAX_STRING_ID_LEN+1];
      int MajorIdInt;
      DataType MajorIdType;

      char MinorIdString[MAX_STRING_ID_LEN+1];
      int MinorIdInt;
      DataType MinorIdType;

      char MajorIdDefaultGenerator[MAX_DEF_GEN_LEN+1];
      int MajorIdDefaultInt;
      char ConcatString[MAX_CONCAT_STR_LEN+1];
      IntegerMode Mode;
      TestIdChanges FieldChangeStatus;
      // indicates whether MajorIdDefaultGenerator and ConcatString fields have
      // been modified 

      ev_TestId(ev_TestId&);    // Don't use
      ev_TestId& operator=(ev_TestId&);    // Don't use
};



#endif
