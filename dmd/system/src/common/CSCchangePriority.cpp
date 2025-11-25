
// Change the priority for a specified process.
// Must run as superuser (root) to increase the priority.
//                               BJW, 2005-apr-20

#include <sys/time.h>
#include <sys/resource.h>
#include <errno.h>
#include <iostream>
#include <sstream>
#include "CException.h"
#include "fstream"
#include "CSCchangePriority.h"

using namespace std;

CSCchangePriority *  CSCchangePriority::m_pChangePriority = 0;

CSCchangePriority::CSCchangePriority()
{
}

CSCchangePriority::~CSCchangePriority()
{
}

