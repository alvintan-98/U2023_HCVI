#include <stdio.h>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

using std::string;
using std::exception;
using std::vector;
	
void PrintHeader(const string& fileName)
{
	ifstream headerFile(fileName.c_str());
	
	if (!headerFile.is_open())
		throw exception();
		
	string line;	
	while (getline(headerFile, line)) {
		printf("%s\n", line.c_str());
	}
}	

void PrintBody(const string& fileName, int vectorCount)
{
	ifstream patternFile(fileName.c_str());

	if (!patternFile.is_open())
		throw exception();

	vector<string> pattern;
	string line;		
	while (getline(patternFile, line)) {
		if (!line.empty())
			pattern.push_back(line);
	}
	
	int i = 0;
	int patternLength = pattern.size() - 1;
	const int blockLength = 16;
	
	for (i = 0; i < vectorCount; i++) {
		if (i % blockLength == 0)
			printf("\n");
		line = pattern[i % patternLength];
		printf("%s\t; %d\n", line.c_str(), i);
	}
	
	printf("%s\t; %d\n", pattern[patternLength].c_str(), i);
}

void PrintUsage()
{
	printf("Usage:\n\tdsgen <PatternHeaderFileName> <PatternBodyFileName> <NumberOfVectors>\n");	
}

void ParseArguments(int argc, const char* argv[], 
	string& headerFileName, string& bodyFileName, int& vectorCount)
{
	if (argc > 0)
		headerFileName = argv[1];
	if (argc > 1)
		bodyFileName = argv[2];
	if (argc > 2 && isdigit(argv[3][0]))
		vectorCount = atoi(argv[3]);
}

int main(int argc, const char* argv[])
{
	if (argc < 3) {
		PrintUsage();
		return 1;
	}
		
	string headerFileName;
	string bodyFileName;
	int vectorCount;
	try {
		ParseArguments(argc, argv, headerFileName, bodyFileName, vectorCount);
	
		PrintHeader(headerFileName);
	
		PrintBody(bodyFileName, vectorCount);
	}
	catch (exception& e) {
		fprintf(stderr, "%s\n", e.what());
		return 2;
	}
		
	return 0;
}
