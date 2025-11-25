Unison:U1.0c:S5.3;

__TestProg DummyProg {
        __SearchPaths {
          "./";
        }
}

__ApplicationLibrary TIMemoryMethodsLib {
   __LibraryPath = "./";
   __BuildPath = "./tmpfiles";
   __LibraryType = __Debug;
   __Source = "./TIFFBuildDieID.cpp";
   __Source = "./TIFFProg.cpp";
   __Source = "./TIFFRead.cpp";
   __Source = "./TIFFReadDieID.cpp";
   __Source = "./TIFuseFarmSupport.cpp";
   __IncludePath = "/opt/ltx/ltx_os/customer/include";
   __IncludePath = "./";
   __CompilerFlags = "-g -DLINUX -DUNISON";   
   __DependsOnLibrary = "libTWPDLLib.un.so";
}
