#ifndef HELPER_H
#define HELPER_H

#include <stddef.h>
#include <stdint.h>


typedef struct {
    uint8_t preamble;
    uint8_t messageType;
    uint8_t data[27];
    uint8_t parity[3];
} encodedSBASMessage;

typedef struct {
    uint8_t preamble;
    uint8_t messageType;
    uint8_t data[27];
} decodedSBASMessage;

encodedSBASMessage encodeSBASMessage(const decodedSBASMessage* msg);

extern unsigned int rtk_crc24q(const unsigned char *buff, int len);

/* Convert a 256-bit binary string (chars '0'/'1') into a 64-char hex string */
void bits_to_hex64(const char *bitString256, char outHex64[65]);

/* Build 29-byte SBAS buffer (8+6+212 bits padded) and compute CRC24Q parity */
void build_sbas_f_and_crc(const decodedSBASMessage* msg, uint8_t out_f[29], uint8_t parity[3]);

/* Compute CRC-24 by bitwise modulo-2 division on a bit-string (Python-equivalent) */
void compute_crc24_from_bits(const char *data_bits, char crc_out_bits[25]);

/* Clamp integer value to specified range */
int clamp(int val, int min, int max);

/* Pack bits into byte array at specified bit position */
void pack_bits(uint8_t *data, int *bit_pos, uint32_t value, int num_bits);

#endif