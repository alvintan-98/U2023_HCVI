#include "test_framework.h"
#include <fstream>

Test::test_list_type & Test::tests()
{
	static test_list_type * instance = NULL;
	return (instance ? *instance : *(instance = new test_list_type()));
}

Test::test_map_type & Test::tests_map()
{
	static test_map_type * instance = NULL;
	return (instance ? *instance : *(instance = new test_map_type()));
}

