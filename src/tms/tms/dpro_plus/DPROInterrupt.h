#ifndef DPRO_INTERRUPT_H
#define DPRO_INTERRUPT_H

struct dpro_variable_st {
    unsigned long     el_value;            // same as in cpmexd_record_st
    unsigned long     bs_value;            // same as in cpmexd_record_st
    int               write_tcount;
    int               write_in_progress;
    int               read_size;           // set to be num samples read in download
    int               cur_total_samples;   // running total of samples read for histograms
    unsigned int     *data_ptr;            // points to variable data
    unsigned long     var_els;             // number of elements in variable array
};

struct dpro_download_st {
    unsigned long     site_map;
    char              address_cont;       // 0 = A side, 2 = B side 
    char              data_cont;          // 0 = DataC0, 1 = DataC1 
    unsigned long     memory_address[2];  // offset data in capture mems
    int               download_length;    // total number of samples in capture/histogram
    dpro_variable_st *variable;           // ptr to single (I think) dpro_variable_st struct
    int               task_id;            // pid of calc task
    int               is_histogram;       // true if this capture is for a histogram
    int               histogram_complete; // true if the histogram has completed its sampling
    int               alt_bank;           // Do we expect data from alternate bank?
    int               calc_complete;      // has the calc been run for this data yet?
    int               do_hist_reset;      // we hit end cap, reset mem next time?
    };

struct cpmexd_record_st {
    int     el_value;  // CPM addr val used to identify which end_loc has occurred
    int     bs_value;  // CPM addr val used to identify which bank switch has occurred
    dpro_download_st *downloads;    // ptr to array of dpro_download_st structs
    int               table_length;
};

struct dpro_cpm_table_st {
    cpmexd_record_st *cpmexd_table;  // ptr to array of cpmexd_record_st structs
    int               table_length;
    unsigned long     current_site_map;
    int               check_sum;
};

extern dpro_cpm_table_st *dpro_cpm_table;

#endif /* DPRO_INTERRUPT_H */

