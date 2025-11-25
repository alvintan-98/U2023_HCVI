#ifndef VSEVERSION_H
#define VSEVERSION_H

// this file contains version information for slickedit.  this version
// info is used in all resource files and should also be used whenever version
// messages are needed.  this provides a single place to update the version for
// all things pertaining to the product.

#define VSE_VERSION_STR                "10.0.3"
#define VSE_VERSION_PATCH_STR          "10.0.3"
#define VSE_DEMO_VERSION_PATCH_STR     "10.0.3 demo"
#define VSE_VERSION_YEAR               "2005"
#define VSE_FLEXLM_VERSION_STR         "10.0"

// numerical representation of version
#define VSE_VERSION_HEX                0x0A000300 // 0xMajorMinorSubBuild - Used for version comparisons
#define VSE_VERSION_MAJOR              10
#define VSE_VERSION_MINOR              0
#define VSE_VERSION_SUB                3
#define VSE_VERSION_BUILD              0

#define VSE_VERSION_PRODUCT_NAME       "SlickEdit"
#define VSE_VERSION_PRODUCT_NAME_SHORT "VSE"

#define VSE_VERSION_COMPANY_NAME       "SlickEdit Inc."
#define VSE_VERSION_COPYRIGHT          "Copyright 1988-" VSE_VERSION_YEAR " " VSE_VERSION_COMPANY_NAME
#define VSE_VERSION_TRADEMARK          ""


// these defaults are used for all files that have no individual version
// tracking.  this ensures that they are always set to the same version
// as the product.  the reason for having a second set of defines
// that mirror the product set is to draw distinction between what
// values are to be used for the product and what values are to be
// used for individual files.
#define VSE_VERSION_FILE_STR           VSE_VERSION_STR

#define VSE_VERSION_FILE_MAJOR         VSE_VERSION_MAJOR
#define VSE_VERSION_FILE_MINOR         VSE_VERSION_MINOR
#define VSE_VERSION_FILE_SUB           VSE_VERSION_SUB
#define VSE_VERSION_FILE_BUILD         VSE_VERSION_BUILD





//
// slickedit version history
//
// 9.0.0.0
//
// 8.0.1.0
//
//
// 8.0.0.0
//
//   - move to centralized version file
//
#endif
