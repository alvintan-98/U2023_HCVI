////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      AutoCompileTestSUT.cpp
//
// Description:
//  Software unit test for testing flex file revision check software.  This verifies
//  the compatibility of pattern binary files when the minor revision number is different
//  that the release.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <dev/UTLDigitalSupport.h>

#include "GX_PatternLV.h"

// TestObjA
class TestObjAData : public EVf_Section {
public:
    TestObjAData(const int* Data1, const int* Data2, const double* Data3): 
        EVf_Section(EVf_TestObj_A_ID), d1((int*)Data1), d2((int*)Data2), d3((double*)Data3) {}
    TestObjAData(int* Data1, int* Data2, double* Data3):
        EVf_Section(EVf_TestObj_A_ID), d1(Data1), d2(Data2), d3(Data3) {}
    ~TestObjAData() {}
    int  FlexWrite() {
        int bytes_written = 0;
        EVf_Section::FlexWrite();                         // write the section header
        bytes_written = FLWriteInt32(*d1);
        bytes_written = FLWriteInt32(*d2);
        bytes_written = FLWriteDouble(*d3);
        return bytes_written;
    }

    int  FlexRead() { 
        int bytes_read = 0;
        EVf_Section::FlexRead(); 
        int d1r, d2r;
        double d3r;
        sectionRev = GetSectionRevision();
        bytes_read = FLReadInt32(d1r);
        bytes_read = FLReadInt32(d2r);
        bytes_read = FLReadDouble(d3r);
        *d1 = d1r;
        *d2 = d2r;
        *d3 = d3r;
        return bytes_read;
    }
    void DebugDump(FILE* = stderr,unsigned int indent = 0) const {}
    const char* Id() const { return NULL; }
    int GetSectionRev() { return sectionRev; }

private:
    int* d1;
    int* d2;
    double* d3;
    int sectionRev;
};


// TestObjB
class TestObjBData : public EVf_Section {
public:
    TestObjBData(const std::vector<int>* Data): 
        EVf_Section(EVf_TestObj_B_ID), d1((std::vector<int>*)Data) {}
    TestObjBData(std::vector<int>* Data):
        EVf_Section(EVf_TestObj_B_ID), d1(Data) {}
    ~TestObjBData()  {}
    int  FlexWrite() {
        int bytes_written = 0;
        EVf_Section::FlexWrite();                         // write the section header
        int asize = d1->size();
        bytes_written = FLWriteInt32(asize);
        std::vector<int>::iterator viter;
        for (viter = d1->begin(); viter != d1->end(); viter++) {
            bytes_written = FLWriteInt32(*viter);
        }
        return bytes_written;
    }

    int  FlexRead() { 
        int bytes_read = 0;
        EVf_Section::FlexRead();    
        int asize = 0;
        bytes_read = FLReadInt32(asize);
        for (int index = 0; index < asize; index++) {
            int data;
            bytes_read = FLReadInt32(data);
            d1->push_back(data);
        }
        return bytes_read;
    }
    void DebugDump(FILE* = stderr,unsigned int indent = 0) const {}
    const char* Id() const { return NULL; }

private:
    std::vector<int>* d1;
};


// TestObjC
class TestObjCData : public EVf_Section {
public:
    TestObjCData(std::string str): 
        EVf_Section(EVf_TestObj_C_ID), strData(&str) {}
    TestObjCData(std::string* str):
        EVf_Section(EVf_TestObj_C_ID), strData(str) {}
    ~TestObjCData()  {}
    int  FlexWrite() {
        int bytes_written = 0;
        EVf_Section::FlexWrite(); 
        int strsize = strData->size();
        bytes_written += FLWriteInt32(strsize);      // write the size of the domain_group_name
        bytes_written += FLWriteInt8Array((int8*)strData->c_str(), strsize);   
        return bytes_written;
    }

    int  FlexRead() { 
        int bytes_read = 0;
        EVf_Section::FlexRead();  
        char temp_string[16384] = "";
        char* str_ptr = temp_string;
        bytes_read += FLReadString (str_ptr, 16384);
        (*strData) = temp_string;
        return bytes_read;
    }
    void DebugDump(FILE* = stderr,unsigned int indent = 0) const {}
    const char* Id() const { return NULL; }

private:
    std::string* strData;
};


// TestObjD
class TestObjDData : public EVf_Section {
public:
    TestObjDData(float* f1): 
        EVf_Section(EVf_Test_ID), fData(f1) {}
    TestObjDData(const float* f1):
        EVf_Section(EVf_Test_ID), fData((float*)f1) {}
    ~TestObjDData()  {}
    int  FlexWrite() {
        int bytes_written = 0;
        EVf_Section::FlexWrite(); 
        bytes_written += FLWriteFloat(*fData);
        return bytes_written;
    }

    int  FlexRead() { 
        int bytes_read = 0;
        float f1;
        EVf_Section::FlexRead();  
        bytes_read += FLReadFloat (f1);
        *fData = f1;
        return bytes_read;
    }
    void DebugDump(FILE* = stderr,unsigned int indent = 0) const {}
    const char* Id() const { return NULL; }

private:
    float* fData;
};




struct Data_t {
    bool containsA;
    bool containsB;
    bool containsCD;
    int d1;
    int d2;
    double d3;
    std::vector<int> varray;
    std::string str;
    float f1;
};

class TestFlexRev {
public:
    TestFlexRev(EVf_FlexFile* ffptr) : fileptr(ffptr) {}
    ~TestFlexRev() {}
    
    void PresetSectionRevsions (const std::vector<int>& secRevs) {
        EVf_FlexFile::PresetSectionRevsions(secRevs);
    }
    void PresetRevisionChangeData(std::vector<minorRevisionChangeData> revChanges) {
        EVf_FlexFile::PresetRevisionChangeData(revChanges);        
    }
    void UpdaeRelaseRevsion(int majorRev, int minorRev) {
        fileptr->UpdaeRelaseRevsion(majorRev, minorRev);
    }
private:
    EVf_FlexFile* fileptr;
};



bool CheckPatternCksum ()
{
    std::cout << "---------------------------------------------" << std::endl;
    std::cout << " Start of Pattern CKSUM test " << std::endl;
    std::cout << "---------------------------------------------" << std::endl;
    char buff[256];

    system( "rm -rf Patterns.cksum.txt");
    system( "rm -rf Patterns.cksum.sorted.gold");
    sprintf(buff, "cksum *.upf | sort > Patterns.cksum.txt");
    if (system(buff) != 0 ) {
        std::cout << "Error generating cksum file: Patterns.cksum.txt" << std::endl;
        return false;
    }

    // sort the gold file so the contents are the same order as the Patterns.cksum.txt file
    if (system("cat Patterns.cksum.gold | sort >Patterns.cksum.sorted.gold") != 0) {
        std::cout << "Error generating sorted cksum file: Patterns.cksum.sorted.gold" << std::endl;
        return false;
    }
    
    sprintf(buff, "diff -q Patterns.cksum.sorted.gold Patterns.cksum.txt");
    if (system(buff) != 0 ) {
        std::cout << "Error comparing cksum file: Patterns.cksum.txt with Patterns.cksum.sorted.gold" << std::endl;
        return false;
    }

    return true;
}



void CreateTestFile(EVf_OpenMode openMode,
                    const char* fileName, 
                    std::vector<int> secRevs, 
                    std::vector<minorRevisionChangeData> revChanges,
                    Data_t& sectionData,
                    int expectedRev,
                    int releaseMajorRev,
                    int releaseMinorRev
                  )
{

    IMPORT_UT_CONTEXT();
    
    bool status = true;

   // create a upf file using the rev number information from the current release.
   EVf_FlexFile* fileptr = NULL;
   EVf_FlexToc* file_toc = NULL;
   EVf_FileArch file_arch = EVf_Native;
   
   fileptr = new EVf_FlexFile(file_arch); 
   CHECK(fileptr != NULL);
   

   // set the path to the flex file
   fileptr->SetDirName("./"); 

   cout << "Creating " << fileName << ".upf" << endl;
 
   TestFlexRev testRev(fileptr);
   testRev.PresetSectionRevsions(secRevs);
   testRev.PresetRevisionChangeData(revChanges);
   testRev.UpdaeRelaseRevsion(releaseMajorRev, releaseMinorRev);

   // open the flex file
   file_toc = fileptr->OpenFile(openMode, fileName, ".upf"); 
   CHECK(file_toc != NULL);
   
   // write some data to the filex
   if (sectionData.containsA) {
       TestObjAData* testa = new TestObjAData(&sectionData.d1, &sectionData.d2, &sectionData.d3);
       file_toc->SubmitSection(testa);
       delete testa;
   }

   if (sectionData.containsB) {
       TestObjBData* testb = new TestObjBData(&sectionData.varray);
       file_toc->SubmitSection(testb);
       delete testb;
   }

   if (sectionData.containsCD) {
       TestObjCData* testc = new TestObjCData(&sectionData.str);
       file_toc->SubmitSection(testc);
       delete testc;

       TestObjDData* testd = new TestObjDData(&sectionData.f1);
       file_toc->SubmitSection(testd);
       delete testd;

   }

   // close the file
   fileptr->CloseFile();

   int fileMinorRev = fileptr->GetFileMinorRevision();
   CHECK_EQUAL(expectedRev, fileMinorRev);

   delete fileptr;
}


void ReadTestFile(const char* fileName, 
                  std::vector<int> secRevs, 
                  bool compatible,
                  Data_t& expectData,
                  int sectionRev = -1,
                  bool modifyReleaseRev = false,
                  int majorRev = 0,
                  int minorRev = 0)
{
   bool status = true;
    IMPORT_UT_CONTEXT();

   // create a upf file using the rev number information from the current release.
   EVf_FlexFile* fileptr = NULL;
   EVf_FileArch file_arch = EVf_Native;
   EVf_FlexToc* file_toc = NULL;
   
   fileptr = new EVf_FlexFile(file_arch); 
   CHECK(fileptr != NULL);

   // set the path to the flex file
   fileptr->SetDirName("./"); 

   TestFlexRev testRev(fileptr);
   testRev.PresetSectionRevsions(secRevs);
   if (modifyReleaseRev)
       testRev.UpdaeRelaseRevsion(majorRev, minorRev);
   
   cout << "Reading " << fileName << ".upf" << endl;

   // open the flex file
   file_toc = fileptr->OpenFile(EVf_ReadOnly, fileName, ".upf"); 
   if (compatible)
       CHECK(file_toc != NULL);
   else {
       delete fileptr;
       return;
   }
 
   // write some data to the file
   int d1 = 0;
   int d2 = 0;
   double d3 = 0.0;

   TestObjAData* testa = new TestObjAData(&d1, &d2, &d3);
   int bytes_read = file_toc->RetrieveSection(testa);
   if (expectData.containsA) {
       CHECK(bytes_read > 0);
       CHECK(d1 == expectData.d1);
       CHECK(d2 == expectData.d2);
       CHECK(d3 == expectData.d3);
       if (sectionRev >= 0) {
           int fileSectRec = testa->GetSectionRev();
           CHECK_EQUAL(sectionRev, fileSectRec);
       } 
   }
   delete testa;

   std::vector<int> rvector;
   TestObjBData* testb= new TestObjBData(&rvector);
   bytes_read = file_toc->RetrieveSection(testb);
   if (expectData.containsB) {
       CHECK(bytes_read > 0);
       CHECK(rvector == expectData.varray);
   }
   delete testb;

   std::string rstr;
   TestObjCData* testc = new TestObjCData(&rstr);
   bytes_read = file_toc->RetrieveSection(testc);

   float fData;
   TestObjDData* testd = new TestObjDData(&fData);
   int bytes_readf = file_toc->RetrieveSection(testd);

   if (expectData.containsCD) {
       CHECK(bytes_read > 0);
       CHECK(rstr == expectData.str);
       
       CHECK(bytes_readf >0);
       CHECK(fData == expectData.f1);
   }
   delete testc;
   delete testd;


   // close the file
   fileptr->CloseFile();
   delete fileptr;
}




TEST (CheckPatternCompileErrors)

{

    bool status = true;

    // Create Rev 0 version of the file contains EVf_TestObj_A_ID

    std::vector<int> secRevs;
    std::vector<minorRevisionChangeData> revChanges;
    std::vector<int> writeVec;
    std::vector<int> writeVec2 = {20, 34, 55, 77, 88};
    std::string writeStr;
    std::string writeStr2("test string");

    Data_t data1 = { true, false, false, 9, 3, 10.23, writeVec, writeStr, 1.1};
    CreateTestFile(EVf_Create, "testR0U0", secRevs, revChanges, data1, 0, 27, 0);
    CreateTestFile(EVf_Create, "testModR0U0", secRevs, revChanges, data1, 0, 27, 0);



    // Create a Rev 1 version of the file, contains EVf_TestObj_A_ID and EVf_TestObj_B_ID (new)
    secRevs.resize(7);
    minorRevisionChangeData changeData(1);                                               // new minor revision number is 1
    changeData.GetSectionChanges().push_back(sectionChangeData(EVf_TestObj_B_ID, 0));    // caused by adding  EVf_TestObj_B_ID to section revision 0
    revChanges.push_back(changeData);
    Data_t data2= { true, true, false, 4, 55, 770.11, writeVec2, writeStr, 2.2};
    CreateTestFile(EVf_Create,"testR1U1", secRevs, revChanges, data2, 1, 27, 1);
    


    // Create a Rev 2 version of the file, using Rev2 release data, contains modified EVf_TestObj_A_ID 
    secRevs[EVf_TestObj_A_ID] = 1;
    std::vector<minorRevisionChangeData> revChangesRev2;
    minorRevisionChangeData changeDataRev2a(1);                                            // new minor revision number is 1
    changeDataRev2a.GetSectionChanges().push_back(sectionChangeData(EVf_TestObj_B_ID, 0)); // caused by adding  EVf_TestObj_B_ID to section revision 0
    revChangesRev2.push_back(changeDataRev2a);
    minorRevisionChangeData changeDataRev2b(2);                                            // new minor revision number is 2
    changeDataRev2b.GetSectionChanges().push_back(sectionChangeData(EVf_TestObj_A_ID, 1)); // caused by change in EVf_TestObj_A_ID to section revision 1
    revChangesRev2.push_back(changeDataRev2b);
    Data_t data3 = { true, false, false, 6, 1, 7.44, writeVec, writeStr, 3.3};
    CreateTestFile(EVf_Create,"testR2U2", secRevs, revChangesRev2, data3, 2, 27, 2);


    // Create a Rev 3 version of the file, using Rev3 release data, contains modified EVf_TestObj_A_ID and EVf_TestObj_C_ID  
    secRevs.resize(8, 0);
    minorRevisionChangeData changeDataRev2c(3);                                             // new minor revision number is 3
    changeDataRev2c.GetSectionChanges().push_back(sectionChangeData(EVf_TestObj_C_ID, 0));  // caused by new EVf_TestObj_C_ID section revision 0
    changeDataRev2c.GetSectionChanges().push_back(sectionChangeData(EVf_Test_ID, 0));       // and new EVf_Test_ID section revision 0
    revChangesRev2.push_back(changeDataRev2c);
    Data_t data4 = { true, false, true, 6, 1, 7.44, writeVec, writeStr2, 4.4};
    CreateTestFile(EVf_Create,"testR3U3a", secRevs, revChangesRev2, data4, 3, 27, 3);


    // Create a Rev 3 version of the file, using Rev3 release data, contains EVf_TestObj_B_ID and (EVf_TestObj_C_ID/EVf_Test_ID)
    Data_t data5 = { false, true, true, 6, 1, 7.44, writeVec2, writeStr2, 5.5};
    CreateTestFile(EVf_Create,"testR3U3b", secRevs, revChangesRev2, data5, 3, 27, 3);


    // Create a Rev 1 version of the file, using Rev3  release data, contains EVf_TestObj_B_ID
    Data_t data6 = { false, true, false, 9, 3, 10.23, writeVec2, writeStr, 6.6};
    CreateTestFile(EVf_Create,"testR3U1", secRevs, revChangesRev2, data6, 1, 27, 3);

    // Create a Rev 2 version of the file, using Rev3  release data, contains modified EVf_TestObj_A_ID
    CreateTestFile(EVf_Create,"testR3U2", secRevs, revChangesRev2, data3, 2, 27, 3);

    minorRevisionChangeData changeDataRev2d(4);                                               // new minor revision number is 4
    changeDataRev2d.GetSectionChanges().push_back(sectionChangeData(EVf_TestObj_A_ID, 2));    // caused by new EVf_TestObj_A_ID section revision 2
    secRevs[EVf_TestObj_A_ID] = 2;
    revChangesRev2.push_back(changeDataRev2d);
    CreateTestFile(EVf_Create,"testR4U4", secRevs, revChangesRev2, data3, 4, 27, 4);


    // Create a Rev 1 version of the file, using Rev4 release data, contains EVf_TestObj_B_ID (new)
    Data_t data8= { false, true, false, 4, 55, 770.11, writeVec2, writeStr, 7.7};
    CreateTestFile(EVf_Create,"testModR1U1", secRevs, revChangesRev2, data8, 1, 27, 4);
    CreateTestFile(EVf_Create,"testMod2R1U1", secRevs, revChangesRev2, data8, 1, 27, 4);


    // Test updating an existing file and verify the correct revision is created


    // update contents of existing section (minor revision number should stay the same)
    CreateTestFile(EVf_Update, "testMod2R1U1", secRevs, revChangesRev2, data8, 1, 27, 4);

    // update contents of existing section EVf_TestObj_A_ID, now should be rev 4
    CreateTestFile(EVf_Update, "testModR0U0", secRevs, revChangesRev2, data1, 4, 27, 4);
   
    // update contents by adding new section to the file, contains EVf_TestObj_B_ID and (EVf_TestObj_C_ID/EVf_Test_ID)  after mod (new minor revision number based on new contents)
    CreateTestFile(EVf_Update,"testModR1U1", secRevs, revChangesRev2, data5, 3, 27, 4);


    // Read Rev 0 upf with Rev 0 release    
    secRevs.clear();
    ReadTestFile("testR0U0", secRevs, true,  data1, 0);

    // read new version of upf (rev 1) with new section of data (with rev 0 release)
    secRevs.resize(6);  // make the TestObjBData be read as a new section
    ReadTestFile("testR1U1", secRevs, true,  data2);

    // read new version of upf (rev 2) with modified section EVf_TestObj_A_ID data (with rev 0 release)
    ReadTestFile("testR2U2", secRevs, false,  data3, 1);

    // read new version of upf (rev 3) with modified section EVf_TestObj_A_ID and new (EVf_TestObj_C_ID/EVf_Test_ID), (with rev 0 release)
    secRevs.resize(7);  // make the TestObjCData be read as a new section
    ReadTestFile("testR3U3a", secRevs, false,  data4, 1);

    // read new version of upf (rev 3) with section of EVf_TestObj_B_ID and new (EVf_TestObj_C_ID/EVf_Test_ID) data
    ReadTestFile("testR3U3b", secRevs, true,  data5);

    // read new version of upf (rev 1) with new EVf_TestObj_B_ID
    ReadTestFile("testR3U1", secRevs, true,  data6);

    // read  upf (rev 2) with modified EVf_TestObj_A_ID
    ReadTestFile("testR3U2", secRevs, false,  data3, 1);

    // read  upf (rev 4) with modified EVf_TestObj_A_ID
    ReadTestFile("testR4U4", secRevs, false,  data3, 2);

    // fail major rev release (28) != major rev file (27)
    ReadTestFile("testR0U0", secRevs, false,  data1, 0, true, 28, 0);

    // read upf (rev 1) with new EVf_TestObj_B_ID, with release 27. 5  (old version or upf than release)
    secRevs[EVf_TestObj_A_ID] = 2;
    ReadTestFile("testR3U1", secRevs, true,  data6, 0, true, 27, 5);

    ReadTestFile("testR3U1", secRevs, true,  data6, 0, true, 27, 5);


    // read upf (rev 1) with section of EVf_TestObj_B_ID 
    ReadTestFile("testMod2R1U1", secRevs, true, data8, 0, true, 27, 4);

    // read upf (rev 4) with modified section of EVf_TestObj_A_ID 
    ReadTestFile("testModR0U0", secRevs, true, data1, 2, true, 27, 4);

    // read upf (rev 3) with updated section  EVf_TestObj_B_ID and (EVf_TestObj_C_ID/EVf_Test_ID)
    ReadTestFile("testModR1U1", secRevs, true, data5, 0, true, 27, 4);


    status = CheckPatternCksum();
    CHECK(status == true);
}


bool PreSetupPattern()
{
    system("rm -f *upf*");
    return true;
}

bool PostSetup(void)
{
    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("FlexRevTest.una", PreSetupPattern, PostSetup);

