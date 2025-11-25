#!/usr/bin/perl -w
# DVO 4/27/98
#
# A early prototype of an RPC generator.
# Intended to read an ASCII input file
# and generat several output streams - for
# the client side .hxx, for the client side
# wrapper and for the server side wrapper.

#  Revision History:
#
#  07-20-99   yux    Correct the errors

$Version = "10.4";
$the_shah_switch = 0;


%SimpleTypes = (        # types identified here will be using a bit-wise copy
        "int" => "0",
        "char" => "0",
        "float" => "0.0",
        "double" => "0.0",
        "bool" => "0",
        "short" => "0",
        "long" => "0",
        "BOOL" => "0",
        "COUNT" => "0",
        "LCOUNT" => "0",
        "WORD" => "0",
        "LWORD" => "0",
        "DOUBLE" => "0.0",
        "FLOAT" => "0.0"
        );



$debug_flag = 0;

$EOF=0;
{
open ( DEBUG,  ">DEBUG$Version.out") if ($debug_flag);

        # Simply copy stdin to stdout - until a START_RPC
        # is encountered.
        local($buffer);
        while ( ($buffer, $EOF) = &GetLine(0) ) {
                last if $EOF;

                if ($buffer =~ /START_RPC/) {
                        &ParseRPCBlock;
                } else {
                        print "$buffer\n";
                }
        }


&GenerateFiles(@procedure_list);



}
exit 0;



###################################################################################



sub ParseRPCBlock
{
        my($buffer,$ref);
        while ( ($buffer, $EOF) = &GetLine(1) ) {
                last if $EOF;
                if ($buffer =~ /PROCEDURE/) {
                        $ref =  &ParseRPC($buffer);
                        push (@procedure_list, ($ref));
                }


                if ($buffer =~ /CLASS_NAME/) {
                        ($junk, $ClassName) = split( /\s+/, $buffer);
                        $ServerHead1 = "";
                        $ServerHead2 = "";
                        $ClientClassName = uc($ClassName) . "_CLIENT";
                }
                
                
                ($junk, $ServerHead1) = split( /\s+/, $buffer) if ($buffer =~ /SERVER_HEAD1/);
                ($junk, $ServerHead2) = split( /\s+/, $buffer) if ($buffer =~ /SERVER_HEAD2/);

                #deal with macro varible defines
                if ($buffer =~ /DEFINE/) {
                    ($junk, $VariableName) = split( /\s+/, $buffer, 2);
                    push (@definelist, $VariableName);
                }

                # Now the individual RPC's definition is in arglist.
                # Call various routines that generate the appropriate
                # code.

                &DumpArgList(@$ref) if ($debug_flag);# a debug dump

                return $arglist if ($buffer =~ /END_RPC/);
        }

}



sub ParseRPC
# Reads in and processes one RPC definition.
{
        my($buffer) = @_; # The first input line.

        $arglist = ();
        
        my($rProcedure) = &ParseArguments($buffer); # Reads one argument line.
                        # By convention, the procedure name/type is treated
                        # as argument zero.
        push ( @$arglist, $rProcedure );

        while ( ($buffer, $EOF) = &GetLine($buffer, 1) ) { # Each argument
                                                # is on a seperate line.
                last if $EOF;
                last if ($buffer =~ /END_PROCEDURE/);

                if ($buffer =~ /COMMAND/) {
                        &ParseCommand($buffer,$rProcedure);
                } else {
                        $rArgument = &ParseArguments($buffer);
                        push ( @$arglist, $rArgument );
                }
        }

        if ($buffer =~ /END_PROCEDURE/) {
        } else {
                printf ("Expecting END_PROCEDURE - got %s\n", $buffer);
        }

&DumpArgList(@$arglist) if ($debug_flag);
        return $arglist;


}


sub ParseCommand
{
        local($input_line,$rProcedure) = @_;
        my($goodstuff,$comment) = split (/#/, $input_line, 2);
        $comment = "" if ! defined $comment;

        my(@tokens) = split( /\s+/, $goodstuff);
        shift(@tokens) if ($tokens[0] eq "");

        $$rProcedure{"command_name"} = $tokens[1];
}



sub ParseArguments
# Parses one line of RPC arguments.
{
        local($inputline) = @_;

        my($goodstuff,$comment) = split (/#/, $inputline, 2);
        $comment = "" if ! defined $comment;

        my(@tokens) = split (/\s+/, $goodstuff);
        shift(@tokens) if ($tokens[0] eq "");
        my($last_token_num) = $#tokens;

        if ($tokens[2] =~ /\ASTRING_/) {
                $last_token_num++;
                $index = $last_token_num;
                $tokens[$index] = $tokens[2];
                $tokens[$index] =~ s/\ASTRING_/ARRAY_/;
                $tokens[2] = "char";
        }


        my($name);
        my($direction);
        if ($the_shah_switch == 0) {
                $name = $tokens[0];
                $direction = $tokens[1];
        } else {
                $name = $tokens[1];
                $direction = $tokens[0];
        }
        my($type) = $tokens[2];
        my($typemodifier) = [ @tokens[3 .. $last_token_num ] ];
        my($index);
        my(%typemodifierhash);
        for ( $index = 3; $index <= $last_token_num; $index++) {
                $typemodifierhash{$tokens[$index]} = 1;
        }
        my($known_class) = 0;
        $known_class = 1 if (exists $typemodifierhash{"KNOWN_CLASS"});



        for ( $index = 3; $index <= $last_token_num; $index++) {
                if ($tokens[$index] =~ /\AARRAY_/) {
                        $array_size = substr $tokens[$index], 6;
                }
        }

        my($array_size) = "0"; # implies scalar (i.e. not an array)
        for ( $index = 3; $index <= $last_token_num; $index++) {
                if ($tokens[$index] =~ /\AARRAY_/) {
                        $array_size = substr $tokens[$index], 6;
                }
        }

        my($dynamic_array) = "0"; # implies statically allocated array (1 means "new" is needed)
        for ( $index = 3; $index <= $last_token_num; $index++) {
                if ($tokens[$index] =~ /\ADARRAY_/) {
                        $dynamic_array = 1;
                        $array_size = substr $tokens[$index], 7;
                }
        }

        my($client_pass_by) = "&";      # "" for pass-by-value, "&" for pass-by-reference,
                                        # "*" for pass-by-pointer (a variation of pass-by-refernce)
        $client_pass_by = "" if (       ($direction eq "IN") &&
                                ( exists $SimpleTypes{$type} ) &&
                                !(exists $typemodifierhash{REFERENCE} )
                        );

        $client_pass_by = "" if (       ($direction eq "IN") &&
                                ( $type eq "STRING" ) &&
                                !(exists $typemodifierhash{REFERENCE} )
                        );

        $client_pass_by = "&" if (      ($direction eq "OUT") &&
                                ( $type eq "STRING" ) &&
                                (exists $typemodifierhash{REFERENCE} )
                        );

        $client_pass_by = "*" if (      ($direction eq "OUT") &&
                                ( $type eq "STRING" ) &&
                                !(exists $typemodifierhash{REFERENCE} )
                        );

        $client_pass_by = "*" if (($array_size ne "0") || (exists $typemodifierhash{"POINTER"}) );
 




        my($server_pass_by) = $client_pass_by;
        $server_pass_by = "" if (       ($direction eq "IN") &&
                                ( exists $SimpleTypes{$type} ) );

#       $server_pass_by = "*" if (($array_size ne "0") || (exists $typemodifierhash{"POINTER"}) );
        $server_pass_by = "*" if ($array_size ne "0");

        my($server_call_by) = "";
        $server_call_by = "&" if ( ( exists $SimpleTypes{$type} ) && (exists $typemodifierhash{"POINTER"})  ||
                                   (($client_pass_by eq "*") && ($array_size eq 0)));


        my($rArgument) = {
                "name" => $name,
                "direction" => $direction,
                "type" => $type,
                "typemodifier" => $typemodifier,
                "client_pass_by" => $client_pass_by,
                "server_pass_by" => $server_pass_by,
                "server_call_by" => $server_call_by,
                "array_size" => $array_size,
                "dynamic_array" => $dynamic_array,
                "known_class" => $known_class,
                "comment" => $comment,
                "command_name" => "Missing COMMAND name in RPC generator's input file"
                };

        $classlist{$type}++  if ($known_class == 1);

        return $rArgument;
}






sub GetLine # returns 0 at EOF, 1 othersize.
{
        local($in_rpc) = @_;
        # Second is a flag indicating whether processing is within
        # an RPC block. If so, blank lines and comment lines are suppressed.

        local($buffer);

        if ($in_rpc) {
                while ( $buffer = <> ) {
                        return ("", 1) if eof();
                        chop($buffer);
                        $LineNumber++;

                        next if ($buffer =~ /^\s*$/);           # skip blank lines
                        next if (substr($buffer, 0, 1) eq "#");# skip lines starting with #
                        last;
                }
        } else {
                $buffer = <>;
                return ("", 1) if eof();
                chop($buffer);
                $LineNumber++;
        }

        return ($buffer, eof());
}



#################################################################
#################################################################
#################################################################
#################################################################
#################################################################
#################################################################
#################################################################
#################################################################

sub GenerateFiles
{
        my(@procedure_list) = @_;

        $date = `date`; chop($date);
        $pwd = `pwd`; chop($pwd);
        $hostname = `hostname`; chop($hostname);

        my($ref);


        foreach $ref (@procedure_list) {
                &DumpArgList(@$ref) if ($debug_flag);
        }

        $client_hxx = $ClassName . "_client.hxx";
        open ( CLIENT_HXX, ">" . $client_hxx);
        printf(CLIENT_HXX "\n"); # prevents Perl from generating a "used only once: possible typo" warning
        &InitClienthxxFile(CLIENT_HXX, $client_hxx);
        foreach $ref (@procedure_list) {
                &PrintOneHeaderDefinition(1,CLIENT_HXX, "   ", $ClientClassName,  @$ref);     # for client .hxx
        }
        &CompleteClienthxxFile(CLIENT_HXX, $client_hxx);

        $client_cxx = $ClassName . "_client.cxx";
        open ( CLIENT_CXX, ">" . $client_cxx);
        &InitClientcxxFile(CLIENT_CXX, $client_cxx);
        foreach $ref (@procedure_list) {
                &PrintOneClientWrapper(@$ref);
        }
        &CompleteClientcxxFile(CLIENT_CXX, $client_cxx);


        $server_hxx = $ClassName . "_server.hxx";
        open ( SERVER_HXX, ">" . $server_hxx);
        printf(SERVER_HXX "\n"); #prevent warning
        &InitServerhxxFile(SERVER_HXX, $server_hxx);
        foreach $ref (@procedure_list) {
                &PrintOneServerHeaderDefinition(SERVER_HXX, @$ref);
        }
        &CompleteServerhxxFile(SERVER_HXX, $server_hxx);



        $server_cxx = $ClassName . "_server.cxx";
        open ( SERVER_CXX, ">" . $server_cxx);
        &InitServercxxFile(SERVER_CXX, $server_cxx, @procedure_list);
        foreach $ref (@procedure_list) {
                &PrintOneServerSwitch(@$ref);
        }
        &ZZZZServercxxFile(SERVER_CXX, $server_cxx);
        foreach $ref (@procedure_list) {
                &PrintOneServerWrapper(@$ref);
        }
        &CompleteServercxxFile(SERVER_CXX, $server_cxx);

}






#################################################################
#################################################################
#################################################################
#################################################################
#################################################################
#################################################################
#################################################################
#################################################################






sub DumpArgList
{
        my(@arglist) = @_;
        my($index);
        printf(DEBUG "Dump of Argument List\n");
        for ($index = 0; $index <= $#arglist; $index++) {
                printf ( DEBUG  "%2d name=%s, ", $index, $arglist[$index]{"name"} );
                printf ( DEBUG  "direction=%s, ", $arglist[$index]{"direction"} );
                printf ( DEBUG  "type=%s, ", $arglist[$index]{"type"} );
                printf ( DEBUG  "client_pass_by=%s, ", $arglist[$index]{"client_pass_by"} );
                printf ( DEBUG  "server_pass_by=%s, ", $arglist[$index]{"server_pass_by"} );
                printf ( DEBUG  "server_call_by=%s, ", $arglist[$index]{"server_call_by"} );
                printf ( DEBUG  "known_class=%d, ", $arglist[$index]{"known_class"} );
                printf ( DEBUG  "array_size=%s, ", $arglist[$index]{"array_size"} );
                printf ( DEBUG  "comment=%s, ", $arglist[$index]{"comment"} );
                if ($index == 0) {
                        printf ( DEBUG  "command_name=%s, ", $arglist[$index]{"command_name"} );
                }

                my($numTypeModifiers) = scalar $#{$arglist[$index]->{"typemodifier"}};
                printf ( DEBUG  "number of type modifiers=%d\n", $numTypeModifiers+1 );
                my($local_index) = 0;
                for ($local_index = 0; $local_index <= $numTypeModifiers; $local_index++) {
                        printf ( DEBUG  "\t\ttypemodifier #%d=%s\n", $local_index+1, $arglist[$index]->{"typemodifier"}[$local_index] );
                }

        }
        printf( DEBUG  "\n");
}





sub PrintHeaderComment
{
        my($fid,$filename) = @_;
        printf($fid "/* DO NOT EDIT THIS FILE!\n");
        printf($fid " * Generated %s by %s (rev %s).\n", $date, $0, $Version);
        printf($fid " * Perl revision: $] (%s).\n", $^X);
        printf($fid " * Generated from %s in %s on %s\n",
                defined $ARGV ? $ARGV : "(standard input?)",
                $pwd, $hostname );
        printf($fid " */\n");
        printf($fid "/******************************************************************\n");
        printf($fid " *\t\tCopyright 1998, LTX Corporation, Westwood, MA\n");
        printf($fid " *\n");
        printf($fid " *\tAuthor: Perl Code Generator\n");
        printf($fid " *\t%s\n", $filename);
        printf($fid " *\n");
        printf($fid " ******************************************************************/\n");
}



sub InitClienthxxFile
{

        my($fid,$filename) = @_;
        &PrintHeaderComment($fid,$filename);


        printf($fid "#ifndef %s_HXX\n", uc($ClientClassName));
        printf($fid "#define %s_HXX\n", uc($ClientClassName));


        printf($fid "#include \"include/sock_ipc.hxx\"\n");
        printf($fid "#include \"include/ipc_msg.hxx\"\n");
        printf($fid "#include \"include/sts.hxx\"\n");
        printf($fid "#include \"mtp_boolean.h\"\n");
        printf($fid "#include \"evxa/EVX_Types.hxx\"\n");
        printf($fid "\n\n");

        #define the macros in the definelist
        my($variable);
        printf($fid "//macro definition\n");
        foreach $variable (@definelist) {
            printf($fid "#define  %s\n", $variable);
        }
        printf($fid "\n\n\n");
  
        #define the classes in classlist
        my($class_name);
        foreach $class_name (keys(%classlist)) {
            &PrintOneClassDefinition($fid, $class_name);
        }
        
        printf($fid "class %s\n{\nprivate:\n\n", $ClientClassName);
        printf($fid "   SOCK_IPC *sipc; // this is the connection to the NICIF and will be\n");
        printf($fid "                   // passed in via the constructor\n");
        printf($fid "   int hd;\n");
        printf($fid "   IPC_MSG msg;\n");
        printf($fid "   int dest;\n");
        printf($fid "\n\n\n");

        printf($fid "   // The following members are not implemented!\n");
        printf($fid "   %s();\n", $ClientClassName);
        printf($fid "   %s(const %s&);\n", $ClientClassName, $ClientClassName);
        printf($fid "   %s& operator=(const %s&);\n", $ClientClassName, $ClientClassName);
        printf($fid "\n\n\n");

        printf($fid "public:\n");
        printf($fid "   %s(SOCK_IPC *sock_ipc, int head, STS &sts);\n", $ClientClassName);
        printf($fid "   ~%s(){};\n", $ClientClassName);
        printf($fid "\n");

        printf($fid "   // The generated RPC member functions\n");

}

sub CompleteClienthxxFile
{

        my($fid,$filename) = @_;

        printf($fid "\n\n");
        printf($fid "};   // class %s\n", $ClientClassName);
        printf($fid "\n");
        printf($fid "#endif // %s\n", $ClientClassName);
        printf($fid "\n");
}



sub PrintOneHeaderDefinition
{
        my($for_hxx,$fid, $indent, $class_name, @arglist) = @_;


        printf($fid "%s//%s\n", $arglist[0]{"comment"}, $indent) if ($arglist[0]{"comment"} ne "");
        my($type) = $arglist[0]{"type"} eq "STRING" ? "char*" : $arglist[0]{"type"};
        printf($fid "%s%s %s%s(\n", $indent, $type . (($arglist[0]{"array_size"} eq 0) ? "" : "*"), 
               $for_hxx ? "" : $class_name . "::", $arglist[0]{"name"});

        my($index);
        for ($index = 1; $index <= $#arglist; $index++) {
                if ($arglist[$index]{"type"} eq "STRING") {
                        printf($fid "%s   %schar*%s\t%s,", $indent,
                                $arglist[$index]{"direction"} eq "IN" ? "const " : "",
                                $arglist[$index]{"client_pass_by"},
                                $arglist[$index]{"name"} );
                } elsif ($arglist[$index]{"known_class"}) {
                        printf($fid "%s   %s%s &%s,", $indent,
                                $arglist[$index]{"direction"} eq "IN" ? "const " : "",
                                $arglist[$index]{"type"},
                                $arglist[$index]{"name"} );
                } else {
                        printf($fid "%s   %s%s\t%s,", $indent,
                                $arglist[$index]{"type"},
                                $arglist[$index]{"client_pass_by"},
                                $arglist[$index]{"name"} );
                }

#               printf($fid ",") if ($index < $#arglist);


                printf($fid "\t//%s", $arglist[$index]{"comment"}) if ($arglist[$index]{"comment"} ne "");
                printf ($fid "\n");
        }
        printf($fid "%s   STS&\tsts%s", $indent, $for_hxx ? "" : "" );
        printf($fid ")%s\n\n", $for_hxx ? ";" : "" );
}


sub InitClientcxxFile
{
        my($fid,$filename) = @_;
        &PrintHeaderComment($fid,$filename);

        printf($fid "#include \"include/cmds.h\"\n");
        printf($fid "#include \"include/status_msg.h\"\n");
        #printf($fid "#include \"include/dsp_msg.h\"\n");
        printf($fid "#include \"%s_client.hxx\"\n", $ClassName);
        
        printf($fid "\n\n");
        printf($fid "%s::%s(SOCK_IPC *sock_ipc, int head, STS &sts) :\n",
                $ClientClassName, $ClientClassName );
        printf($fid "   hd(head),\n   sipc(sock_ipc)\n");
        printf($fid "{\n");
        if ($ServerHead2 eq "") {
                printf($fid "   if ((hd == 1) || (hd == 2)) dest = %s;\n", $ServerHead1);
        } else {
                printf($fid "   if (hd == 1) dest = %s;\n",$ServerHead1);
                printf($fid "   else if (hd == 2) dest = %s;\n",$ServerHead2);
        }
        printf($fid "   else {\n");
        printf($fid "      char buf[256];\n");
        printf($fid "      sprintf(buf,\"constructor: %s(%s) Bad head # (must be 1 or 2)\\n\",\n",
                $ClientClassName, "%08x,%d");
        printf($fid "         sock_ipc,head);\n");
        printf($fid "      sts.error (STS_ERROR,buf);\n");
        printf($fid "      return;\n");
        printf($fid "   }\n\n");

        printf($fid "   if (sipc == NULL) {\n");
        printf($fid "      char buf[256];\n");
        printf($fid "      sprintf(buf,\"constructor: %s(%s) NULL socket pointer!\\n\",\n",
                $ClientClassName, "%08x,%d");
        printf($fid "         sock_ipc,head);\n");
        printf($fid "      sts.error (STS_ERROR,buf);\n");
        printf($fid "      return;\n");
        printf($fid "   }\n}\n\n");





}

sub CompleteClientcxxFile
{
        my($fid,$filename) = @_;
}







sub PrintOneClientWrapper
{
        my(@arglist) = @_;
        $has_output = 0;

        &PrintOneHeaderDefinition(0, CLIENT_CXX, "", $ClientClassName, @arglist);
        printf(CLIENT_CXX "{\n");

        if ($arglist[0]{"type"} ne "void" ) {
                $has_output = 1;
                if (exists $SimpleTypes{$arglist[0]{"type"}} ) {
                    if ($arglist[0]{"array_size"} eq 0) {
                        printf(CLIENT_CXX "  %s rpc_return_value = %s;\n",
                                $arglist[0]{"type"},
                                $SimpleTypes{$arglist[0]{"type"}} );
                    } else {
                        printf(CLIENT_CXX "  %s rpc_return_value;\n",
                                $arglist[0]{"type"} . "*");
                    }
                } else {
                    printf(CLIENT_CXX "  %s rpc_return_value; // HELP - no default value\n",
                           $arglist[0]{"type"} eq "STRING" ? "char*" : $arglist[0]{"type"});
                }
        }


#       printf(CLIENT_CXX "  static int rpc_msg; // HELP static? how is this initialized?\n");
        printf(CLIENT_CXX "  LWORD rpc_status = STS_OK;\n\n");
        printf(CLIENT_CXX "  msg.write_msg(sipc, dest, %s, hd, rpc_status, sts);\n\n", $arglist[0]{"command_name"});

#       printf(CLIENT_CXX "  if (sts.ok()) {\n");
#       printf(CLIENT_CXX "     // Write the handle to the stream. If it is 0, the server will\n");
#       printf(CLIENT_CXX "     // then look for the function name, which we provide here.\n");
#       printf(CLIENT_CXX "     msg.write(msg, sts);\n");
#       printf(CLIENT_CXX "     if ((sts.ok()) && (msg == 0)) {\n");
#       printf(CLIENT_CXX "       msg.write_lstr(\"%s\", sts);\n",$arglist[0]{"name"});
#       printf(CLIENT_CXX "     }\n");
#       printf(CLIENT_CXX "  }\n\n");


#       printf(CLIENT_CXX "  // Send Checksum\n");
#       printf(CLIENT_CXX "  if(sts.ok()) msg.write_data(0/*HELP*/,sizeof(int),sts);\n\n");



        printf(CLIENT_CXX "  // Send each IN or IN_OUT argument\n");
        {
                my($index);
                for ($index = 1; $index <= $#arglist; $index++) {
                        if ( ($arglist[$index]{"direction"} eq "IN" ) ||
                                ($arglist[$index]{"direction"} eq "IN_OUT" ) ) {
                                                if ($arglist[$index]{"type"} eq "STRING") {
                                                        printf(CLIENT_CXX "  if(sts.ok()) msg.write_lstr((char*)%s,sts);\n",
                                                                $arglist[$index]{"name"});
                                                } elsif ($arglist[$index]{"known_class"}) {
                                                        printf(CLIENT_CXX "  if(sts.ok()) %s.write(msg,sts);\n",
                                                                $arglist[$index]{"name"});
                                                } else {
                                                        if ($arglist[$index]{"array_size"} eq "0") {
                                                                printf(CLIENT_CXX "  if(sts.ok()) msg.write(%s%s,sts);\n",
                                                                        ($arglist[$index]{"client_pass_by"} eq "*") ? "*" : "",
                                                                        $arglist[$index]{"name"});
                                                        } else {
                                                                printf(CLIENT_CXX "  if(sts.ok()) msg.write((LCOUNT)%s,sts);\n",
                                                                        $arglist[$index]{"array_size"});
                                                                printf(CLIENT_CXX "  if(sts.ok()) msg.write_data(%s,(LCOUNT)%ssizeof(%s),sts);\n",
                                                                        $arglist[$index]{"name"},
                                                                        &FormatSizeOfArray($arglist[$index]{"array_size"}),
                                                                        $arglist[$index]{"type"});
                                                        }
                                                }

                                }
                $has_output = 1 if ( ($arglist[$index]{"direction"} eq "OUT" ) ||
                                        ($arglist[$index]{"direction"} eq "IN_OUT" ) );
                }
        }
        printf(CLIENT_CXX "  if (sts.ok()) msg.close_write(sts);\n\n");



        if ($has_output == 0) {
                printf(CLIENT_CXX "  // This procedure returns no data, so there is no output data expected\n");
        } else {
                printf(CLIENT_CXX "  // Get the reply\n");
                printf(CLIENT_CXX "  if (sts.ok()) msg.read_reply(%s + 1, sts);\n\n",$arglist[0]{"command_name"});
                printf(CLIENT_CXX "  // If there is a problem in the passing of the message, move it\n");
                printf(CLIENT_CXX "  // into a local error.\n");
                printf(CLIENT_CXX "  if ( (sts.ok()) && (STS_OK != rpc_status) ) {\n");
                printf(CLIENT_CXX "    sts.error( rpc_status, dsp_status_msg(rpc_status) );\n");
                printf(CLIENT_CXX "  }\n\n");
        }



        if ($arglist[0]{"type"} ne "void") {
                printf(CLIENT_CXX "  // Get the return value\n");
                if ($arglist[0]{"type"} eq "STRING") {
                        printf(CLIENT_CXX "  if (sts.ok()) msg.read_lstr_buff(rpc_return_value,strlen(rpc_return_value),sts);\n\n");
                } elsif ( $arglist[0]{"array_size"} eq "0" ) {
                        printf(CLIENT_CXX "  if (sts.ok()) msg.read(rpc_return_value,sts);\n\n");
                } else {
                        printf(CLIENT_CXX "  if (sts.ok()) msg.read_data(rpc_return_value,%ssizeof(%s));\n\n",
                                &FormatSizeOfArray($arglist[0]{"array_size"}),
                                $arglist[0]{"type"} );
                }
        }



        if ($has_output == 1) { # process read arguments

                printf(CLIENT_CXX "  // Read out each OUT or IN_OUT argument\n");

                my($index);
                for ($index = 1; $index <= $#arglist; $index++) {
                        if ( ($arglist[$index]{"direction"} eq "OUT" ) ||
                                ($arglist[$index]{"direction"} eq "IN_OUT" ) ) {
                                                if ($arglist[$index]{"type"} eq "STRING") {
                                                    if ($arglist[$index]{"client_pass_by"} eq "*") {
                                                        printf(CLIENT_CXX "  if (sts.ok()) msg.read_lstr(*%s,sts);\n",
                                                                $arglist[$index]{"name"});
                                                    } else {
                                                         printf(CLIENT_CXX "  if (sts.ok()) msg.read_lstr(%s,sts);\n",
                                                                $arglist[$index]{"name"});
                                                    }
                                                } elsif ($arglist[$index]{"known_class"}) {
                                                        printf(CLIENT_CXX "  if (sts.ok()) %s.read(msg,sts);\n",
                                                                $arglist[$index]{"name"});
                                                } elsif($arglist[$index]{"array_size"} eq "0") {
                                                        printf(CLIENT_CXX "  if (sts.ok()) msg.read(%s%s,sts);\n",
                                                                ($arglist[$index]{"client_pass_by"} eq "*") ? "*" : "",
                                                                $arglist[$index]{"name"});
                                                } elsif ($arglist[$index]{"type"} eq "char") {
                                                        printf(CLIENT_CXX "  if (sts.ok()) msg.read_lstr_buff(%s,(LCOUNT)%s,sts);\n",
                                                                $arglist[$index]{"name"}, $arglist[$index]{"array_size"} );
                                                } else {
                                                        printf(CLIENT_CXX "  if (sts.ok()) msg.read_data(%s,%ssizeof(%s),sts);\n",
                                                                $arglist[$index]{"name"},
                                                                &FormatSizeOfArray($arglist[$index]{"array_size"}),
                                                                $arglist[$index]{"type"});
                                                }
                        }
                }
                printf(CLIENT_CXX "\n");
                printf(CLIENT_CXX "  // close the read, but don't mask the sts if there is one\n");
                printf(CLIENT_CXX "  if (sts.ok()) msg.close_read(sts);\n\n");
        }


        printf(CLIENT_CXX "  return%s;\n", $arglist[0]{"type"} eq "void" ? "" : " rpc_return_value");
        printf(CLIENT_CXX "}\n\n\n");
}


sub InitServercxxFile
{
        my($fid,$filename,@procedure_list) = @_;
        &PrintHeaderComment($fid,$filename);

        my($ref);

        printf($fid "\n\n");


        printf($fid "#include \"include/cmds.h\"\n");
        printf($fid "#include \"include/dsp_msg.h\"\n");
        printf($fid "#include \"%s_server.hxx\"\n", $ClassName);
        

        printf($fid "\n\n");


        foreach $ref (@procedure_list) {
                &PrintOneServerHeaderDefinition($fid, @$ref);
        }
        printf($fid "\n\n");


        printf($fid "int %s_rpc_handler(IPC_MSG& msg)\n{\n", $ClassName);
        printf($fid "   DSP_HDR *hdr = msg.rhdr();\n\n");
        printf($fid "   fprintf(stderr,\"In %s_rpc_handler(): hdr->cmd is 0x\%s\\n\", hdr->cmd);\n",
                        $ClassName, "%x");

        printf($fid "   switch (hdr->cmd) {\n");

}

sub ZZZZServercxxFile
{
        my($fid,$filename) = @_;

        printf($fid "      default:\n");
        printf($fid "         fprintf(stderr,\"%s_rpc_handler(): Unknown command (%s)\\n\",hdr->cmd);\n",
                        $ClassName, "%d");
        printf($fid "         return 1;\n");
        printf($fid "      }\n");

        printf($fid "   fprintf(stderr,\"%s_rpc_handler() at end\\n\");\n", $ClassName);
        printf($fid "   return 0;\n");
        #printf($fid "   }\n");
        printf($fid "}\n\n\n\n");

}

sub CompleteServercxxFile
{
        my($fid,$filename) = @_;
}





sub PrintOneServerSwitch
{
        my(@arglist) = @_;

        printf(SERVER_CXX "      case %s: %s_rpc_handler( msg );\n         break;\n", $arglist[0]{"command_name"}, $arglist[0]{"name"});

}

sub PrintOneServerWrapper
{
        my(@arglist) = @_;

        printf(SERVER_CXX "VOID %s_rpc_handler( IPC_MSG& rpc_msg )\n", $arglist[0]{"name"});
        printf(SERVER_CXX "{\n");
        printf(SERVER_CXX "  STS sts(STS_WARN); // Always STS_WARN in the server\n\n");

#       printf(SERVER_CXX "  // Verify the function called by the client is up to date\n");
#       printf(SERVER_CXX "  if ( !rpc_checksum_ok( 0/*HELP*/, rpc_msg, sts) ) return;\n\n");


        printf(SERVER_CXX "  // Declare the arguments\n");
        {
                my($index);
                for ($index = 0; $index <= $#arglist; $index++) {
                        local($name) = ($index == 0) ? "rpc_return_value" : $arglist[$index]{"name"};
                        local($type) = $arglist[$index]{"type"};
                        $type = "char*" if ($type eq "STRING");

                        if ($type ne "void") {
                            if ($arglist[$index]{"array_size"} eq "0") {
                                    printf(SERVER_CXX "  %-8s  %s;\n",
                                    $type,
                                    $name);
                            } else {
                                  printf(SERVER_CXX "  %-8s* %s = new %s[%s];\n",
                                        $type,
                                        $name,
                                        $type,
                                        $arglist[$index]{"array_size"});
                            }
                        }
                }
        }

        printf(SERVER_CXX "\n  // Get each IN and IN_OUT argument\n");
        $has_output = 0;
        { # process IN arguments

                my($index);
                for ($index = 1; $index <= $#arglist; $index++) {
                        if ( ($arglist[$index]{"direction"} eq "IN" ) ||
                                ($arglist[$index]{"direction"} eq "IN_OUT" ) ) {
                                        if ($arglist[$index]{"type"} eq "STRING") {
                                                printf(SERVER_CXX "  if (sts.ok()) rpc_msg.read_lstr(%s,sts);\n",
                                                        $arglist[$index]{"name"},
                                                        $arglist[$index]{"name"});
                                        } elsif ($arglist[$index]{"known_class"}) {
                                                printf(SERVER_CXX "  if (sts.ok()) %s.read(rpc_msg,sts);\n",
                                                        $arglist[$index]{"name"});
                                        } elsif ($arglist[$index]{"array_size"} eq "0") {
                                                printf(SERVER_CXX "  if (sts.ok()) rpc_msg.read(%s,sts);\n",
                                                        $arglist[$index]{"name"}
                                                        );
                                        } else {
                                                printf(SERVER_CXX "  if (sts.ok()) rpc_msg.read_data(%s,%ssizeof(%s),sts);\n",
                                                        $arglist[$index]{"name"},
                                                        &FormatSizeOfArray($arglist[$index]{"array_size"}),
                                                        $arglist[$index]{"type"},
                                                        );
                                        }
                        }
                $has_output = 1 if (    ($arglist[$index]{"direction"} eq "OUT" ) ||
                                        ($arglist[$index]{"direction"} eq "IN_OUT") );
                }
                printf(SERVER_CXX "\n  if (sts.ok()) rpc_msg.close_read(sts);\n\n");
        }




        { # call the function
                printf(SERVER_CXX "  if (sts.ok()) %s%s(",
                        $arglist[0]{"type"} eq "void" ? "" : "rpc_return_value = ",
                        $arglist[0]{"name"} );

                my($index);
                for ($index = 1; $index <= $#arglist; $index++) {
                        printf(SERVER_CXX ",") if ($index > 1);
                        printf(SERVER_CXX "%s%s", $arglist[$index]{"server_call_by"}, $arglist[$index]{"name"} );
                }
                printf(SERVER_CXX ");\n\n");
        }



        if ($arglist[0]{"type"} ne "void") {
                printf(SERVER_CXX "  rpc_msg.reply( sts.code(), sts );\n") if ($has_output == 1);
                if ($arglist[0]{"type"} eq "STRING") {
                        printf(SERVER_CXX "  if (sts.ok()) rpc_msg.write_data(rpc_return_value,strlen(rpc_return_value)+1,sts);\n\n");
                } elsif ($arglist[0]{"array_size"} eq "0") {
                        printf(SERVER_CXX "  if (sts.ok()) rpc_msg.write(rpc_return_value,sts);\n\n");
                } else {
                        printf(SERVER_CXX "  if (sts.ok()) rpc_msg.write_data(rpc_return_value,%ssizeof(%s),sts);\n\n",
                                &FormatSizeOfArray($arglist[0]{"array_size"}),
                                $arglist[0]{"type"});
                }
        }


        printf(SERVER_CXX "  // Send the OUT and IN_OUT arguments\n");
        {
                my($index);
                for ($index = 1; $index <= $#arglist; $index++) {
                        if ( ($arglist[$index]{"direction"} eq "OUT" ) ||
                                ($arglist[$index]{"direction"} eq "IN_OUT" ) ) {
                                        if ($arglist[$index]{"type"} eq "STRING") {
                                                printf(SERVER_CXX "  if (sts.ok()) rpc_msg.write_lstr((char *)%s,sts);\n",
                                                        $arglist[$index]{"name"});
                                        } elsif ($arglist[$index]{"known_class"}) {
                                                printf(SERVER_CXX "  if (sts.ok()) %s.write(rpc_msg,sts);\n",
                                                        $arglist[$index]{"name"});
                                        } elsif ($arglist[$index]{"array_size"} eq "0") {
                                                printf(SERVER_CXX "  if (sts.ok()) rpc_msg.write(%s,sts);\n",
                                                        $arglist[$index]{"name"});
                                        } else {
                                                printf(SERVER_CXX "  if (sts.ok()) rpc_msg.write_data(%s,%ssizeof(%s),sts);\n",
                                                        $arglist[$index]{"name"},
                                                        &FormatSizeOfArray($arglist[$index]{"array_size"}),
                                                        $arglist[$index]{"type"});
                                        }
                        }
                }
                printf(SERVER_CXX "\n  if (sts.ok()) rpc_msg.close_write(sts);\n\n");
        }

        {
                my($index);
                for ($index = 0; $index <= $#arglist; $index++) {
                        if ($arglist[$index]{"array_size"} ne "0") {
                                if ($index == 0)  { #the function itself 
                                    printf(SERVER_CXX "  delete []  rpc_return_value;\n");
                                } else {
                                    printf(SERVER_CXX "  delete [] %s;\n", $arglist[$index]{"name"});
                                }
                        }
                        if ( ($arglist[$index]{"direction"} eq "OUT" ) ||
                                ($arglist[$index]{"direction"} eq "IN_OUT" ) ) {
                                        printf(SERVER_CXX "  delete [] %s;\n", $arglist[$index]{"name"})
                                                if ($arglist[$index]{"type"} eq "STRING");
                        }
                }
        }

        printf(SERVER_CXX "}\n\n\n");

}








sub InitServerhxxFile
{
        my($fid,$filename) = @_;
        &PrintHeaderComment($fid,$filename);

        printf($fid "#ifndef %s_RPC_SERVER_HXX\n", uc($ClassName));
        printf($fid "#define %s_RPC_SERVER_HXX\n", uc($ClassName));
        printf($fid "\n");
        printf($fid "#include \"include/ipc_msg.hxx\"\n");
        printf($fid "#include \"include/sts.hxx\"\n");
        printf($fid "\n\n");

        #define the macros in the definelist
        my($variable);
        printf($fid "//macro definition\n");
        foreach $variable (@definelist) {
            printf($fid "#define  %s\n", $variable);
        }
        printf($fid "\n\n\n");

        #define the classes in classlist
        my($class_name);
        foreach $class_name (keys(%classlist)) {
            &PrintOneClassDefinition($fid, $class_name);
        }

        printf($fid "extern  int %s_rpc_handler(IPC_MSG&);\n\n", $ClassName ); 


}




sub CompleteServerhxxFile
{
        my($fid,$filename) = @_;

        printf($fid "\n#endif // %s_RPC_SERVER_HXX\n", uc($ClassName));
}




sub PrintOneServerHeaderDefinition
{
        my($fid, @arglist) = @_;

        if ($fid eq SERVER_HXX) 
        {
            printf($fid "extern ");
            &PrintOneHeaderDefinition(1, $fid, "", $ClassName, @arglist);
        }
        else
        {
            printf($fid "static VOID %s_rpc_handler(IPC_MSG&);\n", $arglist[0]{"name"});
        }
}





sub FormatSizeOfArray
{
        local( $array_size ) = @_;
        return "" if ($array_size eq "0");
        return $array_size . "*";
}

sub PrintOneClassDefinition
{
        my($fid, $class_name) = @_;

        printf($fid "//User should complete the class definition later\n");
        printf($fid "class %s\n{\npublic:\n\n", $class_name);
        printf($fid "   void read(IPC_MSG msg, STS &sts)\n   {\n   }\n\n");
        printf($fid "   void write(IPC_MSG msg, STS &sts) const\n   {\n   }\n"); 
        printf($fid "};\n\n\n");
}
