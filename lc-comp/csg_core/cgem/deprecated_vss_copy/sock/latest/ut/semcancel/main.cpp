// main.cpp : Defines the entry point for the console application.
//

#include "amcl_logger.h"
#include "amcl_threads.h"

using namespace amcl::util;
using namespace amcl::mt;

int main(int argc, char* argv[])
{
    Logger* pLog = Logger::getInst();
    pLog->out(Logger::INFO, "[main]", "Hello world");
	
    pLog->freeInst();
    return 0;
}

