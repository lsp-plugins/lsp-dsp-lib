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

#include <lsp-plug.in/common/types.h>
#include <lsp-plug.in/dsp/dsp.h>
#include <lsp-plug.in/test-fw/ptest.h>

#define RTEST_BUF_SIZE  0x1000

namespace lsp
{
    namespace generic
    {
        void lanczos_resample_2x2(float *dst, const float *src, size_t count);
        void lanczos_resample_2x3(float *dst, const float *src, size_t count);
        void lanczos_resample_2x4(float *dst, const float *src, size_t count);
        void lanczos_resample_2x16bit(float *dst, const float *src, size_t count);
        void lanczos_resample_2x24bit(float *dst, const float *src, size_t count);
        void lanczos_resample_3x2(float *dst, const float *src, size_t count);
        void lanczos_resample_3x3(float *dst, const float *src, size_t count);
        void lanczos_resample_3x4(float *dst, const float *src, size_t count);
        void lanczos_resample_3x16bit(float *dst, const float *src, size_t count);
        void lanczos_resample_3x24bit(float *dst, const float *src, size_t count);
        void lanczos_resample_4x2(float *dst, const float *src, size_t count);
        void lanczos_resample_4x3(float *dst, const float *src, size_t count);
        void lanczos_resample_4x4(float *dst, const float *src, size_t count);
        void lanczos_resample_4x16bit(float *dst, const float *src, size_t count);
        void lanczos_resample_4x24bit(float *dst, const float *src, size_t count);
        void lanczos_resample_6x2(float *dst, const float *src, size_t count);
        void lanczos_resample_6x3(float *dst, const float *src, size_t count);
        void lanczos_resample_6x4(float *dst, const float *src, size_t count);
        void lanczos_resample_6x16bit(float *dst, const float *src, size_t count);
        void lanczos_resample_6x24bit(float *dst, const float *src, size_t count);
        void lanczos_resample_8x2(float *dst, const float *src, size_t count);
        void lanczos_resample_8x3(float *dst, const float *src, size_t count);
        void lanczos_resample_8x4(float *dst, const float *src, size_t count);
        void lanczos_resample_8x16bit(float *dst, const float *src, size_t count);
        void lanczos_resample_8x24bit(float *dst, const float *src, size_t count);
    }

    IF_ARCH_X86(
        namespace sse
        {
            void lanczos_resample_2x2(float *dst, const float *src, size_t count);
            void lanczos_resample_2x3(float *dst, const float *src, size_t count);
            void lanczos_resample_2x4(float *dst, const float *src, size_t count);
            void lanczos_resample_2x16bit(float *dst, const float *src, size_t count);
            void lanczos_resample_2x24bit(float *dst, const float *src, size_t count);
            void lanczos_resample_3x2(float *dst, const float *src, size_t count);
            void lanczos_resample_3x3(float *dst, const float *src, size_t count);
            void lanczos_resample_3x4(float *dst, const float *src, size_t count);
            void lanczos_resample_4x2(float *dst, const float *src, size_t count);
            void lanczos_resample_4x3(float *dst, const float *src, size_t count);
            void lanczos_resample_4x4(float *dst, const float *src, size_t count);
            void lanczos_resample_4x16bit(float *dst, const float *src, size_t count);
            void lanczos_resample_6x2(float *dst, const float *src, size_t count);
            void lanczos_resample_6x3(float *dst, const float *src, size_t count);
            void lanczos_resample_6x4(float *dst, const float *src, size_t count);
            void lanczos_resample_8x2(float *dst, const float *src, size_t count);
            void lanczos_resample_8x3(float *dst, const float *src, size_t count);
            void lanczos_resample_8x4(float *dst, const float *src, size_t count);
        }

        namespace avx
        {
            void lanczos_resample_2x2(float *dst, const float *src, size_t count);
            void lanczos_resample_2x3(float *dst, const float *src, size_t count);
            void lanczos_resample_2x4(float *dst, const float *src, size_t count);
            void lanczos_resample_2x16bit(float *dst, const float *src, size_t count);
            void lanczos_resample_2x16bit_fma3(float *dst, const float *src, size_t count);
            void lanczos_resample_2x24bit(float *dst, const float *src, size_t count);
            void lanczos_resample_2x24bit_fma3(float *dst, const float *src, size_t count);
            void lanczos_resample_3x2(float *dst, const float *src, size_t count);
            void lanczos_resample_3x3(float *dst, const float *src, size_t count);
            void lanczos_resample_3x4(float *dst, const float *src, size_t count);
            void lanczos_resample_4x2(float *dst, const float *src, size_t count);
            void lanczos_resample_4x3(float *dst, const float *src, size_t count);
            void lanczos_resample_4x4(float *dst, const float *src, size_t count);
            void lanczos_resample_4x16bit(float *dst, const float *src, size_t count);
            void lanczos_resample_4x16bit_fma3(float *dst, const float *src, size_t count);
            void lanczos_resample_6x2(float *dst, const float *src, size_t count);
            void lanczos_resample_6x3(float *dst, const float *src, size_t count);
            void lanczos_resample_6x4(float *dst, const float *src, size_t count);
            void lanczos_resample_8x2(float *dst, const float *src, size_t count);
            void lanczos_resample_8x3(float *dst, const float *src, size_t count);
            void lanczos_resample_8x4(float *dst, const float *src, size_t count);
        }
    )

    IF_ARCH_ARM(
        namespace neon_d32
        {
            void lanczos_resample_2x2(float *dst, const float *src, size_t count);
            void lanczos_resample_2x3(float *dst, const float *src, size_t count);
            void lanczos_resample_2x4(float *dst, const float *src, size_t count);
            void lanczos_resample_3x2(float *dst, const float *src, size_t count);
            void lanczos_resample_3x3(float *dst, const float *src, size_t count);
            void lanczos_resample_3x4(float *dst, const float *src, size_t count);
            void lanczos_resample_4x2(float *dst, const float *src, size_t count);
            void lanczos_resample_4x3(float *dst, const float *src, size_t count);
            void lanczos_resample_4x4(float *dst, const float *src, size_t count);
            void lanczos_resample_6x2(float *dst, const float *src, size_t count);
            void lanczos_resample_6x3(float *dst, const float *src, size_t count);
            void lanczos_resample_6x4(float *dst, const float *src, size_t count);
            void lanczos_resample_8x2(float *dst, const float *src, size_t count);
            void lanczos_resample_8x3(float *dst, const float *src, size_t count);
            void lanczos_resample_8x4(float *dst, const float *src, size_t count);
        }
    )

    IF_ARCH_AARCH64(
        namespace asimd
        {
            void lanczos_resample_2x2(float *dst, const float *src, size_t count);
            void lanczos_resample_2x3(float *dst, const float *src, size_t count);
            void lanczos_resample_2x4(float *dst, const float *src, size_t count);
            void lanczos_resample_3x2(float *dst, const float *src, size_t count);
            void lanczos_resample_3x3(float *dst, const float *src, size_t count);
            void lanczos_resample_3x4(float *dst, const float *src, size_t count);
            void lanczos_resample_4x2(float *dst, const float *src, size_t count);
            void lanczos_resample_4x3(float *dst, const float *src, size_t count);
            void lanczos_resample_4x4(float *dst, const float *src, size_t count);
            void lanczos_resample_6x2(float *dst, const float *src, size_t count);
            void lanczos_resample_6x3(float *dst, const float *src, size_t count);
            void lanczos_resample_6x4(float *dst, const float *src, size_t count);
            void lanczos_resample_8x2(float *dst, const float *src, size_t count);
            void lanczos_resample_8x3(float *dst, const float *src, size_t count);
            void lanczos_resample_8x4(float *dst, const float *src, size_t count);
        }
    )
}

//-----------------------------------------------------------------------------
// Performance test for lanczos resampling
PTEST_BEGIN("dsp.resampling", oversampling, 5, 1000)

    void call(float *out, const float *in, size_t count, size_t times, const char *text, dsp::resampling_function_t func)
    {
        if (!PTEST_SUPPORTED(func))
            return;

        printf("Testing %s oversampling for %d -> %d samples ...\n", text, int(count), int(count * times));
        size_t zeros = count*times + LSP_DSP_RESAMPLING_RSV_SAMPLES;

        PTEST_LOOP(text,
            dsp::fill_zero(out, zeros);
            func(out, in, count);
        );
    }

    PTEST_MAIN
    {
        float *out          = new float[RTEST_BUF_SIZE*8 + LSP_DSP_RESAMPLING_RSV_SAMPLES];
        float *in           = new float[RTEST_BUF_SIZE];

        // Prepare data
        for (size_t i=0; i<RTEST_BUF_SIZE; ++i)
            in[i]               = (i % 1) ? 1.0f : -1.0f;
        dsp::fill_zero(out, RTEST_BUF_SIZE * 8 + LSP_DSP_RESAMPLING_RSV_SAMPLES);

        #define CALL(func, n) \
            call(out, in, RTEST_BUF_SIZE, n, #func, func)

        // Do tests
//        CALL(generic::lanczos_resample_2x2, 2);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_2x2, 2));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_2x2, 2));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_2x2, 2));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_2x2, 2));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_2x3, 2);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_2x3, 2));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_2x3, 2));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_2x3, 2));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_2x3, 2));
//        PTEST_SEPARATOR;
//
        CALL(generic::lanczos_resample_2x4, 2);
        IF_ARCH_X86(CALL(sse::lanczos_resample_2x4, 2));
        IF_ARCH_X86(CALL(avx::lanczos_resample_2x4, 2));
        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_2x4, 2));
        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_2x4, 2));
        PTEST_SEPARATOR;

        CALL(generic::lanczos_resample_2x16bit, 2);
        IF_ARCH_X86(CALL(sse::lanczos_resample_2x16bit, 2));
        IF_ARCH_X86(CALL(avx::lanczos_resample_2x16bit, 2));
        IF_ARCH_X86(CALL(avx::lanczos_resample_2x16bit_fma3, 2));
        PTEST_SEPARATOR;

        CALL(generic::lanczos_resample_2x24bit, 2);
        IF_ARCH_X86(CALL(sse::lanczos_resample_2x24bit, 2));
        IF_ARCH_X86(CALL(avx::lanczos_resample_2x24bit, 2));
        IF_ARCH_X86(CALL(avx::lanczos_resample_2x24bit_fma3, 2));
        PTEST_SEPARATOR;

//        CALL(generic::lanczos_resample_3x2, 3);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_3x2, 3));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_3x2, 3));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_3x2, 3));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_3x2, 3));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_3x3, 3);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_3x3, 3));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_3x3, 3));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_3x3, 3));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_3x3, 3));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_3x4, 3);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_3x4, 3));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_3x4, 3));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_3x4, 3));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_3x4, 3));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_3x16bit, 3);
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_3x24bit, 3);
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_4x2, 4);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_4x2, 4));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_4x2, 4));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_4x2, 4));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_4x2, 4));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_4x3, 4);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_4x3, 4));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_4x3, 4));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_4x3, 4));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_4x3, 4));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_4x4, 4);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_4x4, 4));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_4x4, 4));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_4x4, 4));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_4x4, 4));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_4x16bit, 4);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_4x16bit, 4));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_4x16bit, 4));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_4x16bit_fma3, 4));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_4x24bit, 4);
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_6x2, 6);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_6x2, 6));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_6x2, 6));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_6x2, 6));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_6x2, 6));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_6x3, 6);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_6x3, 6));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_6x3, 6));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_6x3, 6));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_6x3, 6));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_6x4, 6);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_6x4, 6));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_6x4, 6));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_6x4, 6));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_6x4, 6));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_6x16bit, 4);
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_6x24bit, 4);
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_8x2, 8);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_8x2, 8));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_8x2, 8));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_8x2, 8));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_8x2, 8));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_8x3, 8);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_8x3, 8));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_8x3, 8));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_8x3, 8));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_8x3, 8));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_8x4, 8);
//        IF_ARCH_X86(CALL(sse::lanczos_resample_8x4, 8));
//        IF_ARCH_X86(CALL(avx::lanczos_resample_8x4, 8));
//        IF_ARCH_ARM(CALL(neon_d32::lanczos_resample_8x4, 8));
//        IF_ARCH_AARCH64(CALL(asimd::lanczos_resample_8x4, 8));
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_8x16bit, 4);
//        PTEST_SEPARATOR;
//
//        CALL(generic::lanczos_resample_8x24bit, 4);
//        PTEST_SEPARATOR;

        delete [] out;
        delete [] in;
    }

PTEST_END


