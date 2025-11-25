//////////////////////////////////////////////////////////////
//  Source Code WriteDir()									//
//  														//
//////////////////////////////////////////////////////////////
#include <stdlib.h>
#include <stdio.h>
#include <direct.h>

static char* GetCurrDir();
char * ChangeToDir (const char *Dirname);
void RetablishDir(char *oldDirname);


