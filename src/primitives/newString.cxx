// A string class that allocates space with new
// rrvt 5/9/01


#include "newString.hxx"


inline void NewString::makeCopy(const char* s) {
  if (s) {stg = new char[strlen(s) + 1]; strcpy(stg, s);}
  else    stg = 0;
  }


NewString::NewString(const char* s) {makeCopy(s);}


NewString::NewString(const char* s, int n) {

  stg = n > 0 ? new char[n+1] : 0;

  if (s && stg) {memcpy(stg, s, n); stg[n] = 0;}
  }


NewString::NewString(int n) {stg = new char[n + 1]; stg[0] = 0;}


NewString::NewString(NewString& s) {makeCopy(s.stg);}



NewString::~NewString() {if (stg) {delete [] stg; stg = 0;}}


NewString& NewString::operator=(const char* s) {
  
  if (stg != s) {if (stg) delete [] stg;         makeCopy(s);}
  
  return *this;
  }


NewString& NewString::operator=(NewString& s) {

  if (this != &s) {if (stg) delete [] stg;      makeCopy(s.stg);}
   
  return *this;
  }




NewString& NewString::operator+=(const char* s) {
NewString ns(length() + (s ? strlen(s) : 0) + 1);

  if (stg) strcpy(*ns, stg);
  if (s)   strcat(*ns,   s);

  if (stg) delete [] stg;
  stg = *ns; ns.stg = 0; return *this;
  }


NewString& NewString::operator+=(NewString& s) {
NewString ns(length() + s.length() + 1);

  if ( stg) strcpy(*ns,  stg);
  if (*s)   strcat(*ns, *s);

  if (stg) delete [] stg;
  stg = *ns; ns.stg = 0; return *this;
  }



NewString operator+(NewString& lhs, NewString& rhs) {

NewString rslt(lhs.length() + rhs.length() + 1);

  if (*lhs) strcpy(*rslt, *lhs);
  if (*rhs) strcat(*rslt, *rhs);

  return rslt;
  }


NewString operator+(NewString& lhs, const char* rhs) {

NewString rslt(lhs.length() + (rhs ? strlen(rhs) : 0) + 1);
  
  if (*lhs) strcpy(*rslt, *lhs);
  if ( rhs) strcat(*rslt,  rhs);

  return rslt;
  }


NewString operator+(const char* lhs, NewString& rhs) {

NewString rslt((lhs ? strlen(lhs) : 0) + rhs.length() + 1);
  
  if ( lhs) strcpy(*rslt,  lhs);
  if (*rhs) strcat(*rslt, *rhs);

  return rslt;
  }

