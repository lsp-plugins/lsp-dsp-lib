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

#include <lsp-plug.in/common/alloc.h>
#include <lsp-plug.in/common/types.h>
#include <lsp-plug.in/test-fw/ptest.h>
#include <lsp-plug.in/test-fw/FloatBuffer.h>
#include <lsp-plug.in/dsp/dsp.h>

#define MIN_RANK    6
#define MAX_RANK    12

namespace lsp
{
    namespace
    {
        void naive_mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples)
        {
            for (size_t i=0; i<samples; ++i)
            {
                float mix   = v[0][i]*k[0];
                for (size_t j=1; j<inputs; ++j)
                    mix        += v[j][i] * k[j];

                dst[i]      = mix;
            }
        }

        void fmadd_mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples)
        {
            if (inputs == 0)
            {
                dsp::fill_zero(dst, samples);
                return;
            }

            dsp::mul_k3(dst, v[0], k[0], samples);
            for (size_t i=1; i<inputs; ++i)
                dsp::fmadd_k3(dst, v[i], k[i], samples);
        }
    }


    namespace generic
    {
        void mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples);
    }

    IF_ARCH_X86(
        namespace sse
        {
            void mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples);
        }

        namespace avx
        {
            void mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples);
            void mix_copyn_fma3(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples);
        }

        namespace avx512
        {
            void mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples);
        }
    )

    IF_ARCH_ARM(
        namespace neon_d32
        {
            void mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples);
        }
    )

    IF_ARCH_AARCH64(
        namespace asimd
        {
            void mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples);
        }
    )

    typedef void (* mix_dstn_t)(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples);
}


PTEST_BEGIN("dsp", mix_copyn, 1, 1000)

    void call(const char *label, mix_dstn_t func, float *dst, const float * const *v, const float *k, size_t buffers, size_t count)
    {
        if (!PTEST_SUPPORTED(func))
            return;

        char buf[80];
        snprintf(buf, sizeof(buf), "%s cnt=%d bufs=%d", label, int(count), int(buffers));
        printf("Testing %s...\n", buf);

        PTEST_LOOP(buf,
            func(dst, v, k, buffers, count);
        );
    }

    PTEST_MAIN
    {
        size_t buf_size = 1 << MAX_RANK;
        uint8_t *data   = NULL;
        float *ptr      = alloc_aligned<float>(data, buf_size*9, 64);

        float *dst      = advance_ptr<float>(ptr, buf_size);
        float *src[8];

        for (size_t i=0; i < 8; ++i)
        {
            src[i]          = advance_ptr<float>(ptr, buf_size);
            randomize(src[i], buf_size, -10.0f, 10.0f);
        }

        float k[8];
        for (size_t i=0; i<8; ++i)
            k[i]            = 1.1f + 0.1f * i;

        #define CALL(func) \
            call(#func, func, dst, src, k, buffers, count);

        mark_supported(naive_mix_copyn);
        mark_supported(fmadd_mix_copyn);

        for (size_t i=MIN_RANK; i <= MAX_RANK; ++i)
        {
            size_t count = 1 << i;

            for (size_t buffers = 1; buffers <= 8; ++buffers)
            {
                CALL(naive_mix_copyn);
                CALL(fmadd_mix_copyn);
                CALL(generic::mix_copyn);
                IF_ARCH_X86(CALL(sse::mix_copyn));
                IF_ARCH_X86(CALL(avx::mix_copyn));
                IF_ARCH_X86(CALL(avx::mix_copyn_fma3));
                IF_ARCH_X86(CALL(avx512::mix_copyn));
                IF_ARCH_ARM(CALL(neon_d32::mix_copyn));
                IF_ARCH_AARCH64(CALL(asimd::mix_copyn));
                if (buffers == 8)
                    PTEST_SEPARATOR2;
                else
                    PTEST_SEPARATOR;
            }
        }

        free_aligned(data);
    }
PTEST_END;






