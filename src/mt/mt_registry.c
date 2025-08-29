#include <stddef.h>
#include "mt_registry.h"
#include "mt_basic.h"
#include "mt1.h"
#include "mt2_mt3_mt4_mt5_fast_corrections.h"
#include "mt6_integrity_info.h"
#include "mt7_degradation_factors.h"
#include "mt9_geo_ephemeris.h"
#include "mt12_network_time.h"
#include "mt17_geo_almanac.h"
#include "mt18_igp_mask.h"
#include "mt24_mixed_corrections.h"
#include "mt25_longterm_corrections.h"
#include "mt26_ionospheric_corrections.h"
#include "mt28_covariance_matrix.h"
#include "mt63_null_message.h"
#include "mt10_degradation_params.h"
#include "mt10_mt27_misc.h"

static const mt_builder_t REGISTRY[] = {
	{ 1,  "Type 1 - PRN Mask", mt1_build },
	{ 2,  "Type 2 - Fast Corrections (block 0)", mt2_build },
	{ 3,  "Type 3 - Fast Corrections (block 1)", mt3_build },
	{ 4,  "Type 4 - Fast Corrections (block 2)", mt4_build },
	{ 5,  "Type 5 - Fast Corrections (block 3)", mt5_build },
	{ 6,  "Type 6 - Integrity Information", mt6_build },
	{ 7,  "Type 7 - Fast Corr Degradation Factor", mt7_build },
	{ 9,  "Type 9 - GEO Navigation Message", mt9_build },
	{ 10, "Type 10 - Degradation Parameters", mt10_build },
	{ 12, "Type 12 - UTC Parameters", mt12_build },
	{ 17, "Type 17 - GEO Almanac / Iono Params", mt17_build },
	{ 18, "Type 18 - IGP Mask", mt18_build },
	{ 24, "Type 24 - Mixed Fast/Long Term", mt24_build },
	{ 25, "Type 25 - Long Term Corrections", mt25_build },
	{ 26, "Type 26 - Ionospheric Delays", mt26_build },
	{ 27, "Type 27 - Integrity/Spare", mt27_build },
	{ 28, "Type 28 - Clock/Ephemeris Covariance", mt28_build },
	{ 63, "Type 63 - Null Message", mt63_build },
};

const mt_builder_t* find_mt_builder(int mt) {
	for (size_t i = 0; i < sizeof(REGISTRY)/sizeof(REGISTRY[0]); ++i) {
		if (REGISTRY[i].mt == mt) return &REGISTRY[i];
	}
	return NULL;
}
