#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/unistd.h>

#include <cstring>
#include <cstdio>
#include <cstdlib>

using namespace std;

void usage()
{
  cout << endl << "encodeDbMd5um [DB] [Version] [md5sum]" << endl;
  cout << "  Where DB = CdbInstrumentDepends.properties" << endl;
  cout << "  Where Version = the DbVersion from the DB" << endl;
  cout << "  Where md5sum = the output value of md5sum for the DB" << endl;
  cout << " Note: must run this from the default_db directory!!!"  << endl << endl;
}


int main (int argc, char** argv)
{
  FILE *fdOld;
  FILE *fdNew;
  bool writeIt = false;
  bool readIt = true;
  int version, newVersion, i, newFlen, flen, newSlen, slen;

  // Need 3 args, but also allow for -help or --help
  if ((argc < 2) || 
      ((strncmp(argv[1], "-h", 2) == 0) || 
       (strncmp(argv[1], "--h", 3) == 0))) {
    usage();
    exit(0);
  }
  if ((argc == 2) && (strncmp(argv[1], "-p", 2) == 0)) {
    writeIt = false;
  } else if (argc != 4) {
    usage();
    exit(0);
  } else {
    writeIt = true;
  }

  std::string filename = "D10-CdbMd5sums.bin";

  if (writeIt) {

    // open the binary file for reading
    fdOld = fopen(filename.c_str(), "a+");
    
    // create a temporary file for the output
    fdNew = fopen("tmpCdbMd5sums.bin", "w");
    if (fdNew == NULL) {
      printf ("ERROR: Cannot open file: tmpCdbMd5sums.bin\n");
      exit(0);
    } else {
      printf ("File: tmpCdbMd5sums.bin opened for writing\n");
    }    

    // convert version to an integer
    if ((newVersion = atoi(argv[2])) == 0) {
      printf("ERROR: version (%d) must be greater or equal to \"1\"\n", newVersion);
      exit(0);
    }

    // encode the filename
    newFlen = strlen(argv[1]);
    for (i = 0; i < newFlen; i++) {
      argv[1][i] += 0x30;
    }

    // encode the md5sum
    newSlen = strlen(argv[3]);
    for (i = 0; i < newSlen; i++) {
      argv[3][i] += 0x30;
    }
    
    bool wrote_it = false;
    
    while (1 == 1) {
      char file[1024];	 
      char sum[1024];	 
      size_t nmemb;
      nmemb = fread(&version, sizeof(int), 1, fdOld);
      if (nmemb == 0) {
	// Hit EOT and not written yet, write it.
	printf("\nEOF\n");
	if (!wrote_it) {
	  fwrite(&newVersion, sizeof(int), 1, fdNew);
	  fwrite(&newFlen, sizeof(int), 1, fdNew);
	  fwrite(argv[1], sizeof(char), newFlen, fdNew);
	  fwrite(&newSlen, sizeof(int), 1, fdNew);
	  fwrite(argv[3], sizeof(char), newSlen, fdNew);
	}
	fclose(fdOld);
	fclose(fdNew);
	exit(0);
      }

      // Finish reading the next line in the file
      nmemb = fread(&flen, sizeof(int), 1, fdOld);
      nmemb = fread(&file, sizeof(char), flen, fdOld);
      file[flen] = '\0';
      nmemb = fread(&slen, sizeof(int), 1, fdOld);
      nmemb = fread(&sum, sizeof(char), slen, fdOld);
      sum[slen] = '\0';

      // If it matches the version and name, then overwrite it
      if ((version == newVersion) && 
	  (strcmp(argv[1], file) == 0)) {
	// Overwrite it
	fwrite(&newVersion, sizeof(int), 1, fdNew);
	fwrite(&newFlen, sizeof(int), 1, fdNew);
	fwrite(argv[1], sizeof(char), newFlen, fdNew);
	fwrite(&newSlen, sizeof(int), 1, fdNew);
	fwrite(argv[3], sizeof(char), newSlen, fdNew);
	wrote_it = true;
      } else {
	// Copy the existing line into the output file
	fwrite(&version, sizeof(int), 1, fdNew);
	fwrite(&flen, sizeof(int), 1, fdNew);
	fwrite(file, sizeof(char), flen, fdNew);
	fwrite(&slen, sizeof(int), 1, fdNew);
	fwrite(sum, sizeof(char), slen, fdNew);
      }
    }
  }
  
  if (readIt) {
    // Now print it out for visual confirmation
    char file[1024];	 
    char sum[1024];	 
    size_t nmemb;
    fdOld = fopen(filename.c_str(), "r");
    while (1 == 1) {
      nmemb = fread(&version, sizeof(int), 1, fdOld);
      if (nmemb == 0) {
	printf("\nEOF\n");
	fclose(fdOld);
	exit(0);
      }
      printf("\n%d: ", version);

      nmemb = fread(&flen, sizeof(int), 1, fdOld);
      nmemb = fread(&file, sizeof(char), flen, fdOld);
      for (i = 0; i < flen; i++) {
	file[i] -= 0x30;
      }
      file[flen] = '\0';
      printf("%s ", file);

      nmemb = fread(&slen, sizeof(int), 1, fdOld);
      nmemb = fread(&sum, sizeof(char), slen, fdOld);
      for (i = 0; i < slen; i++) {
	sum[i] -= 0x30;
      }
      sum[slen] = '\0';
      printf(" %s\n", sum);
    }
  }
}
