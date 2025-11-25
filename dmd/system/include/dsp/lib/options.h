
#ifndef	_OPTIONS_H_
#define	_OPTIONS_H_

/*
 * File parsing options...
 */
#define	FILE_PARSE_WHITE			0x00000001UL	/* allow whitespace in pathnames */
#define	FILE_PARSE_BACKSLASH		0x00000002UL	/* allow backslashes in pathnames */

/*
 * Helper macros
 */
#define	IsFileWhiteSpaceAllowed()		!!(getFileParseOptions() & FILE_PARSE_WHITE)
#define	IsFileBackslashAllowed()		!!(getFileParseOptions() & FILE_PARSE_BACKSLASH)

#endif

