////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unistd.h>
#include "unit_test/LtxSutMacros.h"
#include "EVO_AliasMap.hxx"
#include "object_load.hxx"


//-----------------------------------------------------------------------------
TEST(TRANSLATE_TO_ASCII_TEST)
{
  std::cout << "TRANSLATE_TO_ASCII_TEST" << std::endl;

  BaseSymbol *aliasMap = TR_FindSymbol("MSDMap", EV_ALIAS_MAP);
  CHECK(aliasMap);
  if (!aliasMap)
    return;

  // remove the previous file
  unlink("save.uno");

  // save to a file
  ObjectProcess::StandAloneSaving("save.uno", aliasMap);

  // compare the ascii files ignoring the first line
  CHECK(system("diff -I Unison: ../AliasMap.uno save.uno") == 0);
}

TEST(GET_PARTNER_ALIAS_TEST)
{
    std::cout << "GET_PARTNER_ALIAS_TEST" << std::endl;

      UNO_AliasMap* aliasMap = dynamic_cast<UNO_AliasMap*>(TR_FindSymbol("MSDMap", EV_ALIAS_MAP));
      CHECK(aliasMap != 0);

      if (!aliasMap)
        return;

      int targetAliasId = aliasMap->AliasToAliasId('0');
      int aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      char alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('0', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('1', alias);

      targetAliasId = aliasMap->AliasToAliasId('1');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('0', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('1', alias);

      targetAliasId = aliasMap->AliasToAliasId('L');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('L', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('H', alias);

      targetAliasId = aliasMap->AliasToAliasId('H');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('L', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('H', alias);

      targetAliasId = aliasMap->AliasToAliasId('X');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('X', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('X', alias);

      targetAliasId = aliasMap->AliasToAliasId('-');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('-', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('-', alias);

      targetAliasId = aliasMap->AliasToAliasId('M');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('M', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('V', alias);

      targetAliasId = aliasMap->AliasToAliasId('V');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('M', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('V', alias);

      targetAliasId = aliasMap->AliasToAliasId('S');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('S', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK_EQUAL(-1, aliasId);

      targetAliasId = aliasMap->AliasToAliasId('K');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('K', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK_EQUAL(-1, aliasId);

      aliasMap = dynamic_cast<UNO_AliasMap*>(TR_FindSymbol("DigMap", EV_ALIAS_MAP));
      CHECK(aliasMap != 0);

      if (!aliasMap)
        return;

      targetAliasId = aliasMap->AliasToAliasId('2');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('2', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('3', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('4', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('5', alias);

      targetAliasId = aliasMap->AliasToAliasId('3');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('2', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('3', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('4', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('5', alias);

      targetAliasId = aliasMap->AliasToAliasId('4');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('2', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('3', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('4', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('5', alias);

      targetAliasId = aliasMap->AliasToAliasId('5');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('2', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('3', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('4', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('5', alias);

      targetAliasId = aliasMap->AliasToAliasId('6');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('6', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('7', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('8', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('9', alias);

      targetAliasId = aliasMap->AliasToAliasId('7');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('6', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('7', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('8', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('9', alias);

      targetAliasId = aliasMap->AliasToAliasId('8');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('6', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('7', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('8', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('9', alias);

      targetAliasId = aliasMap->AliasToAliasId('9');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('6', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('7', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('8', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('9', alias);

      targetAliasId = aliasMap->AliasToAliasId('M');
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 0);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('M', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 1);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('M', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 2);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('M', alias);
      aliasId = aliasMap->GetPartnerAliasId(targetAliasId, 3);
      CHECK(aliasId >= 0);
      alias = aliasMap->AliasIdToAlias(aliasId);
      CHECK_EQUAL('M', alias);
}

TEST(GET_NUM_DATA_BITS_TEST)
{
    std::cout << "GET_NUM_DATA_BITS_TEST" << std::endl;

      UNO_AliasMap* aliasMap = dynamic_cast<UNO_AliasMap*>(TR_FindSymbol("DigMap", EV_ALIAS_MAP));
      CHECK(aliasMap != 0);

      if (!aliasMap)
        return;

      CHECK_EQUAL(1, aliasMap->GetNumDataBits('0'));
      CHECK_EQUAL(1, aliasMap->GetNumDataBits('1'));
      CHECK_EQUAL(1, aliasMap->GetNumDataBits('L'));
      CHECK_EQUAL(1, aliasMap->GetNumDataBits('H'));
      CHECK_EQUAL(1, aliasMap->GetNumDataBits('X'));
      CHECK_EQUAL(0, aliasMap->GetNumDataBits('C'));
      CHECK_EQUAL(1, aliasMap->GetNumDataBits('D'));
      CHECK_EQUAL(1, aliasMap->GetNumDataBits('R'));

      CHECK_EQUAL(2, aliasMap->GetNumDataBits('2'));
      CHECK_EQUAL(2, aliasMap->GetNumDataBits('3'));
      CHECK_EQUAL(2, aliasMap->GetNumDataBits('4'));
      CHECK_EQUAL(2, aliasMap->GetNumDataBits('5'));
      CHECK_EQUAL(2, aliasMap->GetNumDataBits('6'));
      CHECK_EQUAL(2, aliasMap->GetNumDataBits('7'));
      CHECK_EQUAL(2, aliasMap->GetNumDataBits('8'));
      CHECK_EQUAL(2, aliasMap->GetNumDataBits('9'));
      CHECK_EQUAL(2, aliasMap->GetNumDataBits('M'));
}

TEST(LOAD_ALIAS_MAP_NEGATIVE_TEST)
{
    std::cout << "LOAD_ALIAS_MAP_NEGATIVE_TEST" << std::endl;

    // UNO_AliasMap::Validate()
    ObjectProcess::StandAloneLoading("../BogusAliasMap.uno", EV_ALIAS_MAP);

    UNO_AliasMap* bogusAliasMap = dynamic_cast<UNO_AliasMap*>(TR_FindSymbol("BogusMap", EV_ALIAS_MAP));
    CHECK(bogusAliasMap != 0);
}

TEST(VALIDATE_ALIAS_MAP_NEGATIVE_TEST)
{
    std::cout << "VALIDATE_ALIAS_MAP_NEGATIVE_TEST" << std::endl;

    UNO_AliasMap* bogusAliasMap = dynamic_cast<UNO_AliasMap*>(TR_FindSymbol("BogusMap", EV_ALIAS_MAP));
    CHECK(bogusAliasMap != 0);

    if (!bogusAliasMap)
      return;

    CHECK_EQUAL(false, bogusAliasMap->Validate());
}

TEST(MODIFY_ALIAS_MAP_NEGATIVE_TEST)
{  
    std::cout << "MODIFY_ALIAS_MAP_NEGATIVE_TEST" << std::endl;

    UNO_AliasMap* aliasMap = new(BASE_SHARED_SHMINFO) UNO_AliasMap("NegativeTestAliasMap");
    int groupIdx = aliasMap->AddGroup();

    // UNO_AliasMap::AddAlias

    CHECK_EQUAL(false, aliasMap->AddAlias(0, static_cast<char>(-1), '1', UNAM_DIR_INPUT)); // Add invalid alias error
    CHECK_EQUAL(true, aliasMap->AddAlias(0, ' ', '1', UNAM_DIR_INPUT));
    CHECK_EQUAL(false, aliasMap->AddAlias(0, ' ', '1', UNAM_DIR_INPUT)); // Add empty alias error
    CHECK_EQUAL(true, aliasMap->AddAlias(0, 'D', '1', UNAM_DIR_INPUT));
    CHECK_EQUAL(false, aliasMap->AddAlias(0, 'D', '1', UNAM_DIR_INPUT));  // Add duplicate alias error
    CHECK_EQUAL(true, aliasMap->AddAlias(0, 'C', '1', UNAM_DIR_INPUT));
    CHECK_EQUAL(false, aliasMap->AddAlias(0, 'C', '1', UNAM_DIR_INPUT));  // Add duplicate alias error

    // UNO_AliasMap::AddRefAliasData

    CHECK_EQUAL(false, aliasMap->AddRefAliasData(0, static_cast<char>(-1), 'D', UNAM_SOURCE_PAT, 0)); // Add invalid alias reference error.
    CHECK_EQUAL(true, aliasMap->AddRefAliasData(0, 'R', 'D', UNAM_SOURCE_PAT, 0));
    CHECK_EQUAL(false, aliasMap->AddRefAliasData(0, 'R', 'D', UNAM_SOURCE_PAT, 0)); // Add duplicate alias reference error.
    CHECK_EQUAL(false, aliasMap->AddRefAliasData(0, 'D', 'D', UNAM_SOURCE_PAT, 0)); // Add duplicate alias reference error.

    // UNO_AliasMap::SetGroupNumData
    CHECK_EQUAL(false, aliasMap->SetGroupNumData(0, "9")); // Set of Invalid Group Num Data.
    CHECK_EQUAL(false, aliasMap->SetGroupNumData(0, "-1")); // Set of Invalid Group Num Data.

    // UNO_AliasMap::SetGroupScanGroup
    CHECK_EQUAL(false, aliasMap->SetGroupScanGroup(0, "BOGUS_SCAN_DIRECTION", "s, S")); //Set of invalid ScanGroup Direction.

    // UNO_AliasMap::SetAlias
    CHECK_EQUAL(false, aliasMap->SetAlias(0, 0, static_cast<char>(-1))); // Set of invalid alias
    CHECK_EQUAL(false, aliasMap->SetAlias(0, 0, '?')); // Set of invalid alias
    CHECK_EQUAL(false, aliasMap->SetAlias(0, 0, 'D')); // Set of duplicate alias

    // UNO_AliasMap::SetAliasDirection(char alias_char, UNAM_DIR direction)
    CHECK_EQUAL(false, aliasMap->SetAliasData(static_cast<char>(-1), 1)); // Set Alias Data on invalid alias
    CHECK_EQUAL(false, aliasMap->SetAliasData('W', 1)); // Set Alias Data om non-existent alias

    // UNO_AliasMap::SetAliasDirection(char alias_char, const char* direction)
    CHECK_EQUAL(false, aliasMap->SetAliasDirection('D', "BOGUS_DIRECTION")); // Set direction with invalid direction

    // UNO_AliasMap::SetAliasSource(char alias_char, UNAM_SOURCE source)
    CHECK_EQUAL(false, aliasMap->SetAliasSource(static_cast<char>(-1), UNAM_SOURCE_PAT));
    CHECK_EQUAL(false, aliasMap->SetAliasSource('W', UNAM_SOURCE_PAT));

    // UNO_AliasMap::SetAliasSource(char alias_char, const char* source, bool guiMode)
    CHECK_EQUAL(false, aliasMap->SetAliasSource('D', "BOGUS_SOURCE", false));

    // UNO_AliasMap::SetReferenceAlias(char alias_char, char ref_alias)
    CHECK_EQUAL(false, aliasMap->SetReferenceAlias(static_cast<char>(-1), 'D'));
    CHECK_EQUAL(false, aliasMap->SetReferenceAlias('G', 'D'));

    // UNO_AliasMap::SetReferenceAlias(int group_index, int alias_row, char ref_alias)

    const char* alias_list = aliasMap->GetGroupAliases(0);
    CHECK(alias_list != NULL);

    for (int alias_row = 0; alias_row < sizeof(alias_list); alias_row++)
    {
        CHECK_EQUAL(false, aliasMap->SetReferenceAlias(0, alias_row, alias_list[alias_row]));
    }

    for (int alias_row = 0; alias_row < sizeof(alias_list); alias_row++)
    {
        CHECK_EQUAL(false, aliasMap->SetReferenceAlias(0, alias_row, 'W'));
    }

    for (int alias_row = 0; alias_row < sizeof(alias_list); alias_row++)
    {
        if (alias_list[alias_row] != 'R')
            CHECK_EQUAL(false, aliasMap->SetReferenceAlias(0, alias_row, 'R'));
    }

    // UNO_AliasMap::SetAliasScanDirection(char alias_char, UNAM_SCAN_DIR direction)
    CHECK_EQUAL(false, aliasMap->SetAliasScanDirection(static_cast<char>(-1), UNAM_SCAN_DIR_INPUT));
    CHECK_EQUAL(false, aliasMap->SetAliasScanDirection('W', UNAM_SCAN_DIR_INPUT));

    // UNO_AliasMap::SetAliasScanDirection(char alias_char, const char* direction)
    CHECK_EQUAL(false, aliasMap->SetGroupScanGroup(0, "UNAM_SCAN_DIR_INPUT", "s, S")); //Set of invalid ScanGroup Direction.
    CHECK_EQUAL(false, aliasMap->SetGroupScanGroup(0, "UNAM_SCAN_DIR_INPUT", "v, V")); //Set of invalid ScanGroup Direction.
    CHECK_EQUAL(false, aliasMap->SetAliasScanDirection('S', "BOGUS_SCAN_DIRECTION"));
    CHECK_EQUAL(false, aliasMap->SetAliasScanDirection('V', "BOGUS_SCAN_DIRECTION"));

    // UNO_AliasMap::PackData(int& data, int data_index, const char* str)
    int my_data = 0;
    CHECK_EQUAL(false, aliasMap->PackData(my_data, 1, "128", 0, 0));
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL("../AliasMap.uno");
