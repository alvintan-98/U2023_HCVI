Unison:U0.2:S4.3;

__TestProg DummyProg {
        __SearchPaths {
          "./";
        }
}

__ApplicationLibrary TICREStestLib {
   __LibraryPath = "./";
   __BuildPath = "./tmpfiles";
   __LibraryType = __Debug;
   __Source = "./TICREStest.cpp";
   __IncludePath = "/opt/ltx/ltx_os/customer/include";
   __IncludePath = "./";
   __CompilerFlags = "-g -DLINUX -DUNISON";
   __DependsOnLibrary = "libTWPDLLib.un.so";
}
