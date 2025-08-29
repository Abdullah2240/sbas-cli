#pragma once
#include "../../lib/helper.h"

// MT28 - Clock-Ephemeris Covariance Matrix
// Contains covariance matrix for clock and ephemeris errors

int mt28_build(decodedSBASMessage *msg);
