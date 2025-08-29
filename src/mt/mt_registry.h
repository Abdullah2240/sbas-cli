#pragma once
#include "helper.h"

typedef int (*mt_build_fn)(decodedSBASMessage *msg);

typedef struct {
	int mt;
	const char *name;
	mt_build_fn build;
} mt_builder_t;

const mt_builder_t* find_mt_builder(int mt);
