#include <iomanip>
#include <iostream>
#include <sstream>
#include "CSCProfileHandler.h"
#include <string>
#include "CSCGenericException.h"
#include "CscDmdApi.h"
#include <errno.h>

#include <cstring>

using namespace CSC::Profile;
using namespace CSC::DMD;

Handler *Handler::m_instance = 0;


Handler::Handler()
  : m_mode(PROFILE_OFF),
	m_queueEnabled(true),
	m_displayWidth(80),
	m_precision(6)
{
}

