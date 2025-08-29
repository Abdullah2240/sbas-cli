#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt63_null_message.h"

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

int mt63_build(decodedSBASMessage *msg) {
	msg->messageType = 63;
	
	printf("\n=== MT63 - Null Message ===\n");
	printf("Creating null message with zero data payload.\n");
	
	// Zero out all data bits
	zero_payload(msg);
	
	printf("MT63 null message created successfully.\n");
	
	return 1;
}
