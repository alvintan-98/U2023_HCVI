#include "qaParserUtils.h"

// Replace the extension of one filename with another extension
std::string replaceExt (std::string origFilename, std::string ext)
{
	std::string::size_type strIndex;
	std::string newFilename;
	    
	strIndex = origFilename.find_last_of(".");
	if (strIndex != std::string::npos) {
	  newFilename = origFilename;
	  newFilename.replace(strIndex, origFilename.length(), ext);  
	} else {
	  newFilename = origFilename + ext;
	}
	return newFilename;
}


// strip whitespace from the right side of a string
char *strcond(char *buffer)
{
  size_t i;
  char *p;
  size_t len_str;

  len_str = strlen(buffer);
  p = &buffer[len_str-1];

  for (i = 0; i < len_str; i++, p--) {
    if (isspace(*p) != 0) {
      *p = '\0';
    } else {
      break;
    }
  }

  return (buffer);
}
