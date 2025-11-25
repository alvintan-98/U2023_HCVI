Unison:SyntaxRevision6.0;

__TestProg DummyProg {
        __SearchPaths {
          "./";
        }
}

__ApplicationLibrary TIReadDieIDTWLib {
   __LibraryPath = "./";
   __BuildPath = "./tmpfiles";
   __LibraryType = __Debug;
   __Source = "./TIReadDieIDTW.cpp";
   __IncludePath = "/opt/ltx/ltx_os/customer/include";
   __IncludePath = "./";
   __CompilerFlags = "-g -DLINUX -DUNISON";
   __DependsOnLibrary = "libTWPDLLib.un.so";
}
