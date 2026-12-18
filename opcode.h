#ifndef OPCODE_H
#define OPCODE_H

#include "cpu.h"

#include <stdint.h>

uint8_t runOpcode(struct i8080 *cpu);

#endif