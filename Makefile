CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic -Ilib -Isrc -Isrc/mt

SRC_DIR = src
LIB_DIR = lib
OBJ_DIR = obj
BIN_DIR = bin

TARGET = $(BIN_DIR)/sbas_cli.exe

# Generate object file names from source files
MT_OBJS = $(OBJ_DIR)/src/mt/mt_registry.o \
          $(OBJ_DIR)/src/mt/mt1.o \
          $(OBJ_DIR)/src/mt/mt_basic.o \
          $(OBJ_DIR)/src/mt/mt2_mt3_mt4_mt5_fast_corrections.o \
          $(OBJ_DIR)/src/mt/mt6_integrity_info.o \
          $(OBJ_DIR)/src/mt/mt7_degradation_factors.o \
          $(OBJ_DIR)/src/mt/mt9_geo_ephemeris.o \
          $(OBJ_DIR)/src/mt/mt10_degradation_params.o \
          $(OBJ_DIR)/src/mt/mt12_network_time.o \
          $(OBJ_DIR)/src/mt/mt17_geo_almanac.o \
          $(OBJ_DIR)/src/mt/mt18_igp_mask.o \
          $(OBJ_DIR)/src/mt/mt24_mixed_corrections.o \
          $(OBJ_DIR)/src/mt/mt25_longterm_corrections.o \
          $(OBJ_DIR)/src/mt/mt26_ionospheric_corrections.o \
          $(OBJ_DIR)/src/mt/mt28_covariance_matrix.o \
          $(OBJ_DIR)/src/mt/mt63_null_message.o \
          $(OBJ_DIR)/src/mt/mt10_mt27_misc.o

ALL_OBJS = $(OBJ_DIR)/src/main.o $(MT_OBJS) $(OBJ_DIR)/lib/helper.o


.PHONY: all clean rebuild run dirs

all: dirs $(TARGET)

# Create necessary directories
dirs:
	@mkdir -p $(OBJ_DIR)/src/mt $(OBJ_DIR)/lib $(BIN_DIR)

$(TARGET): $(ALL_OBJS) | dirs
	$(CC) $(CFLAGS) $^ -o $@

$(OBJ_DIR)/src/main.o: $(SRC_DIR)/main.c $(LIB_DIR)/helper.h $(SRC_DIR)/mt/mt_registry.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt_registry.o: $(SRC_DIR)/mt/mt_registry.c $(SRC_DIR)/mt/mt_registry.h $(LIB_DIR)/helper.h $(SRC_DIR)/mt/mt_basic.h $(SRC_DIR)/mt/mt1.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt1.o: $(SRC_DIR)/mt/mt1.c $(SRC_DIR)/mt/mt1.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt_basic.o: $(SRC_DIR)/mt/mt_basic.c $(SRC_DIR)/mt/mt_basic.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt2_mt3_mt4_mt5_fast_corrections.o: $(SRC_DIR)/mt/mt2_mt3_mt4_mt5_fast_corrections.c $(SRC_DIR)/mt/mt2_mt3_mt4_mt5_fast_corrections.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt6_integrity_info.o: $(SRC_DIR)/mt/mt6_integrity_info.c $(SRC_DIR)/mt/mt6_integrity_info.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt7_degradation_factors.o: $(SRC_DIR)/mt/mt7_degradation_factors.c $(SRC_DIR)/mt/mt7_degradation_factors.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt9_geo_ephemeris.o: $(SRC_DIR)/mt/mt9_geo_ephemeris.c $(SRC_DIR)/mt/mt9_geo_ephemeris.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt12_network_time.o: $(SRC_DIR)/mt/mt12_network_time.c $(SRC_DIR)/mt/mt12_network_time.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt17_geo_almanac.o: $(SRC_DIR)/mt/mt17_geo_almanac.c $(SRC_DIR)/mt/mt17_geo_almanac.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt18_igp_mask.o: $(SRC_DIR)/mt/mt18_igp_mask.c $(SRC_DIR)/mt/mt18_igp_mask.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt24_mixed_corrections.o: $(SRC_DIR)/mt/mt24_mixed_corrections.c $(SRC_DIR)/mt/mt24_mixed_corrections.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt25_longterm_corrections.o: $(SRC_DIR)/mt/mt25_longterm_corrections.c $(SRC_DIR)/mt/mt25_longterm_corrections.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt26_ionospheric_corrections.o: $(SRC_DIR)/mt/mt26_ionospheric_corrections.c $(SRC_DIR)/mt/mt26_ionospheric_corrections.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt28_covariance_matrix.o: $(SRC_DIR)/mt/mt28_covariance_matrix.c $(SRC_DIR)/mt/mt28_covariance_matrix.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt63_null_message.o: $(SRC_DIR)/mt/mt63_null_message.c $(SRC_DIR)/mt/mt63_null_message.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt10_degradation_params.o: $(SRC_DIR)/mt/mt10_degradation_params.c $(SRC_DIR)/mt/mt10_degradation_params.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/src/mt/mt10_mt27_misc.o: $(SRC_DIR)/mt/mt10_mt27_misc.c $(SRC_DIR)/mt/mt10_mt27_misc.h $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/lib/helper.o: $(LIB_DIR)/helper.c $(LIB_DIR)/helper.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	cmd /C "if exist \"$(OBJ_DIR)\" rmdir /S /Q \"$(OBJ_DIR)\" & if exist \"$(BIN_DIR)\" rmdir /S /Q \"$(BIN_DIR)\""

rebuild: clean all

run: all
	$(TARGET)
