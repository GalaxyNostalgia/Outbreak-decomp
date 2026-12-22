#ifndef VECINL_H
#define VECINL_H

/* The game's small inline vector helpers (known by how their operands are loaded: written out,
   the second and third additions take them the other way round). */

#include "common.h"

/* a += b */
static inline void vec_add(f32 *a, const f32 *b) {
    a[0] += b[0];
    a[1] += b[1];
    a[2] += b[2];
}

#endif
