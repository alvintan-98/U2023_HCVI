// ****************************** Unison ***************************************
// TestProgramSection.cpp
// Unit test code for 
// ****************************** Unison ***************************************


#include <unit_test/LtxSutMacros.h>
#include <UTL_ModelSupport.h>
#include <UTLProgramSection.h>

TEST(PROGRAM_SECTION_TEST)
{
    std::cout << "Start of PROGRAM_SECTION_TEST" << std::endl;
    //==========================
    // Test ID Object
    //==========================

    // ID has to be allocated
    UTLProgramSection *my_sec_1 = new UTLProgramSection(33);
    CHECK(my_sec_1->GetId() == 0);
    CHECK(my_sec_1->Valid() == false);

    // alloaction an ID two times should get the same value
    my_sec_1->AllocId();
    unsigned int my_id = my_sec_1->GetId();
    my_sec_1->AllocId();
    CHECK(my_sec_1->GetId() == my_id);
    CHECK(my_sec_1->GetType() == UTLProgramSection::PST_Invalid);

    // alloaction an CacheID two times should get the same value
    unsigned int my_cache_id = my_sec_1->AllocCacheId();
    CHECK(my_sec_1->AllocCacheId() == my_cache_id);

    // check set/get of section type
    my_sec_1->SetType(UTLProgramSection::PST_DigitalSetup);
    CHECK(my_sec_1->GetType() == UTLProgramSection::PST_DigitalSetup);

    // intruducing the second section object
    UTLProgramSection my_sec_2;
    CHECK(my_sec_2.GetId() == 0);
    my_sec_2.AllocId();
    my_sec_2.AllocCacheId();

    delete my_sec_1;

    // introducing the third section object
    // ID and CacheID are recycled
    UTLProgramSection my_sec_3;
    my_sec_3.AllocId();
    my_sec_3.AllocCacheId();
    CHECK(my_sec_3.GetId() == my_id);
    CHECK(my_sec_3.AllocCacheId() == my_cache_id);
    CHECK(my_sec_3.GetType() == UTLProgramSection::PST_Invalid);

    // constructor
    UTLProgramSection also_sec_2(my_sec_2.GetId());
    CHECK(also_sec_2.GetId() == my_sec_2.GetId());

    // copy constructors
    UTLProgramSection also_sec_3(my_sec_3);
    CHECK(also_sec_3.GetId() == my_sec_3.GetId());

    // assignment constructors
    UTLProgramSection again_sec_2;
    again_sec_2 = my_sec_2.GetId();
    CHECK(again_sec_2.GetId() == my_sec_2.GetId());

    UTLProgramSection again_sec_3;
    again_sec_3 = my_sec_3;
    CHECK(again_sec_3.GetId() == my_sec_3.GetId());

    // there are three usgaes to ID for my_sec_2 and my_sec_3
    my_sec_2.RemoveAdditionalUsage();
    my_sec_2.RemoveAdditionalUsage();
    my_sec_2.RemoveAdditionalUsage();

    my_sec_3.AddAdditionalUsage();
    my_sec_3.RemoveAdditionalUsage();
    my_sec_3.RemoveAdditionalUsage();
    my_sec_3.RemoveAdditionalUsage();

    // The ID object for my_sec_2 is deleted now.
    CHECK(my_sec_2.GetId() == 0);
    CHECK(my_sec_2.Valid() == false);

    // The ID object for my_sec_3 is NOT deleted yet.
    CHECK(my_sec_3.GetId() != 0);
    CHECK(my_sec_3.Valid() == true);

    my_sec_3.RemoveAdditionalUsage();

    // The ID object for my_sec_3 is deleted now.
    CHECK(my_sec_3.GetId() == 0);
    CHECK(my_sec_3.Valid() == false);

    //==========================
    // Test Subsections
    //==========================

    // three new sections
    UTLProgramSection new_sec_1;
    new_sec_1.AllocId();
    UTLProgramSection new_sec_2;
    new_sec_2.AllocId();
    UTLProgramSection new_sec_3;
    new_sec_3.AllocId();

    // two bitsets for three sections
    boost::dynamic_bitset<> bitset_2(2);
    bitset_2[1] = true;
    boost::dynamic_bitset<> bitset_3(3);
    bitset_3[2] = true;

    std::string bitset_name = "Boards";
    new_sec_2.SetBitSet(bitset_name, bitset_2);
    new_sec_3.SetBitSet(bitset_name, bitset_3);

    // union of the above two bitsets
    boost::dynamic_bitset<> bitset_1(3);
    bitset_1[1] = true;
    bitset_1[2] = true;

    // make new_sec_1 and new_sec_3 to be sub-section of new_sec_2
    CHECK(new_sec_2.GetNumSubSections() == 0);
    new_sec_2.AddSubSection(new_sec_3.GetId());
    new_sec_2.AddSubSection(new_sec_1);

    // new_sec_2 has 2 sub-sections
    CHECK(new_sec_2.GetNumSubSections() == 2);

    // new_sec_2 is dirty because new subsections have been added to it
    CHECK(new_sec_2.IsDirty() == true);
    //new_sec_2.UpdateFromSubSections();

    // only children's bitset will be totalled up
    //CHECK(new_sec_2.GetBitSet(bitset_name) == bitset_3);

    // remove a sub-section
    new_sec_2.RemoveSubSection(new_sec_3);
    CHECK(new_sec_2.GetNumSubSections() == 1);
    // std::cout << "new_sec_2.GetNumSubSections() = " << new_sec_2.GetNumSubSections() << std::endl;
    CHECK(new_sec_2.GetSubSectionId(0) == new_sec_1.GetId());
    // std::cout << "new_sec_2.GetSubSectionId(0) = " << new_sec_2.GetSubSectionId(0) << ", new_sec_1.GetId() = " << new_sec_1.GetId()<< std::endl;
    boost::dynamic_bitset<> bitset_0;
    CHECK(new_sec_2.GetBitSet(bitset_name) == bitset_0);
    // std::cout << "new_sec_2.GetBitSet(bitset_name) = " << new_sec_2.GetBitSet(bitset_name) << ", bitset_2 = " << bitset_2 << std::endl;

    // check set/get of section type
    new_sec_1.SetType(UTLProgramSection::PST_TestGroup);
    new_sec_2.SetType(UTLProgramSection::PST_CTestGroup);
    new_sec_3.SetType(UTLProgramSection::PST_CSection);
    CHECK(new_sec_1.GetType() == UTLProgramSection::PST_TestGroup);
    CHECK(new_sec_2.GetType() == UTLProgramSection::PST_CTestGroup);
    CHECK(new_sec_3.GetType() == UTLProgramSection::PST_CSection);

    std::cout << "End of PROGRAM_SECTION_TEST" << std::endl;
}

SIMPLE_RUN_ALL();

