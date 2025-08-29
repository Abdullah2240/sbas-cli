#pragma once
#include "../../lib/helper.h"

// MT63 - Null Message
// Simple null message with preamble, message type, zero data, and parity

int mt63_build(decodedSBASMessage *msg);
