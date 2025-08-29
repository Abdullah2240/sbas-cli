#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt10_mt27_misc.h"

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

// Placeholder implementations for miscellaneous message types

int mt10_build(decodedSBASMessage *msg) { 
	msg->messageType = 10; 
	zero_payload(msg); 
	/* Degradation parameters - reserved/not implemented */ 
	return 1; 
}





int mt27_build(decodedSBASMessage *msg) { 
	msg->messageType = 27; 
	zero_payload(msg); 
	/* integrity (long-term) or spare */ 
	return 1; 
}

