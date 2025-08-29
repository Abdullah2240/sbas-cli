#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt1.h"

static int read_prns(uint8_t *out, int *count) {
	printf("Enter PRN values (1-210), separated by spaces or commas.\n");
	printf("Press Enter on an empty line to submit. Max 51 values.\n");

	int ch; do { ch = getchar(); } while (ch == '\r');
	if (ch != '\n' && ch != EOF) ungetc(ch, stdin);
	char line[1024];
	if (!fgets(line, sizeof(line), stdin)) {
		printf("Failed to read PRN list.\n");
		return 0;
	}
	int only_newline = 1;
	for (char *p = line; *p; ++p) {
		if (*p!=' ' && *p!='\t' && *p!='\r' && *p!='\n' && *p!=',') { only_newline=0; break; }
	}
	int n = 0;
	if (!only_newline) {
		const char *delims = " ,\t\r\n";
		char *tok = strtok(line, delims);
		while (tok) {
			for (char *q = tok; *q; ++q) {
				if (*q < '0' || *q > '9') {
					printf("Invalid token '%s'. Use only integers 1-210 separated by spaces/commas.\n", tok);
					return 0;
				}
			}
			long val = strtol(tok, NULL, 10);
			if (val < 1 || val > 210) {
				printf("Invalid PRN (%ld). Must be between 1 and 210.\n", val);
				return 0;
			}
			if (n >= 51) { printf("Too many PRNs. Max 51.\n"); return 0; }
			out[n++] = (uint8_t)val;
			tok = strtok(NULL, delims);
		}
	}
	*count = n;
	return 1;
}

int mt1_build(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof(msg->data));
	msg->messageType = 1;

	int iodp;
	printf("Enter IODP (0-3): ");
	if (scanf("%d", &iodp) != 1) { printf("Failed to read IODP.\n"); return 0; }
	if (iodp < 0 || iodp > 3) { printf("Invalid IODP (%d). Must be 0..3.\n", iodp); return 0; }
	iodp &= 0x03;

	uint8_t prns[51] = {0};
	int nprns = 0;
	if (!read_prns(prns, &nprns)) return 0;

	for (int i = 0; i < nprns; ++i) {
		int prnIndex = prns[i] - 1;
		if (prnIndex >= 0 && prnIndex < 210) {
			int byte_idx = prnIndex / 8;
			int bit_idx  = 7 - (prnIndex % 8);
			msg->data[byte_idx] |= (uint8_t)(1u << bit_idx);
		}
	}
	msg->data[26] = (uint8_t)((msg->data[26] & ~(0x03 << 4)) | ((iodp & 0x03) << 4));
	return 1;
}
