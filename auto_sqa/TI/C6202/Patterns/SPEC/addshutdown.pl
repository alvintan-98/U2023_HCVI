#!/usr/local/bin/perl5
# written by Brendan Burgess; modified by Jim Irizarry 08/02/00
# 12/17/96
# 
#
print "==================================================\n";
print "Running script to add ShutDown Vectors to Pattern \n";
print "==================================================\n";
@files=@ARGV;                                   #get file arguments
foreach $file (@files) {                        #loop through files
 $origname = $file;                             #save original names
 &uncompress;
 open(FILE,"$file")|| die "Could not open $file";  #open file for processing
 open(OUT,">temp4")|| die "Could not open temp4";    #open temp4 file
 open(WFT,">>/db/CDSPPE1/C6000/C6202/FUSION/F6202B6/WFT_list")|| die "Could not open /db/CDSPPE1/C6000/C6202/FUSION/F6202B6/WFT_list";
 print "Processing $file ... stand by\n";
 while (<FILE>) {

   if ($_ =~ /.*}.*/)                        # search for closing brace at end of pattern
     {
     print OUT "*---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ss* ",$field[1]," ",$field[2],"; \" Shutdown Vector        \"\n";
     print OUT "*---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ss* ",$field[1]," ",$field[2],"; \" Shutdown Vector        \"\n";
     print OUT "*---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ss* ",$field[1]," ",$field[2],"; \" Shutdown Vector        \"\n";
     print OUT "*---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ss* ",$field[1]," ",$field[2],"; \" Shutdown Vector        \"\n";
     print OUT $_;                              #Print line out to file
     print WFT $field[1],"\n";
      }
     else
      {                                       #for all other lines,
      print OUT $_;                              #copy line to file
      @field = split;      # get the waveformtable reference
      }
  }
 close(OUT);
 close(FILE);
 close(WFT);
 system ("mv temp4 $file");                      #copy temp4 file into original 
 &compress;
 print "Processing Complete for $origname\n\n";
 print "---------------------------------\n";
}

# Subroutine to uncompress or gunzip files as necessary
sub uncompress {
 if ($file =~ /.*gz$/) {                      #see if files are gzipped
   chop($file);                                 #chop off the .gz extention
   chop($file);     
   chop($file);
   print "Gunzipping $origname ... stand by\n";
   system ("gunzip $file");
   print "Gunzipping Complete.\n";
   }
 if ($file =~ /.*Z$/) {                      #see if files are compress
   chop($file);                                 #chop off the .Z extention
   chop($file);     
   print "Uncompressing $origname ... stand by\n";
   system ("uncompress $file");
   print "Uncompressing Complete.\n";
   }
 }
# Subroutine to compress or gzip files as necessary
sub compress {
 if ($origname =~ /.*gz$/) {                  #if original was gzipped, then zip it up
   print "Zipping $file up ... stand by\n";
   system ("gzip $file");
   print "Gzipping Complete.\n";
   }
 if ($origname =~ /.*Z$/) {                  #if original was compressed, then compress it up
   print "Compressing $file ... stand by\n";
   system ("compress $file");
   print "Compressing Complete.\n";
   }
  }
