#! /usr/bin/perl -w
#______________________________________________________________________________
#
#			     P E R L   S C R I P T
# Author:      Shirley Techasaratoole
# Module:      GenerateMFile.pl
# Created:     Sep 22, 2004
#
# Description:
#  rajanee  01/26/2005  Adding OPTIMIZED section, so MethodCompiler can take it
#                       out when doing with -g.
#                       Update the Makefile Versioning Number
#  rajanee  03/10/2005  Update the shell execution command within makefile,
#                       since different make engine has different syntax.
#  rajanee  08/07/2005  Adding shared library creation option
#  rghafada 11/14/2011  fixed shell call string for cgmake case
#______________________________________________________________________________

( my $PROGNAME = $0 ) =~ s/.*\///;
my( $argc, $DISPLAY, $SPACE )  = ( $#ARGV + 1, 1, "  " );

my $VERSION                        = "8";
my $MAKE_FILENAME                  = 0;

my $UNIFIED_BUILD                  = 0;
my $LTX_CCXX_COMPILER              = 0;
my $LTX_CCXX_SPECIAL_CFLAGS        = "";
my $LTX_CCXX_OPTIMIZE_CFLAGS       = "";
my $LTX_CCXX_MACHINE_CFLAGS        = "";
my $LTX_CCXX_SPECIAL_INCLUDE_FLAGS = "";
my $LTX_SHARE_LIB_OPTIONS          = "";
my $LTX_SHARE_LIB_CREATION         = "";
my $LTX_MAKE_ENGINE                = "";

my( $UNKNOWN_COMPILER, $WORKSHOP, $GCC ) = ( 0, 1, 2 );
my $COMPILER_TYPE = $UNKNOWN_COMPILER;

##******************************************************************************
MAIN:
{
  $SIG{ INT } = \&catch_interrupt;

  usage() if( ( $argc < 0 ) ||
              (( $argc > 0 ) && ( $ARGV[0] =~ /help|^-h$/i )));

  get_argument_given();

  usage() if( !$LTX_CCXX_COMPILER );
  if( $MAKE_FILENAME )
    {
      print_header();
      open( file_out, ">$MAKE_FILENAME" );
      writeMakefileContent( file_out );
      close( file_out );
      print( "\tResult is being saved in $MAKE_FILENAME\n" );
      print_tail();
      exit;
    }

  writeMakefileContent( STDOUT );
}

##==============================================================================
sub usage
{
  my $space = "";
  for( my $ii = 0; $ii < length( $PROGNAME ); $ii++ ) { $space .= " "; }

  print( "\n" .
         "Usage: $PROGNAME <-compiler compiler>\n" .
         "       $space [-cflags    <extra cflags>]\n" .
         "       $space [-oflags    <extra optimized flags>]\n" .
         "       $space [-mflags    <extra machine dependent flags>]\n" .
         "       $space [-iflags    <extra include flags>]\n" .
         "       $space [-share_lib <extra shared library>]\n" .
         "       $space [-share_create <share library creation option]\n" .
         "       $space [-make      <make engine]\n" .
         "       $space [-makefile  <name of the makefile>]\n" .
         "       $space [-unified]\n" .
         "  To generate makefile according the compiler, cflags, include flags\n" .
         "and share library options\n" .
         "\n" );
  exit;
}                             ## subroutine usage

##------------------------------------------------------------------------------
sub error_argv
{
  my( $str ) = @_;
  print( "Error!!!  $str\n" );
  usage();
}                             ## subroutine error_argv

##------------------------------------------------------------------------------
sub catch_interrupt
{
  print( "\n   Interrupted by you!!!\n\n" );
  exit;
}                             ## catch_interrupt

##------------------------------------------------------------------------------
sub print_header
{
  return if( !$DISPLAY );
  print( "\n" .
         "------------------------------------------------------------\n" .
         "\n" );
}                             ## subroutine print_header

##------------------------------------------------------------------------------
sub print_tail
{
  return if( !$DISPLAY );
  print( "\n" .
         "------------------------------------------------------------\n" .
         "\n" );
}                             ## subroutine print_tail

##------------------------------------------------------------------------------
sub get_argument_given
{
  for( my $ii = 0; $ii < $argc; $ii++ )
  {
    my $argv = $ARGV[$ii];
    if( $argv =~ /^-nohead/i )    { $SPACE = "";      $DISPLAY = 0; }
    elsif( $argv =~ /^-unified/ ) { $UNIFIED_BUILD = 1; }
    elsif( $argv =~ /^-compiler/ )
      {
        error_argv( "missing compiler" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $LTX_CCXX_COMPILER = $ARGV[$ii];
      }
    elsif( $argv =~ /^-cflags/ )
      {
        error_argv( "missing cflags" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $LTX_CCXX_SPECIAL_CFLAGS = $ARGV[$ii];
      }
    elsif( $argv =~ /^-oflags/ )
      {
        error_argv( "missing optimized flags" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $LTX_CCXX_OPTIMIZE_CFLAGS = $ARGV[$ii];
      }
    elsif( $argv =~ /^-mflags/ )
      {
        error_argv( "missing machine dependent flags" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $LTX_CCXX_MACHINE_CFLAGS = $ARGV[$ii];
      }
    elsif( $argv =~ /^-iflags/ )
      {
        error_argv( "missing include flags" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $LTX_CCXX_SPECIAL_INCLUDE_FLAGS = $ARGV[$ii];
      }
    elsif( $argv =~ /^-share_lib/ )
      {
        error_argv( "missing share lib options" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $LTX_SHARE_LIB_OPTIONS = $ARGV[$ii];
      }
    elsif( $argv =~ /^-share_create/ )
      {
        error_argv( "missing share lib creation options" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $LTX_SHARE_LIB_CREATION = $ARGV[$ii];
      }
    elsif( $argv =~ /^-makefile/ )
      {
        error_argv( "missing makefile name" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $MAKE_FILENAME = $ARGV[$ii];
      }
    elsif( $argv =~ /^-make/ )
      {
        error_argv( "missing make option" ) if(( $ii+1 ) >= $argc );
        $ii++;
        $LTX_MAKE_ENGINE = $ARGV[$ii];
      }
    else { error_argv( "unknown argument: $argv" ); }
  }                         ## for

  compilerLookupType();
}                             ## get_argument_given

##~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
sub compilerLookupType
{
  return if( !$LTX_CCXX_COMPILER || ( $LTX_CCXX_COMPILER eq "" ));

  if( $LTX_CCXX_COMPILER =~ /CC$/ )
    {
      $COMPILER_TYPE = $WORKSHOP;
    }
  elsif( $LTX_CCXX_COMPILER =~ /g\+\+/ )
    {
      $COMPILER_TYPE = $GCC;
    }
}

##------------------------------------------------------------------------------
sub shellCommandForMake
{
  my( $var, $cmd ) = @_;

  ## For each different make engine, the shell execution will be different

  return "$var = \$(shell \$($cmd))\n" if( $LTX_MAKE_ENGINE eq "gmake" || $LTX_MAKE_ENGINE eq "cgmake" || $LTX_MAKE_ENGINE =~ /clearmake\s+\-C\s+gnu/);
  return "$var = \$($cmd:sh)\n";
}

##~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
sub writeMakefileContent
{
  my( $out ) = @_;

  chop( my $machine_depend_subdir = `/vobs/ltx_libs/install/evx_arch_name` );
  my $include_path = "-I\$(CUSTOMER_DIR)/include";

  print( $out
         "### Because of the frequent modification in the Makefile, the decision has\n" .
         "### been made to always rewrite the Makefile.  Any modification in this\n" .
         "### Makefile will be over-written by methodTool, MethodCompiler or even\n" .
         "### ObjectProcessor.\n" .
         "###\n" .
         "### Customer can create \"Makefile.custom\" which will be included by this\n" .
         "### Makefile for those customized flags required to successfully compile\n" .
         "### the method\n" .
         "###\n" .
         "### Version: $VERSION\n" .
         "###\n" .
         "MAIN = ApplicationMethodCompiler\n" .
         "\n" .
         "TIME_STR = date +%T\n" .
         "DATE_STR = date +%m/%d/%Y\n" .
         shellCommandForMake( "TIME", "TIME_STR" ) .
         shellCommandForMake( "DATE", "DATE_STR" ) .
         "\n" .
         "LOCAL_CFLAGS        += \n" .
         "LOCAL_INCLUDE_FLAGS += \n" .
         "LOCAL_LINK_LIBRARY  += \n" .
         "\n" .
         "first_rule: \$(MAIN)\n" .
         "\n" .
         "VOB_CCXX  = $LTX_CCXX_COMPILER\n" .
         getCompileCheckingString() .
         "\n" .
         shellCommandForMake( "CCXX", "CCXX_TEST" ) .
         "CC   = \$(CCXX)\n" .
         "\n" .
         "SHARE_LIB_CREATION_FLAGS = $LTX_SHARE_LIB_CREATION\n" .
         "ARCHITECTURE_NAME = $machine_depend_subdir\n" .
         "EVSO_SUBDIR = \$(TESTER)/$machine_depend_subdir\n" .
         "\n" .
         "### The TESTER_FLAGS need to be set to -DDNT for testers VX500, VX4 and VX6\n" .
         "TESTER_FLAGS_TEST = \\\n" .
         "\tif test \$(TESTER) = 'DNT'; then echo '-DVX250'; else echo '-DDNT'; fi;\n" .
         shellCommandForMake( "TESTER_FLAGS", "TESTER_FLAGS_TEST" ) .
         "\n" .
         "TESTER_TEMPNT_TEST = \\\n" .
         "\tif test \$(TESTER) = 'VX6'; then echo '-DVX6_TEMPNT -DTESTER_VALUE=VX6'; \\\n" .
         "\telif test \$(TESTER) = \"FX1\"; \\\n" .
         "\tthen echo '-DVX6 -DVX6_TEMPNT -DTESTER_VALUE=FX1'; fi;\n" .
         shellCommandForMake( "TESTER_TEMPNT_FLAGS", "TESTER_TEMPNT_TEST" ) .
         "\n" .
         "INCLUDE_FLAGS = \$(LOCAL_INCLUDE_FLAGS) \\\n" .
         "\t\t-I. $include_path/\$(TESTER) \\\n" .
         "\t\t$include_path $LTX_CCXX_SPECIAL_INCLUDE_FLAGS\n" .
         "\n" .
         ( $LTX_CCXX_OPTIMIZE_CFLAGS
           ? "OPTIMIZE_CFLAGS = $LTX_CCXX_OPTIMIZE_CFLAGS\n\n"
           : "" ).
         "CFLAGS = \$(LOCAL_CFLAGS) \$(OPTIMIZE_CFLAGS) \\\n" .
         "\t $LTX_CCXX_SPECIAL_CFLAGS \\\n" .
         "\t -DENVISION -DPHASE_EXEC_TOOLS -DPHASE_TM=1 \\\n" .
         ( $LTX_CCXX_MACHINE_CFLAGS ? "\t $LTX_CCXX_MACHINE_CFLAGS \\\n" : "" ).
         "\t -D\$(TESTER) \$(TESTER_FLAGS) \$(TESTER_TEMPNT_FLAGS) \\\n" .
         "\t $LTX_SHARE_LIB_OPTIONS -DFORCE -DNARROWPROTO -DXTFUNCPROTO -DC_PLUSPLUS -DTC -DSTAGE=3\n" .
         "\n" .
         "UTL_EXTRA_CFLAGS = \n" .
         "UTL_CFLAGS = \$(LOCAL_CFLAGS) \$(UTL_EXTRA_CFLAGS) \\\n" .
         "\t $LTX_SHARE_LIB_OPTIONS -DC_PLUSPLUS \\\n" .
         "\t $LTX_CCXX_SPECIAL_CFLAGS -Werror -Wreturn-type \n" .
         "SCRIPT_OPTIONS = -nohead -gcc \$(CCXX) -flags \"\$(UTL_CFLAGS)\"\n" .
         "\n" .
         getGenerateSection() .
         "\n" .
         "### ABLE TO EDIT THE SECTION BELOW.  IT IS NOT GENERATED BY methodTool.\n" .
         "\n" .
         "JUNK:\n" .
         "\t\@for name in \$(TEST_METHODS); do echo \$\$name; done\n" .
         "\n" ) if( $out );
}

##------------------------------------------------------------------------------
sub getCompileCheckingString
{
  my $usr = "";
  my $str = (
             "CCXX_TEST = \\\n"
            );

  if( $COMPILER_TYPE == $WORKSHOP )
    {
      $usr  = "USR_CCXX  = /user/tools/SUN/compilers/sparc-sun-solaris2.7/SUNWspro-6.2\n";
      $str .= (
               "\t  if [ -f '\$(VOB_CCXX)' ];             then echo '\$(VOB_CCXX)';             \\\n" .
               "\telif [ -f '/opt/SUNWspro6.2/bin/CC' ]; then echo '/opt/SUNWspro6.2/bin/CC'; \\\n" .
               "\telif [ -f '\$(USR_CCXX)/bin/CC' ];      then echo '\$(USR_CCXX)/bin/CC';      \\\n" .
               "\telif [ -f '\$(CC_HOME)/bin/CC' ];       then echo '\$(CC_HOME)/bin/CC';       \\\n" .
               "\telse                                        echo '/opt/SUNWspro/bin/CC';    \\\n"
              );
    }

  if( $COMPILER_TYPE == $GCC )
    {
      $usr  = "USR_CCXX  = /usr\n";
      (my $compiler = $LTX_CCXX_COMPILER) =~ s/.*\///;
      $str .= (
               "\t  if [ -f '\$(VOB_CCXX)' ];             then echo '\$(VOB_CCXX)';             \\\n" .
               "\telif [ -f '\$(USR_CCXX)/bin/$compiler' ];     then echo '\$(USR_CCXX)/bin/$compiler';     \\\n" .
               "\telif [ -f '\$(GCC_HOME)/bin/g++' ];     then echo '\$(GCC_HOME)/bin/g++';     \\\n" .
               "\telif [ -f '\$(USR_CCXX)/bin/g++' ];     then echo '\$(USR_CCXX)/bin/g++';     \\\n" .
               "\telse                                        echo '/opt/gcc-3.3.2/bin/g++';  \\\n"
              );
    }

  return( $usr .
          $str .
          "\t  fi;\n" );
}

##------------------------------------------------------------------------------
sub getGenerateSection
{
  return(
         "\n" .
         "### DO NOT EDIT THE SECTION BELOW.  IT IS BEING GENERATED BY methodTool.\n" .
         "\n" .
         "HELP_FILE = dynamic_link_help.txt\n" .
         "\n" .
         "\$(MAIN):\n" .
         "\t\@if( test -w \$(HELP_FILE) ); then \\rm -f \$(HELP_FILE); fi\n" .
         "\t\@cp -f \$(TEST_METHOD_DIR)/../\$(HELP_FILE) .\n" .
         "\t\@echo \"              Dynamic-Linked Application Method\"\n" .
         "\t\@echo \"              =================================\"\n" .
         "\t\@echo \"\"\n" .
         "\t\@echo \"   Do not use 'enVision TM' for developing methods.  Please read\"\n" .
         "\t\@echo \"the step on how to create a dynamic-linked library file.  The\"\n" .
         "\t\@echo \"help file, \$(HELP_FILE), is being created in the current\"\n" .
         "\t\@echo \"directory.  Please exit this xterm and follow those steps.\"\n" .
         "\t\@echo \"\"\n" .
         "\t\@echo \"Compiler: \$(CCXX)\"\n" .
         "\n" );
}
