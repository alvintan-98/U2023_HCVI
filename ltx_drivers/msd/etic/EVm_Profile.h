#ifndef EVM_PROFILE_H
#define EVM_PROFILE_H


// Can not support recursive calls!
void PROFILE_IN(int id, const char* funcName);
void PROFILE_OUT(int id);

#endif // EVM_PROFILE_H


