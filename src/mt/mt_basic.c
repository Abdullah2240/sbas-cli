#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt_basic.h"

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

// MT2-5: Implemented in mt2_mt3_mt4_mt5_fast_corrections.c
// MT6: Implemented in mt6_integrity_info.c  
// MT7: Implemented in mt7_degradation_factors.c
// MT9: Implemented in mt9_geo_ephemeris.c
// MT12: Implemented in mt12_network_time.c
// MT17: Implemented in mt17_geo_almanac.c
// MT24: Implemented in mt24_mixed_corrections.c
// MT25: Implemented in mt25_longterm_corrections.c
// MT26: Implemented in mt26_ionospheric_corrections.c
// MT28: Implemented in mt28_covariance_matrix.c
// MT63: Implemented in mt63_null_message.c

// MT10 and MT27: Implemented in mt9_mt10_mt12_mt24_mt26_mt27_mt28_misc.c
