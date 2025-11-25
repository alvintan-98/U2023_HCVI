#include "osid.h"

#if ((defined Kalos_i960) && !(defined _GLOBAL_VAR_))
extern const char kVersionPrefix[];
extern const char kJustVersion[];
extern const char kVersionSuffix[];
extern const char kVersion[];
extern const char kCopyright[];
#else
const char kVersionPrefix[] = "B";
const char kJustVersion[] = "1.8.9";   /* Don't prefix with D,B,V, etc */
const char kVersionSuffix[] = "";
const char kVersion[] = "Kalos Software Version B1.8.9";
const char kCopyright[] = "Copyright © 1997-2001 Credence Systems Corp.";
#endif
