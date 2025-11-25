Unison:SyntaxRevision6.0;

__TestProg DummyProg {
        __SearchPaths {
          "./";
        }
}

__ApplicationLibrary TIXTRTestLib {
   __LibraryPath = "./";
   __BuildPath = "./tmpfiles";
   __LibraryType = __Debug;
   __Source = "./TIXTRTest.cpp";
   __IncludePath = "/opt/ltx/ltx_os/customer/include";
   __IncludePath = "./";
   __CompilerFlags = "-g -DLINUX -DUNISON";
   __DependsOnLibrary = "libTWPDLLib.un.so";
}
