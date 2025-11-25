// This section below is from /vobs/vars/common/unit_test/SVExprInterfaceMid.mid.cpp
#include <Unison.h>
#include <MethodInterface.h>

#ifndef UTL_ENUM_SimpleEnum
#define UTL_ENUM_SimpleEnum

static EnumData::EnumValue SimpleEnumEnumValues[] = {
		{ "SIMPLE_ZERO", 0 }, 
		{ "SIMPLE_ONE", 1 }, 
		{ "SIMPLE_TWO", 2 }, 
		{ "SIMPLE_THREE", 3 }, 
		{ "SIMPLE_FOUR", 4 }, 
		{ "SIMPLE_FIVE", 5 }, 
		{ "SIMPLE_SIX", 6 }, 
		{ "SIMPLE_SEVEN", 7 }, 
	};

enum SimpleEnum {
	SIMPLE_ZERO = 0,
	SIMPLE_ONE = 1,
	SIMPLE_TWO = 2,
	SIMPLE_THREE = 3,
	SIMPLE_FOUR = 4,
	SIMPLE_FIVE = 5,
	SIMPLE_SIX = 6,
	SIMPLE_SEVEN = 7,
};

static EnumData SimpleEnumEnumData( "SimpleEnum", &typeid(SimpleEnum), 8, SimpleEnumEnumValues, "/vobs/vars/common/unit_test/SVExprInterfaceMid.cpp", 5, true );

#endif /* UTL_ENUM_SimpleEnum */
