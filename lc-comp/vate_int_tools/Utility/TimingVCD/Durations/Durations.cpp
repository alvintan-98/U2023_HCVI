// Durations.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "Durations.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// The one and only application object

CWinApp theApp;

using namespace std;

int _tmain(int argc, TCHAR* argv[], TCHAR* envp[])
{
	/////////////////////////////////////////////////////////////////////////

	// initialize MFC and print and error on failure
	if (!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0))
	{
		// TODO: change error code to suit your needs
		printf("Fatal Error: MFC initialization failed\n");
		printf("\nHit SPACE to exit");
		_getch();
		return 1;
	}

	/////////////////////////////////////////////////////////////////////////

	if (argc < 2)
	{
		printf("Please provide input path\\file as command line parameter.\n");
		printf("\nHit SPACE to exit");
		_getch();
		return 2;
	}

	CString input_path = argv[1];

	/////////////////////////////////////////////////////////////////////////

	HANDLE input_file = CreateFile(input_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (input_file == INVALID_HANDLE_VALUE)
	{
		printf("Could not open file: \n%s \n(error %d)\n", input_path, GetLastError());
		printf("\nHit SPACE to exit");
		_getch();
		return 3;
	}

	DWORD NumberOfBytesToRead = GetFileSize(input_file, NULL);
	if (NumberOfBytesToRead == INVALID_FILE_SIZE)
	{
		printf("Could not get file size: \n%s \n(error %d)\n", input_path, GetLastError());
		printf("\nHit SPACE to exit");
		_getch();
		return 4;
	}

	/////////////////////////////////////////////////////////////////////////

	PDWORD vcd_array = (PDWORD)malloc(NumberOfBytesToRead);

	DWORD NumberOfBytesRead = 0;
	BOOL ok = ReadFile(input_file, vcd_array, NumberOfBytesToRead, &NumberOfBytesRead, NULL);
	if (!ok)
	{
		printf("Could read from file: \n%s \n(error %d)\n", input_path, GetLastError());
		free(vcd_array);
		printf("\nHit SPACE to exit");
		_getch();
		return 5;
	}

	CloseHandle(input_file);

	/////////////////////////////////////////////////////////////////////////

	printf("Input file: %s\n", input_path);

	int n = NumberOfBytesRead / sizeof(DWORD);

	int i0 = 0;
	int i1 = 1;
	int i2 = 2;

	while (i2 < n)
	{
		DWORD t_up = vcd_array[i1] - vcd_array[i0];
		DWORD t_dn = vcd_array[i2] - vcd_array[i1];
		printf("%lu\t%lu\n", t_up, t_dn);
		i0 += 2;
		i1 += 2;
		i2 += 2;
	}

	/////////////////////////////////////////////////////////////////////////

	free(vcd_array);

	printf("\nHit SPACE to exit");
	_getch();

	return 0;
}
