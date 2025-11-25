#ifndef PATNAMES_HXX
#define PATNAMES_HXX
/*
    Module: PatNames.hxx
    Author: Ed McLaughlih
    Date:   3/20/91
    Purpose:

    This module contains functions that deal with string names used in
    pattern and super_pattern objects.
    All strings returned are created with 'new' and should be deleted
    by user when no longer needed.

    The functions include:

        char     *MakeFullPatName (char *super_pat_name, char *pat_name)
                  Returns a pattern object name made from the 2 input names.
        char     *GetSuperPatPart (char *full_name)
                  Returns the super pattern portion of a full name.
        char     *GetPatternPart (char *full_name)
                  Returns the pattern portion of a full name.
        char     *GetSuperPatFileName (char *super_pat_name)
                  Returns a super pattern file name.
        char     *GetPatFileName (char *pat_name)
                  Returns a pattern file name.
        int       isValidPatternName (char *name, char concat = 0)
                  Returns true if name is a syntactically valid pattern name
        int       isValidPathName (char *path)
                  Returns true if path is a syntactically valid path name

    pat_name and super_pat_name are strings that could be object names.
    full_name is a contatination of a super_pat_name and pat_name with a '.'
    concat is usually the sp_pat_concat character.

*/

#define sp_pat_concat      '.'
#define pat_file_extension ".sub"
#define sp_file_extension  ".spt"

/*
 *  Return a string "sp_aaa.pat_bbb" from arguments "sp_aaa" and "pat_bbb"
 */
char     *MakeFullPatName (char *super_pat_name, char *pat_name);

/*
 *  Return the super_pattern name "sp_aaa" from the pattern object name "sp_aaa.pat_bbb"
 */

char     *GetSuperPatPart (char *full_name);

/*
 *  Return the pattern name "pat_bbb" from the pattern object name "sp_aaa.pat_bbb"
 */
char     *GetPatternPart (char *full_name);

/*
 *  Return the pattern file name "pat_bbb.sub" from the pattern name "pat_bbb"
 */
char     *GetPatFileName (char *pat_name);

/*
 *  Return the super_pattern file name "sp_aaa.spt" from the super_pattern name "sp_aaa"
 */
char     *GetSuperPatFileName (char *super_pat_name);

/*
 * Validate string. Returns true if all characters are A-Z,a-z,0-9 or '_'.
 * A single additional character 'concat' may be also specified. The pattern name is
 * formed by joining the SuperPattern and Pattern names with sp_pat_concat.
 */
int       isValidPatternName (char *name, char concat = 0);

/*
 * Validates a directory path name string. Returns true if all characters are valid.
 */
int       isValidPathName (char *path);

#endif
