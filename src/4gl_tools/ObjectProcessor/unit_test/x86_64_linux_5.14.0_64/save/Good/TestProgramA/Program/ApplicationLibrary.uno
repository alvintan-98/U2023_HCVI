Unison:SyntaxRevision2023.1;

__ApplicationLibrary Applib1 {
   __LibraryPath = "../Libraries/AppsLib";
   __BuildPath = "../Libraries/AppsLib";
   __LibraryType = __Debug;
   __Source = "../Libraries/AppsLib/AppLib.cpp";
   __IncludePath = "../Libraries/AppsLib";
   __Include = "AppLib.h";
   __LinkerPath = "..";
   __LinkerFlags = "-L $CUSTOMER_DIR/lib";
   __CompilerFlags = "-g";
   __DependsOnLibrary = Applib2;
}
__ApplicationLibrary Applib2 {
   __LibraryPath = "../Libraries/AppsLib2";
   __BuildPath = "../Libraries/AppsLib2";
   __LibraryType = __Optimized;
   __Source = {
      __Name = "../Libraries/AppsLib2/AppLib.cpp";
      __CompilerFlags = "-g";
   }
   __IncludePath = "../Libraries/AppsLib2";
   __CompilerFlags = "-g";
}
