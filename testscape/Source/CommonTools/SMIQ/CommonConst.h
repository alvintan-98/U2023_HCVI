#ifndef COMMONCONST_H
#define COMMONCONST_H

extern char HOME_DIR[];
extern void SetHomeDir(const char* dir);
extern const char* GetConfigDir();
extern void GetTempDir(char* buff);

#define MAX_GPIB_ADDR 30

#endif //COMMONCONST_H
