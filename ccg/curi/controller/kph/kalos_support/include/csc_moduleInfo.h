#ifndef _CSC_MODULEINFO_H_INCLUDED_


#ifndef _dllMethod_
#ifndef __CAPPS_MASTER__
#define _dllMethod_ __declspec(dllimport)
#else // __CAPPS_MASTER__ this is the only lib that should declare as export
#define _dllMethod_ __declspec(dllexport) 
#endif
#else // _dllMethod_ is declared, this means by another dll, therefore this is
      // library is being imported by other dll
#undef  _dllMethod_
#define _dllMethod_ __declspec(dllimport)
#endif


_dllMethod_ int csc_add_runtime_file(const char *name, char *options);
_dllMethod_ int csc_get_all_runtime_fileInfo(int *rows, int *cols, char ***info);


_dllMethod_ int csc_DeleteFileInfo(char ***info);
_dllMethod_ int csc_GetFileInfo(char *fname, char *whichInfo, char ***info);



#define _CSC_MODULEINFO_H_INCLUDED_
#endif // _CSC_MODULEINFO_H_INCLUDED_
