/* for pr_extm_hw.c
 *  2001-04-23    rjn    created
*/

#ifndef PR_EXTM_HW_H
#define PR_EXTM_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
COUNT        pr_extm(COUNT cur_row, COUNT col, STA_TYP *s);
ANSI BOOL extm_parse_switches (TOK_LINE *line, STA_TYP *s);
ANSI BOOL extm_delete_sd (STA_TYP *s);

char* xml_to_html(char* xml_buffer, int tmid);
char* change_chan_header_and_data(char* buffer, int tmid);
char* change_ch_number(char* buffer, int tmid);
char* remove_invalid_chan_data(char* xml_buffer);
char* add_link_placeholders(char* buffer);
int   enclosed_tag_sanity_check(char* buffer);
const char* xml_full_sanity_check(char* buffer);
int   xml_check_tag(const char* buffer, const char* open, const char* close);

#else /* not_LTX_PROTOTYPES */ 

#endif  
#ifdef  _LTX_CXX
    }
#endif          
#endif
