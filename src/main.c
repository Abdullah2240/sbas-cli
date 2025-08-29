#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "helper.h"
#include "mt/mt_registry.h"

static int read_preamble(uint8_t *out) {
	char preambleHex[8] = {0};
	printf("Enter SBAS preamble (two hex chars: 9A, 53, C6): ");
	if (scanf("%2s", preambleHex) != 1) { printf("Failed to read preamble.\n"); return 0; }
	for (char *p = preambleHex; *p; ++p) if (*p >= 'a' && *p <= 'f') *p = (char)(*p - 'a' + 'A');
	if (strcmp(preambleHex, "9A") && strcmp(preambleHex, "53") && strcmp(preambleHex, "C6")) {
		printf("Invalid preamble '%s'. Allowed: 9A, 53, C6.\n", preambleHex);
		return 0;
	}
	unsigned long preVal = strtoul(preambleHex, NULL, 16);
	*out = (uint8_t)(preVal & 0xFF);
	return 1;
}

int main(void) {
	decodedSBASMessage msg;
	memset(&msg, 0, sizeof(msg));

	if (!read_preamble(&msg.preamble)) return 1;

	int mt;
	printf("Enter message type (1-63): ");
	if (scanf("%d", &mt) != 1 || mt < 1 || mt > 63) {
		printf("Invalid message type.\n");
		return 1;
	}

	const mt_builder_t *builder = find_mt_builder(mt);
	if (!builder) {
		printf("Unsupported or unimplemented message type %d.\n", mt);
		return 1;
	}
	if (!builder->build(&msg)) return 1;

	encodedSBASMessage encoded = encodeSBASMessage(&msg);

	char bitStr[257] = {0};
	int bitPos = 0;
	for (int b = 7; b >= 0; --b) bitStr[bitPos++] = ((encoded.preamble >> b) & 1) ? '1' : '0';
	for (int b = 5; b >= 0; --b) bitStr[bitPos++] = ((encoded.messageType >> b) & 1) ? '1' : '0';
	for (int i = 0; i < 27; ++i) {
		for (int b = 7; b >= 0; --b) {
			if (bitPos >= 8 + 6 + 212) break;
			bitStr[bitPos++] = ((encoded.data[i] >> b) & 1) ? '1' : '0';
		}
		if (bitPos >= 8 + 6 + 212) break;
	}
	char crc_bits[25];
	char payload226[227];
	memcpy(payload226, bitStr, 226);
	payload226[226] = '\0';
	compute_crc24_from_bits(payload226, crc_bits);
	for (int i = 0; i < 24; ++i) bitStr[bitPos++] = crc_bits[i];
	for (int k = 0; k < 6; ++k) bitStr[bitPos++] = '0';
	bitStr[256] = '\0';

	char hex64[65];
	bits_to_hex64(bitStr, hex64);

	printf("\nEncoded SBAS Message:\n");
	printf("Preamble: %02X\n", encoded.preamble);
	printf("Message Type: %02X\n", encoded.messageType);
	printf("Data: ");
	for (int i = 0; i < 27; ++i) printf("%02X ", encoded.data[i]);
	printf("\nParity: %02X %02X %02X\n", encoded.parity[0], encoded.parity[1], encoded.parity[2]);
	printf("\nFull 256-bit frame (hex, 64 chars):\n%s\n", hex64);

	return 0;
}