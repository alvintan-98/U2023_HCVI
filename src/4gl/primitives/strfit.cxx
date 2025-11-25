//  from EDN April 89, page 214  author David Rankin, @ Prime computer
//
//  function strfit, is a direct replacement for strcmp, which allows you to                                       
//  abbreviate the target string by leaving out chars, so the more chars you
//  leave in the more likely you'll get a valid match. Note that abbreviations 
//  are not case sensitive.
//
//  example: 
//      target word = LogicWaveform 
//      matches = lw, lgwf, LogWvfm
//
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//

#include <ctype.h>
