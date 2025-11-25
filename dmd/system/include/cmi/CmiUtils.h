#ifndef INCLUDE_CMI_UTILS_H_HEADER_INCLUDED
#define INCLUDE_CMI_UTILS_H_HEADER_INCLUDED

#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/unistd.h>
#include <dirent.h>

bool setPCI_drv(std::string new_pci_ver, std::string &old_pci_drv);
bool relink(std::string linkTarget, std::string linkName);
std::string getMd5sum(const std::string filename, const int version, const std::string dirname);
bool cmiUtilCheckMd5Sum(const char *dirName, const char *fileName, int dbVersion);


#endif /* INCLUDE_CMI_UTILS_H_HEADER_INCLUDED */
