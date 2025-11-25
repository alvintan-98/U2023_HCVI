#include "asl.h"
#include "resource.h"

extern "C" __declspec(dllexport) short GetNTestDescriptions (void);
extern "C" __declspec(dllexport) test_descriptions *GetTestDescription (short i);
extern "C" __declspec(dllexport) int InitializeDLLProcessData ();

BOOL InitializeProcessData (void);

extern short g_test_descr_n;
extern test_descriptions g_test_list[];

short GetNTestDescriptions (void)
{
	return g_test_descr_n;
}

test_descriptions *GetTestDescription (short i)
{
	if ( (0 <= i) && (i < g_test_descr_n) ) {
		return(&g_test_list[i]);
	}

	return(NULL);
}

int InitializeDLLProcessData ()
{
	int ret = 0;
    if(InitializeProcessData ())
		ret = IDR_IPD_DATA;
	return ret;
}
