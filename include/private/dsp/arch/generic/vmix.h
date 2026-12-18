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

#ifndef PRIVATE_DSP_ARCH_GENERIC_VMIX_H_
#define PRIVATE_DSP_ARCH_GENERIC_VMIX_H_

#ifndef PRIVATE_DSP_ARCH_GENERIC_IMPL
    #error "This header should not be included directly"
#endif /* PRIVATE_DSP_ARCH_GENERIC_IMPL */

namespace lsp
{
    namespace generic
    {
        void vmix(float *dst, const float * const * v, const float * const * k, size_t inputs, size_t samples)
        {
            if (inputs < 2)
            {
                if (inputs > 0)
                    dsp::mul3(dst, v[0], k[0], samples);
                else // inputs == 0
                    dsp::fill(dst, 0.0f, samples);
                return;
            }

            for (size_t i=0; i<samples; ++i)
            {
                float mix   = v[0][i]*k[0][i];
                for (size_t j=1; j<inputs; ++j)
                    mix        += v[j][i] * k[j][i];

                dst[i]      = mix;
            }
        }

        void vmix_add(float *dst, const float * const * v, const float * const * k, size_t inputs, size_t samples)
        {
            if (inputs < 2)
            {
                if (inputs > 0)
                    dsp::fmadd3(dst, v[0], k[0], samples);
                return;
            }

            for (size_t i=0; i<samples; ++i)
            {
                float mix   = v[0][i]*k[0][i];
                for (size_t j=1; j<inputs; ++j)
                    mix        += v[j][i] * k[j][i];

                dst[i]     += mix;
            }
        }

    } /* namespace generic */
} /* namespace lsp */


#endif /* PRIVATE_DSP_ARCH_GENERIC_VMIX_H_ */
