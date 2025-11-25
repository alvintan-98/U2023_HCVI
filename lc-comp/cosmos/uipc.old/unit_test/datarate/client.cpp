#include "datarate.h"
#include <iostream>
#include <stdlib.h>
#ifdef __linux__
#include <sys/time.h>
#else
#include <Windows.h>
#endif

using namespace std;
using namespace LTXC;
using namespace Demo;

const int Loops = 10;


static void sendInt(DataRate& datarate, const vector<int>&)
{
    datarate.send(1);
}


static void sendIntNoWait(DataRate& datarate, const vector<int>&)
{
    datarate.sendNoWait(1);
}


static void sendIntVector(DataRate& datarate, const vector<int>& vec)
{
    datarate.sendInts(vec);
}


static void sendIntVectorNoWait(DataRate& datarate, const vector<int>& vec)
{
    datarate.sendIntsNoWait(vec);
}


static void sendStringVector(DataRate& datarate, const vector<string>& vec)
{
    datarate.sendStrings(vec);
}


static void sendStringVectorNoWait(DataRate& datarate, const vector<string>& vec)
{
    datarate.sendStringsNoWait(vec);
}


template <typename T>
static void averageTime(DataRate& datarate, const vector<T>& vec,
                        void (*func)(DataRate&, const vector<T>&))
{
    double min = 1e9;

    for (int i = 0; i < Loops; ++i)
    {
#ifdef __linux__
        struct timeval start, end;
        gettimeofday(&start, 0);
#else
        long long start, end, freq;
        QueryPerformanceCounter((LARGE_INTEGER*)&start);
#endif

        func(datarate, vec);

#ifdef __linux__
        gettimeofday(&end, 0);
        double seconds = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
#else
        QueryPerformanceCounter((LARGE_INTEGER*)&end);
        QueryPerformanceFrequency((LARGE_INTEGER*)&freq);
        double seconds = (end - start) / (double)freq;
#endif

        if (seconds < min)
            min = seconds;
    }

    cout << min * 1000.0 << "msec per call ";

    double rate = vec.size() * sizeof(int) / min;

    if (rate < 1024)
        cout << "(" << rate << " bytes per sec)" << endl;
    else if (rate < 1024 * 1024)
        cout << "(" << rate / 1024 << " kbytes per sec)" << endl;
    else
        cout << "(" << rate / (1024 * 1024) << " mbytes per sec)" << endl;
}


static void timeInt(DataRate& datarate)
{
    vector<int> vec;
    vec.push_back(0);

    cout << "Single int:         ";
    averageTime(datarate, vec, sendInt);

    cout << "Single int no wait: ";
    averageTime(datarate, vec, sendIntNoWait);
}


static void timeIntVector(DataRate& datarate, int size)
{
    vector<int> vec;

    for (int i = 0; i < size; ++i)
        vec.push_back(i);

    cout << "Vector of " << size * sizeof(int) << " bytes:         ";
    averageTime(datarate, vec, sendIntVector);

    cout << "Vector of " << size * sizeof(int) << " bytes no wait: ";
    averageTime(datarate, vec, sendIntVectorNoWait);
}


static void timeStringVector(DataRate& datarate, int size)
{
    vector<string> vec;

    for (int i = 0; i < size; ++i)
        vec.push_back("This is not a small string");

    cout << "Vector of " << size << " strings:         ";
    averageTime(datarate, vec, sendStringVector);

    cout << "Vector of " << size << " strings no wait: ";
    averageTime(datarate, vec, sendStringVectorNoWait);
}


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    Uipc::RemoteServer server(address, port);
    DataRate           datarate(server, "top");

    timeInt(datarate);

#ifdef __linux__
    int IntCount    = 16 * 1024 * 1024;
    int StringCount = 16 * 1024;

    if (getenv("DO_VALGRIND") || getenv("DO_HELGRIND"))
    {
        IntCount    = 16;
        StringCount = 16;
    }
#else
    int IntCount = 1024 * 1024;
    int StringCount = 1024;
#endif

    for (int i = 1; i <= IntCount; i *= 4)
        timeIntVector(datarate, i);

    for (int i = 1; i <= StringCount; i *= 4)
        timeStringVector(datarate, i);
}
