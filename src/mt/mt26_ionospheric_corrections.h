#pragma once
#include "../../lib/helper.h"

// MT26 - Ionospheric Delay Corrections
// Contains ionospheric delay corrections and their accuracy (GIVEI) at geographically defined IGPs

int mt26_build(decodedSBASMessage *msg);
