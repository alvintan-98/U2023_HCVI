// LegacyBenchmarkConvert.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "LegacyBenchmarkConvert.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

/////////////////////////////////////////////////////////////////////////////

// The one and only application object
CWinApp theApp;

using namespace std;

/////////////////////////////////////////////////////////////////////////////

int convert(const CString& src_path)
{
	printf("Converting %s ... ", src_path);

	/////////////////////////////////////////////////////////////////////////

	CStdioFile src_file;
	if (!src_file.Open(src_path, CFile::modeRead | CFile::typeText))
	{
		printf("\nERROR: Cannot open input file: %s\n", src_path);
		return 3;
	}

	/////////////////////////////////////////////////////////////////////////

	int n = src_path.ReverseFind('\\');
	CString folder = src_path.Left(n) + "\\converted";
	_mkdir(folder);

	int len = src_path.GetLength();
	CString s = src_path.Right(len - n);
	CString dst_path = folder + s;

	CStdioFile dst_file;
	if (!dst_file.Open(dst_path, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive | CFile::typeText))
	{
		printf("\nERROR: Cannot open output file: %s\n", dst_path);
		return 4;
	}

	/////////////////////////////////////////////////////////////////////////

	CString line;
	CString sub;

	// First line is a caption (info)
	if (!src_file.ReadString(line))
	{
		printf("\nERROR: Missing caption (info) line in the input file.\n");
		src_file.Close();
		dst_file.Close();
		return 5;
	}
	s = line + '\n';
	dst_file.WriteString(s);

	/////////////////////////////////////////////////////////////////////////

	// Second line is a header
	if (!src_file.ReadString(line))
	{
		printf("\nERROR: Missing header line in the input file.\n");
		src_file.Close();
		dst_file.Close();
		return 6;
	}

	s = line;
	s.Remove('<');
	s.Remove('>');
	s.TrimRight('\t');	
	s.Replace("\t", ">\t<");	
	s = '<' + s;
	s += ">\t\t\n";

	dst_file.WriteString(s);

	/////////////////////////////////////////////////////////////////////////

	while (TRUE)
	{
		if (!src_file.ReadString(line))
			break;

		s = line;
		s.TrimRight('\t');	
		s += "\t\n";

		dst_file.WriteString(s);
	}

	/////////////////////////////////////////////////////////////////////////

	printf("done\n");

	src_file.Close();
	dst_file.Close();

	return 0;
}

/////////////////////////////////////////////////////////////////////////////

int _tmain(int argc, TCHAR* argv[], TCHAR* envp[])
{
	// initialize MFC and print and error on failure
	if (!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0))
	{
		printf("Fatal Error: MFC initialization failed\n");
		printf("\nHit SPACE to exit");
		_getch();
		return 1;
	}

	/////////////////////////////////////////////////////////////////////////

	if (argc != 2)
	{
		printf("\nERROR: Missing command line argument: Full path to a .txt file or a folder.\n");
		printf("\nHit SPACE to exit");
		_getch();
		return 2;
	}

	CString argument = argv[1];

	/////////////////////////////////////////////////////////////////////////

	CString ext = argument.Right(4);
	if (0 == ext.CompareNoCase(".txt"))
	{
		int ret = convert(argument);
		printf("\nHit SPACE to exit");
		_getch();
		return ret;
	}

	/////////////////////////////////////////////////////////////////////////

	CString folder = argument + "\\";
	CString wildcard = folder + "*.txt";
	CString path;

	int count_good = 0;
	int count_fail = 0;

	WIN32_FIND_DATA wfd;
	HANDLE hFind = FindFirstFile(wildcard, &wfd);
	if (hFind != INVALID_HANDLE_VALUE) 
	{ 
		do
		{ 
			if ((wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY)
				continue;

			path = folder + wfd.cFileName; 
			if (convert(path) == 0)
				count_good++;
			else
				count_fail++;

		} while (FindNextFile(hFind, &wfd));

		FindClose(hFind);
	} 

	printf("Files converted: %d\n", count_good);

	if (count_fail)
		printf("Errors: %d\n", count_fail);

	/////////////////////////////////////////////////////////////////////////

//	printf("Hit SPACE to exit");
//	_getch();

	return 0;
}

/////////////////////////////////////////////////////////////////////////////
