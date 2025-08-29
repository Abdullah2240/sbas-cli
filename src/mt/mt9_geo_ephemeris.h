#pragma once
#include "../../lib/helper.h"

// MT9 - GEO Satellite Ephemeris
// Contains GEO satellite position, velocity, acceleration and clock parameters

int mt9_build(decodedSBASMessage *msg);
