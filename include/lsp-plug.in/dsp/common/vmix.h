/*
 * Copyright (C) 2026 Linux Studio Plugins Project <https://lsp-plug.in/>
 *           (C) 2026 Vladimir Sadovnikov <sadko4u@gmail.com>
 *
 * This file is part of lsp-dsp-lib
 * Created on: 6 дек. 2026 г.
 *
 * lsp-dsp-lib is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * any later version.
 *
 * lsp-dsp-lib is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with lsp-dsp-lib. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef LSP_PLUG_IN_DSP_COMMON_PMATH_VMIX_H_
#define LSP_PLUG_IN_DSP_COMMON_PMATH_VMIX_H_

#include <lsp-plug.in/dsp/common/types.h>

/**
 * Calculate mix of multiple buffers:
 *
 * for each i in [0..samples-1]:
 *   mix = 0;
 *   for each j in [0..inputs-1]:
 *     mix += v[j][i] * k[j][i]
 *   dst[i] = mix;
 */
LSP_DSP_LIB_SYMBOL(void, vmix, float *dst, const float * const * v, const float * const * k, size_t inputs, size_t samples);

/**
 * Calculate mix of multiple buffers and add result to destination buffer:
 *
 * for each i in [0..samples-1]:
 *   mix = 0;
 *   for each j in [0..inputs-1]:
 *     mix += v[j][i] * k[j][i]
 *   dst[i] = mix;
 */
LSP_DSP_LIB_SYMBOL(void, vmix_add, float *dst, const float * const * v, const float * const * k, size_t input, size_t samples);


#endif /* LSP_PLUG_IN_DSP_COMMON_PMATH_VMIX_H_ */
