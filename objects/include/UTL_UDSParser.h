#ifndef UTL_UDSParser_h
#define UTL_UDSParser_h
bool UTLLoadUDSSetupXML(const char *userRoleStr);
bool UTLLoadUDSSetupListFile(const char *fileName);
bool UTLLoadUDSCustomActions(const char *userRoleStr);
bool UTLLoadUDSRoleAttributes(const char *userRoleStr);
bool UTLLoadUDSTasks(bool ignoreDuplicateFail = true);

#endif



                        
