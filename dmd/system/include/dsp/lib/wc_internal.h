#ifndef WC_INTERNAL_H
#define WC_INTERNAL_H

ERRORTYPE wc_add (WAVEFORM *in, double rconst, WAVEFORM *out);
ERRORTYPE wc_sub (WAVEFORM *in, double rconst, WAVEFORM *out);
ERRORTYPE wc_mult (WAVEFORM *in, double rconst, WAVEFORM *out);
ERRORTYPE wc_div (WAVEFORM *in, double rconst, WAVEFORM *out);
ERRORTYPE wc_clip (WAVEFORM *source, double clip, int comp, WAVEFORM *out);
ERRORTYPE wc_invert (WAVEFORM *inWfm, double rconst, WAVEFORM *outWfm);

#endif /* WC_INTERNAL_H */
