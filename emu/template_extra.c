/**
 * File: template_extra.c
 * Description: What this firmware uses of the template's hardware layer and
 *              EmuMD's stand-ins do not provide: commemul_getOverruns() on
 *              EmuMD's ROM3 ring, and select_poll() (SELECT is never pressed
 *              in EmuMD).
 */
#include <stdint.h>

#include "mdfw.h"

uint32_t commemul_getOverruns(void) { return mdfw_rom3_dropped(); }

void select_poll(void) {}
