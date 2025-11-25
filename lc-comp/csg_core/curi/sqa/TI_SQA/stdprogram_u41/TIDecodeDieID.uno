Unison:U1.0c:S5.3;

__TestProg DummyProg {
        __SearchPaths {
          "./";
        }
}

__ApplicationLibrary TIDecodeDieIDLib {
   __LibraryPath = "./";
   __BuildPath = "./tmpfiles";
   __LibraryType = __Debug;
   __Source = "./TIDecodeDieID.cpp";
   __Source = "./TIFuseFarmSupport.cpp";
   __IncludePath = "/opt/ltx/ltx_os/customer/include";
   __IncludePath = "./";
   __CompilerFlags = "-g -DLINUX -DUNISON";   
   __DependsOnLibrary = "libTWPDLLib.un.so";
}
