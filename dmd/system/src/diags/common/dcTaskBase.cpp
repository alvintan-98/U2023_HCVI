#include "dcTaskBase.h"

// declaring static member pointer to function
teDcAnswer (*CTaskBase::m_getAnswer)(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer)  = NULL;


