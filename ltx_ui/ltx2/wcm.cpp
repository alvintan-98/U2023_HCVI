/* 
 *  wcm.cxx  --  waveform control memory table 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.  
 *  02-13-95    Ken     Modified WCM_DATA::WCM_DATA used = instead of |= to set flag, 
 *				so purify is happy.
 *  10-12-93    Ken     Modified WCM_DATA::image_write 
 *  06-30-93    JHP     Changed use formatter_boards in write_acm_rec() to
 *                      calculate the board number from the master channel
 *                      number
 *  04-07-93    Ken     Added WCM_DATA::image_write called by make image
 *  03-19-93    JHP     Re-implemented write_acm_rec()
 *  03-08-92    JHP     Changed use_fmt() and unuse() to keep track of the number
 *                      of entries of each type and all new entries for incremental 
 *                      loading. 
 *                      Added WCM_DATA::dump() WCM_DATA::read_data_a(), 
 *                      WCM_DATA::read_data_b(), WCM::dump(), WCM::modified_cnts(), 
 *                      WCM::incr_load_wcm(), WCM::write_acm_rec(), and 
 *                      WCM::incr_load_acm()
 *  11-22-91    Ken     Changed WCM_DATA::object_file_entry to write A side then B
 *  09-03-91    EYM     Added WCM_DATA::object_file_entry()
 *  13-Aug-91   Ken     Added Void* and size args to hash methods
 *                      Added WCM_DATA_ENTRY::compare
 *  20-Feb-91   JHP     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdarg.h>
#include <setjmp.h>
#include <string.h>

#include "include/ltx_std.h" 
#include "include/wcm.hxx" 
#include "include/hash.hxx" 
#include "include/sts.hxx" 
#include "include/object_file.hxx"
#include "include/indent_strm.hxx"

PRIVATE BOOL    debug_acm = NO; 
#define CHECK_LW_STS   if(!sts.ok()) return(0)

IMPORT (main)        BOOL            debug_sq;
IMPORT (main)        BOOL            cmf_test;

/*-h-   INT  WCM_DATA_ENTRY::compare (VOID *vp, WORD n) 
 * 
 *      VOID   *vp              - List of format values
 *      WORD    n               - Number of elements in list
 * 
 *      Compares the WCM_DATA_ENTRY values with the list of fmt values
 *      of size n supplied as parameters.  Returns a 0 if a match is 
 *      found, and a -1 if they are not equal.
 * 
 */ 
INT  WCM_DATA_ENTRY::compare (VOID *vp, WORD n) 
    {
    BYTE *p, *v;
    WORD cnt;

    for (p = (BYTE *)vp, v = (BYTE *)wcm_data->value, cnt = n; cnt-- ;)
        {
        if (*p++ != *v++) 
            return (-1);
        }
    return (0);
    } 

/*-h-   WORD WCM::use_fmt (VOID* fmt, WORD num, BOOL shd) 
 * 
 *      VOID   *fmt             - List of format values
 *      WORD    num             - Number of elements in list
 *      BOOL    shd             - YES if shd instruction, NO otherwise
 * 
 *      use_fmt() looks up the specified formats in the table.  It returns 
 *      the index that corresponds to the formats.  Because it increments 
 *      the related use counts, it should not be called more than once per 
 *      vector without calling unuse(). 
 * 
 */ 
 
WORD WCM::use_fmt (VOID* fmt, WORD num, BOOL shd) 
{ 
    WCM_DATA    *wcm;

    STS   sts(STS_DIE);
  //create a new entry for the hash table
    WCM_DATA_ENTRY   *entry = new WCM_DATA_ENTRY; 
 
  //try to add the new entry
    WCM_DATA_ENTRY *cur_entry = hash.add (fmt, num, entry);      
 
  //if found a different entry, delete ours and return the current one
    if (cur_entry != entry) 
        {
        delete entry; 
        wcm = cur_entry->wcm_data;
        wcm->use_cnt++; 
        if (shd)
            { 
            if (wcm->shd_use_cnt == 0) 
                { 
                num_wca_entries++; 
                num_shd_entries++; 

              //if this entry wasn't already shd, add it to new list
                if (!wcm->mod() && !wcm->shd())
                    new_list.append_uniq (wcm);
                }
            wcm->shd_use_cnt++;
            }
        if (debug_sq)
            printf ("Add use of WCM. Index = %d  Use Count = %d  SHD Use Count = %d\n",
                             wcm->wcm_index, (int)wcm->use_cnt, (int)wcm->shd_use_cnt);
        return (wcm->wcm_index); 
        } 
 
  //allocate a new slot in the table 
    wcm = new WCM_DATA ((WORD) tbl.alloc(sts), (WORD *)fmt, num, shd); 
    tbl.set (wcm->wcm_index, wcm, sts); 
 
  //increment the use counts 
    num_wca_entries++; 
    if (shd) 
        { 
        num_wca_entries++; 
        num_shd_entries++; 
        }
    new_list.append (wcm);

  //point the hash table entry at the wcm data in the table 
    cur_entry->wcm_data = wcm;

    if (debug_sq)
        printf ("New use of WCM. Index = %d  Use Count = %d  SHD Use Count = %d\n",
                         wcm->wcm_index, (int)wcm->use_cnt, (int)wcm->shd_use_cnt);

  //note that this wcm has been modified 
    modified = YES; 

  //return the new slot 
    return (wcm->wcm_index); 
}     
/*-h-   CONSTRUCTOR WCM_DATA::WCM_DATA (index, VOID* fmt, WORD num, shd) 
 * 
 *      WORD        index       - index into wcm table (default 0) 
 *      VOID        *fmt        - List of format values
 *      WORD        n           - Number of elements in list [in bytes]
 *      BOOL        shd         - YES if from vector with shd opcode, NO otherwise 
 * 
 *      Initializes the WCM_DATA structure.  The use count is initialized to 
 *      1.  The shd use count is initialized to one of shd is YES, 0 otherwise. 
 *      A new list is allocated for the format values and the parameter 
 *      is copied. 
 */ 
 
CONSTRUCTOR WCM_DATA::WCM_DATA (WORD index, VOID* fmt, WORD n, BOOL shd) 
{ 
    FAST    WORD *s, *d;
    FAST    WORD cntr;

    wcm_index = index; 
    wca = 0; 
    if (fmt) 
        { 
        value = new WORD [n/2];
        num = n;
        for (cntr = n/2, s = (WORD *)fmt, d = (WORD *)value; cntr--; )
            *d++ = *s++;
        } 
    else 
        { 
        num = 0; 
        value = NULL; 
        }
    use_cnt = 1; 
    if (shd)
        shd_use_cnt = 1; 
    else 
        shd_use_cnt = 0; 
 
  //note that this entry is new
    flags = WD_NEW; 
} 

/*-h-   DESTRUCTOR WCM_DATA::~WCM_DATA() 
 * 
 *      Deletes the storage used by WCM_DATA for the format string 
 */ 
 
DESTRUCTOR WCM_DATA::~WCM_DATA() 
{ 
    delete (value);  
}

/*-h-   VOID WCM::unuse (wcm_index, shd) 
 * 
 *      WORD        wcm_index       - index into wcm table that is no longer 
 *                                    used by a vector 
 *      BOOL        shd             - YES if vector contains an shd opcode, NO 
 *                                    otherwise
 *       
 *      unuse() notifies the wcm table that the specified index is no longer 
 *      used by a vector.  It should be called whenever a vector is deleted 
 *      or modified 
 */ 
 
VOID WCM::unuse (WORD wcm_index, BOOL shd) 
{
  //get the wcm from the table
    WCM_DATA *wcm = tbl[wcm_index]; 
    if (!wcm) 
        crash (STS_ERROR, "unusing non-existent wcm index %d\n", wcm_index); 

  //decrement its use counts 
    wcm->use_cnt--; 
    if (shd) 
        {
        wcm->shd_use_cnt--; 
        if (wcm->shd_use_cnt == 0) 
            {
            num_shd_entries--; 
            num_wca_entries--;

          //if this wasn't originally shd, remove from new list
            if (!wcm->shd()) 
                new_list.del_elem (wcm);
            }
        }
 
    if (debug_sq)
        printf ("Dec use of WCM. Index = %d  Use Count = %d  SHD Use Count = %d\n",
                         wcm->wcm_index, (int)wcm->use_cnt, (int)wcm->shd_use_cnt);

  //if no longer used, delete it from the table and the hash table
    if (wcm->use_cnt == 0) 
        {
        if (debug_sq)
            printf ("Delete use of WCM. Index = %d\n",wcm_index);
        STS sts(STS_DIE);
        tbl.free (wcm_index, sts); 
        WCM_DATA_ENTRY *entry = hash.rm (wcm->value, wcm->num); 
 
      //decrement the number of entries in the table 
        num_wca_entries--;
        if (wcm->mod()) 
            new_list.del_elem (wcm);

      //free up the hash entry and the wcm data 
        delete (entry); 
        delete (wcm); 
        } 
 
}
    
/*-h- LCOUNT WCM_DATA::object_file_entry(STRM &obj, WORD side, STS & sts)
 *
 *  STRM  & obj     - file to write into
 *  WORD    side    - Value of either WCM_A_SIDE or WCM_B_SIDE
 *  STS   & sts     - returned status
 *  
 *  Writes WCM_OBJ_ENTRY portion and value of WCM_DATA class 
 *  into stream file 'obj'.
 *  Returns the number of bytes written
 *  
 */
LCOUNT WCM_DATA::object_file_entry(STRM &obj, WORD side, STS & sts )
    {
    WORD    *v_ptr;
    WORD     v_cntr;

    obj.write(&wcm_index, sizeof(WCM_OBJ_ENTRY), sts);  //write out WCM_OBJ_ENTRY structure
    if(!sts.ok())
        return(0);                                

    v_ptr = value + side;
    v_cntr = (num/sizeof(WORD))/2;      // v_cntr is number of WORDS per side

    while (v_cntr--)
        {
        obj.write(v_ptr, sizeof(WORD) , sts);    // write out wcm data
        v_ptr += 2;                     // Skip the other side
        if(!sts.ok())
            return(0);
        }
    return((num / 2) + sizeof(WCM_OBJ_ENTRY));
    }
 
/*-h- WORD WCM_DATA::image_write(WORD &adr, WORD mux_offset, STRM &image, WORD side, STS & sts)
 *
 *  WORD  & adr     - adr to write before the wcm data
 *  STRM  & image   - image file to write into
 *  WORD    side    - Value of either WCM_A_SIDE or WCM_B_SIDE
 *  STS   & sts     - returned status
 *
 *  Writes the wcm address and data into the image stream.  If the wcm entry is an
 *  SHD entry it will write both values wcm data.
 *  into stream file 'obj'.
 *  Returns the number of wcm entries written
 *
 */
WORD WCM_DATA::image_write(WORD &adr, WORD mux_offset, STRM &image, WORD side, STS & sts )
    {
    WORD    *v_ptr;
    WORD     v_cntr;
    WORD     a_cntr = 0;
    WORD     wcm_data;
    WORD     adr_sum;

    wca = adr;
    adr_sum = adr + mux_offset;
    image.write (&adr_sum, sizeof(WORD), sts);
    CHECK_LW_STS;
    a_cntr++;
    adr++;
    adr_sum++;

    v_ptr = value + side;
    v_cntr = (num/sizeof(WORD))/2;      // v_cntr is number of WORDS per side

    while (v_cntr--)
        {
        wcm_data = *v_ptr & 0x0FFF;             // Mask off Teach & SHD bits
        image.write(&wcm_data, sizeof(WORD) , sts);    // write out wcm data
        v_ptr += 2;                     // Skip the other side
        CHECK_LW_STS;
        }
    if (shd())
        {
        image.write (&adr_sum, sizeof(WORD), sts);
        CHECK_LW_STS;
        adr_sum++;
        adr++;
        a_cntr++;

        v_ptr = value + side;
        v_cntr = (num/sizeof(WORD))/2;      // v_cntr is number of WORDS per side
        while (v_cntr--)
            {
            wcm_data = *v_ptr;
            if (wcm_data & SHD_ENABLED)
                wcm_data = (wcm_data & ~SOURCE_MASK) | DATA_LSSD;

            wcm_data &= 0x0FFF;             // Mask off Teach & SHD bits
            image.write(&wcm_data, sizeof(WORD) , sts);    // write out wcm data
            v_ptr += 2;                     // Skip the other side
            CHECK_LW_STS;
            }
        }
    return (a_cntr);
    }

/*-h-   VOID WCM_DATA::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      dumps the record to the specified strm 
 */ 
 
VOID WCM_DATA::dump (STRM &strm) 
{ 
    INT     i;

    strm.printf ("WCM index                 = %d\n", wcm_index); 
    strm.printf ("WCA                       = %d\n", wca); 
    strm.printf ("Use count                 = %d\n", use_cnt); 
    strm.printf ("shd_use_cnt               = %d\n", shd_use_cnt); 
    strm.printf ("WCM hardware sz (bytes)   = %d\n", num); 
    strm.printf ("Hardware Values           = ");
    for (i = 0; i < num/2; i++)  
        { 
        if ((i != 0) && ((i % 5) == 0))
            strm.printf ("\n                            "); 
        strm.printf ("%04X ", value[i]); 
        } 
    strm.printf ("\n"); 
} 
 
/*-h-   VOID WCM_DATA::read_data_a (STRM &strm, WORD size, STS &sts = sts_die) 
 * 
 *      STRM        &strm       - strm to read from.  Should be positioned 
 *                                at the beginning of the hardware data
 *      WORD        size        - size of all of the hardware data for the 
 *                                WCM (both A and B sides) in bytes 
 *      STS         &sts        - returned status 
 * 
 *      allocates size bytes of data for the hardware information and reads 
 *      the A side of the information from the specified strm. 
 */ 
 
VOID WCM_DATA::read_data_a (STRM &strm, WORD size, STS &sts) 
{ 
    INT     i;
    WORD    *v;

    num = size; 
    value = new WORD [size/sizeof(WORD)]; 
    
    for (v = value, i = size / (2 * sizeof (WORD)); --i >= 0; v += 2) 
        {
        strm.read (*v, sts, YES);
        if (!sts.ok()) return; 
        }
} 

/*-h-   VOID WCM_DATA::read_data_b (STRM &strm, STS &sts = sts_die) 
 * 
 *      STRM        &strm       - strm to read from.  Should be positioned 
 *                                at the beginning of the hardware data
 *      STS         &sts        - returned status 
 * 
 *      reads in the hardware information for the B side of the WCM.  
 *      read_data_a() must have been already called for this entry. 
 */ 
 
VOID WCM_DATA::read_data_b (STRM &strm, STS &sts) 
{ 
    INT     i;
    WORD    *v;

    for (v = value + 1, i = num / (2 * sizeof (WORD)); --i >= 0; v += 2) 
        { 
        strm.read (*v, sts, YES); 
        if (!sts.ok()) return; 
        }
} 
 
/*-h-   VOID WCM::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      dumps the WCM table to the specified strm.  Also performs some minor 
 *      consistency checking
 */ 
 
VOID WCM::dump (STRM &strm) 
{ 
    WCM_DATA_ENTRY  *entry; 
    INDENT_STRM     iout (&strm);
 
  //print out table info 
    strm.printf ("Modified              = %s\n", modified ? "YES" : "NO"); 
    strm.printf ("Number WCA entries    = %d\n", num_wca_entries);
    strm.printf ("Number SHD entries    = %d\n\n", num_shd_entries);

  //print out each item in the hash table
    iout.push_indent();
    for (entry = hash.iterate(); entry; entry = hash.next()) 
        { 
        entry->wcm_data->dump (iout); 
        if (tbl[entry->wcm_data->wcm_index] != entry->wcm_data) 
            iout.printf ("Warning: previous entry not found in WCM table\n"); 
        } 
 
  //print out the distribution 
    hash.dump_dist (iout, NO); 
 
  //print out the new entries 
    strm.printf ("\nNew Entries in WCM (since last load)\n"); 
    for (INT i = 0; i < new_list.len(); i++) 
        new_list[i]->dump (iout);
} 
 
/*-h-   VOID WCM::modified_cnts (INT &new_wcm, INT &new_shd) 
 * 
 *      INT     &new_wcm        - total number of new entries to be loaded 
 *                                (includes both shd and non-shd entries)  
 *                                Note that many of these new entries may be 
 *                                replacing existing entries
 *      INT     &new_shd        - number of the new entries that are shd.  This 
 *                                includes both brand new entries and entries 
 *                                that have changed from non-shd to shd 
 * 
 *      modified_cnts returns the number of new wcm entries.  This includes both 
 *      the total number of new entries (new_wcm) and the number of shd  
 *      entries (new_shd).  These numbers are used by the tester to determine 
 *      the maximum number of new entries it has to allocate in order to reload 
 *      the pattern. 
 */ 
 
VOID WCM::modified_cnts (INT &new_wcm, INT &new_shd) 
{ 
    INT     i;

    new_wcm = (INT) new_list.len(); 
    new_shd = 0;
 
    for (i = 0; i < new_wcm; i++) 
        if (new_list[i]->shd()) 
            new_shd++; 
 
} 
 
/*-h-   VOID WCM::incr_load_wcm (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to write to 
 *      STS         &sts        - returned status 
 * 
 *      incr_load_wcm() writes the incremental wcm changes to the specified 
 *      strm.  This consists of the wcm header information (WCM_HEAD)
 *      followed by n entries for the A side followed by n entries for the B  
 *      side, where n is WCM_HEAD.num_entries.  WCM_HEAD.num_shd_wcm is  
 *      calculated by counting the number of shd entries in the new list.
 * 
 *      If there is no new information, nothing is written out.
 * 
 *      The caller is responsible for calling clear_mod after also loading acm. 
 *      Since acm is loaded from the same table, the modified list cannot be 
 *      cleared until both are loaded.
 */ 
 
VOID WCM::incr_load_wcm (STRM &strm, STS &sts) 
{ 
    WCM_HEAD        head;
    INT             len;
    WCM_DATA        *wcm;
    INT             i;
 
  //do nothing if there is no new info 
    if (!new_list.len()) 
        return;

  //fill in the header information
    head.num = new_list[0]->num; 
    head.num_entries = (WORD) new_list.len();
    head.num_shd_entries = 0;
    for (i = 0; i < head.num_entries; i++) 
        if (new_list[i]->shd_use_cnt) 
            head.num_shd_entries++;
    head.max_index = max_index(); 

  //calculate the length of the table
    len = head.num_entries * (sizeof (WCM_OBJ_ENTRY) + (head.num / 2)); 
    len = (len * 2) + sizeof (WCM_HEAD);

  //write the record header
    REC_HEADER_CXX  rec_hdr (WCM_ITBL_TYPE_REC, len); 
    rec_hdr.write (strm, sts); 
    if (!sts.ok()) return;    

  //write the header information 
    strm.write (&head, sizeof (WCM_HEAD), sts); 
    if (!sts.ok()) return; 
 
  //write all of the A side data
    for (i = 0; i < head.num_entries; i++) 
        { 
      //write out the A side data
        wcm = new_list[i];
        wcm->object_file_entry (strm, WCM_A_SIDE, sts); 
        if (!sts.ok()) return; 
        
      //set the shd flag 
        wcm->set_shd();
        } 
 
  //write all of the B side data 
    for (i = 0; i < head.num_entries; i++) 
        { 
        new_list[i]->object_file_entry (strm, WCM_B_SIDE, sts); 
        if (!sts.ok()) return; 
        } 
 
} 
 
/*-h-   VOID WCM_DATA::write_acm_rec (PM_HEADER *pm_header, STRM &strm, STS &sts) 
 * 
 *      PM_HEADER   *pm_header      - pattern header of this pattern
 *      STRM        &strm           - strm to write to 
 *      STS         &sts            - returned status
 *  
 *      Writes out the ACM data corresponds to this WCM.  The acm data consists 
 *      of the teach, learn and tloop values that are stored (in the editor) 
 *      as part of the WCM.  The acm values are constant over each formatter 
 *      board (4 channels); ie, if one of the channels on a board is teaching, 
 *      all of the channels are teaching. 
 * 
 *      One word of acm data is transferred for each board involved in the 
 *      pattern.  The data is sent out in the order of the formatter_boards list 
 *      in the pattern header. 
 * 
 *      The TLOOP and TEACH bits are active low (both in the wcm and in the 
 *      hardware. The LEARN bit is active high
 */ 
 
VOID WCM_DATA::write_acm_rec (PM_HEADER *pm_header, STRM &strm, STS &sts) 
{ 
    INT     board;
    WORD    teach, learn, tloop; 
    INT     pin; 
    INT     i;
    INT     xlate[NO_DIG_PINS+1];   // translates from pin number to offset 
                                    // within the wcm data 
                                    // in the stream of acm info we are writing
    WORD    acm[NO_DIG_PINS/4];     // ACM information for each board in the 
                                    // pattern
    WORD    *acm_p;

  //write out the index of this acm
    strm.write (wcm_index, sts); 
    if (!sts.ok()) return; 

  //build the table that translates from pin number to position in the wcm*/ 
    for (i = 0; i < NO_DIG_PINS+1; i++) 
        xlate[i] = -1;
    for (i = 1; i <= pm_header->wcm_pins[0]; i++) 
        xlate[pm_header->data_pins[i]] = i - 1;

  //initialize the position in the acm 
    acm_p = acm;

    if (debug_acm) 
        printf ("Acm (%d boards, %d pins)\n", pm_header->formatter_boards[0], 
                pm_header->data_pins[0]);

  //process each formatter board in the pattern
    for (i = 1; i <= pm_header->formatter_boards[0]; i++) 
        { 
      //determine what board we are working on.  The formatter boards list
      //contains the master channel number of each board rather than the
      //board number. so we change it here.
        board = pm_header->formatter_boards[i] >> 2;        

      //initialize the three elements of acm (teach, learn and tloop) 
        teach = 0; 
        learn = 0; 
        tloop = 0; 
 
        if (debug_acm) 
            printf ("board %2d: ", board);

      //loop through each pin in the board 
        for (pin = (board * 4) + 1; pin <= (board * 4) + 4; pin++) 
            { 
            if (xlate[pin] != -1) 
                { 
                WORD    wcm_a = value[xlate[pin]*2]; 
                WORD    wcm_b = value[(xlate[pin]*2)+1];

                if (debug_acm) 
                    printf ("%3d/%X/%X ", pin, wcm_a >> 12, wcm_b >> 12);

              //if either a or b is learning, the whole board is learning
                if ((wcm_a & LEARN) || (wcm_b & LEARN))
                    learn = LEARN; 
            
              //if either a or b is teaching, the whole board is teaching 
                if (!(wcm_a & TEACH) | !(wcm_b & TEACH)) 
                    teach = TEACH;

              //if either a or b is tloop, the whole board is tloop
                if (!(wcm_a & TLOOP) | !(wcm_b & TLOOP)) 
                    tloop = TLOOP;
                }
            else if (debug_acm) 
                printf ("%3d/-/- ", pin);            
            } 
 
      //fill in this boards information 
        *acm_p = TEACH_DEFAULT; 
        *acm_p |= learn;                  // active high
        *acm_p ^= (teach | tloop);        // active low
        *acm_p >>= 12;
 
        if (debug_acm) 
            printf ("  : %04X\n", *acm_p);
        acm_p++;
        }

  //send the data
    strm.write (acm, pm_header->formatter_boards[0] * sizeof (WORD), sts);
} 
 
/*-h-   VOID WCM::incr_load_acm (PM_HEADER *pm_header, STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to write to 
 *      STS         &sts        - returned status 
 * 
 *      incr_load_acm() writes the incremental acm changes to the specified 
 *      strm.  This consists of the acm header information (ACM_HEAD)
 *      followed by head.num_entries  entries of acm.  Each acm entry 
 *      consists of the WCM index (word) followed by the acm values.  There 
 *      is one word of data for each ACM board (head.num_boards)
 * 
 *      As with incr_load_wcm, the number of shd entries is not filled in.
 *
 *      If there is no new information, nothing is written out.
 */ 
 
VOID WCM::incr_load_acm (PM_HEADER *pm_header, STRM &strm, STS &sts) 
{ 
    ACM_HEAD        head;
    LCOUNT          len;
    INT             i;
 
  //do nothing if there is no new info 
    if (!new_list.len()) 
        return;

  //fill in the header information
    head.num_boards = pm_header->formatter_boards[0]; 
    head.num_entries = new_list.len(); 
    head.num_shd_entries = 0; 

  //calculate the length of the table
    len = sizeof (WORD) + (head.num_boards * sizeof (WORD)); // size of one entry 
    len = len * head.num_entries + sizeof (ACM_HEAD);

  //write the record header
    REC_HEADER_CXX  rec_hdr (ACM_ITBL_TYPE_REC, len); 
    rec_hdr.write (strm, sts); 
    if (!sts.ok()) return;    

  //write the header information 
    strm.write (&head, sizeof (ACM_HEAD), sts); 
    if (!sts.ok()) return; 
 
  //write all of the data 
    for (i = 0; i < (int)head.num_entries; i++) 
        {
        new_list[i]->write_acm_rec (pm_header, strm, sts); 
        if (!sts.ok()) return; 
        }
} 
