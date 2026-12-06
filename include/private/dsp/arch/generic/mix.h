/*
 * Copyright (C) 2026 Linux Studio Plugins Project <https://lsp-plug.in/>
 *           (C) 2026 Vladimir Sadovnikov <sadko4u@gmail.com>
 *
 * This file is part of lsp-dsp-lib
 * Created on: 31 мар. 2020 г.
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

#ifndef PRIVATE_DSP_ARCH_GENERIC_MIX_H_
#define PRIVATE_DSP_ARCH_GENERIC_MIX_H_

#ifndef PRIVATE_DSP_ARCH_GENERIC_IMPL
    #error "This header should not be included directly"
#endif /* PRIVATE_DSP_ARCH_GENERIC_IMPL */

namespace lsp
{
    namespace generic
    {
        void mix2(float *dst, const float *src, float k1, float k2, size_t count)
        {
            while (count--)
            {
                *dst = *(dst) * k1 + *(src++) * k2;
                dst     ++;
            }
        }

        void mix_copy2(float *dst, const float *src1, const float *src2, float k1, float k2, size_t count)
        {
            while (count--)
                *(dst++) = *(src1++) * k1 + *(src2++) * k2;
        }

        void mix_add2(float *dst, const float *src1, const float *src2, float k1, float k2, size_t count)
        {
            while (count--)
                *(dst++) += *(src1++) * k1 + *(src2++) * k2;
        }

        void mix3(float *dst, const float *src1, const float *src2, float k1, float k2, float k3, size_t count)
        {
            while (count--)
            {
                *dst = *(dst) * k1 + *(src1++) * k2 + *(src2++) * k3;
                dst     ++;
            }
        }

        void mix_copy3(float *dst, const float *src1, const float *src2, const float *src3, float k1, float k2, float k3, size_t count)
        {
            while (count--)
                *(dst++) = *(src1++) * k1 + *(src2++) * k2 + *(src3++) * k3;
        }

        void mix_add3(float *dst, const float *src1, const float *src2, const float *src3, float k1, float k2, float k3, size_t count)
        {
            while (count--)
                *(dst++) += *(src1++) * k1 + *(src2++) * k2 + *(src3++) * k3;
        }

        void mix4(float *dst, const float *src1, const float *src2, const float *src3, float k1, float k2, float k3, float k4, size_t count)
        {
            while (count--)
            {
                *dst = *(dst) * k1 + *(src1++) * k2 + *(src2++) * k3 + *(src3++) * k4;
                dst     ++;
            }
        }

        void mix_copy4(float *dst, const float *src1, const float *src2, const float *src3, const float *src4, float k1, float k2, float k3, float k4, size_t count)
        {
            while (count--)
                *(dst++) = *(src1++) * k1 + *(src2++) * k2 + *(src3++) * k3 + *(src4++) * k4;
        }

        void mix_add4(float *dst, const float *src1, const float *src2, const float *src3, const float *src4, float k1, float k2, float k3, float k4, size_t count)
        {
            while (count--)
                *(dst++) += *(src1++) * k1 + *(src2++) * k2 + *(src3++) * k3 + *(src4++) * k4;
        }

        void mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples)
        {
            // For inputs less than 5 it is better to call specific functions
            switch (inputs)
            {
                case 4:
                    dsp::mix_copy4(dst,
                        v[0], v[1], v[2], v[3],
                        k[0], k[1], k[2], k[3],
                        samples);
                    return;
                case 3:
                    dsp::mix_copy3(dst,
                        v[0], v[1], v[2],
                        k[0], k[1], k[2],
                        samples);
                    return;
                case 2:
                    dsp::mix_copy2(dst,
                        v[0], v[1],
                        k[0], k[1],
                        samples);
                    return;
                case 1:
                    dsp::mul_k3(dst, v[0], k[0], samples);
                    return;
                case 0:
                    dsp::fill(dst, 0.0f, samples);
                    return;
                default:
                    break;
            }

            for (size_t i=0; i<samples; ++i)
            {
                float mix   = v[0][i]*k[0];
                for (size_t j=1; j<inputs; ++j)
                    mix        += v[j][i] * k[j];

                dst[i]      = mix;
            }
        }

        void mix_addn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples)
        {
            // For inputs less than 5 it is better to call specific functions
            switch (inputs)
            {
                case 4:
                    dsp::mix_add4(dst,
                        v[0], v[1], v[2], v[3],
                        k[0], k[1], k[2], k[3],
                        samples);
                    return;
                case 3:
                    dsp::mix_add3(dst,
                        v[0], v[1], v[2],
                        k[0], k[1], k[2],
                        samples);
                    return;
                case 2:
                    dsp::mix_add2(dst,
                        v[0], v[1],
                        k[0], k[1],
                        samples);
                    return;
                case 1:
                    dsp::fmadd_k3(dst, v[0], k[0], samples);
                    return;
                case 0:
                    return;
                default:
                    break;
            }

            for (size_t i=0; i<samples; ++i)
            {
                float mix   = v[0][i]*k[0];
                for (size_t j=1; j<inputs; ++j)
                    mix        += v[j][i] * k[j];

                dst[i]     += mix;
            }
        }

    } /* namespace generic */
} /* namespace lsp */

#endif /* PRIVATE_DSP_ARCH_GENERIC_MIX_H_ */
