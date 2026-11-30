enum {
	MAX_SRATE       = 96000,  /* Maximum sample rate in [Hz] */
	MAX_CHANNELS    = 2,      /* Maximum number of channels  */
	MAX_PTIME       = 60,     /* Maximum packet time in [ms] */
	AUDIO_SAMPSZ    = MAX_SRATE * MAX_CHANNELS * MAX_PTIME / 1000,
};
