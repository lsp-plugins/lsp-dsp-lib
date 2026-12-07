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

#include <lsp-plug.in/common/types.h>
#include <lsp-plug.in/test-fw/utest.h>
#include <lsp-plug.in/test-fw/FloatBuffer.h>
#include <lsp-plug.in/dsp/dsp.h>

namespace lsp
{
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


UTEST_BEGIN("dsp", mix_copyn)

    void call(const char *label, size_t align, mix_dstn_t func)
    {
        if (!UTEST_SUPPORTED(generic::mix_copyn))
            return;
        if (!UTEST_SUPPORTED(func))
            return;

        UTEST_FOREACH(buffers, 0, 1, 2, 3, 4, 5, 6, 7, 8)
        {
            // Initialize source pointers
            float **vsrc            = new float *[buffers];
            if (buffers > 0)
                UTEST_ASSERT(vsrc != NULL);
            lsp_finally {
                delete [] vsrc;
            };

            // Initialize mixing gains
            float *vk               = new float[buffers];
            if (buffers > 0)
                UTEST_ASSERT(vk != NULL);
            for (size_t i=0; i<buffers; ++i)
                vk[i]               = i + 2.0f;
            lsp_finally {
                delete [] vk;
            };

            UTEST_FOREACH(count, 0, 1, 3, 4, 5, 8, 16, 24, 31, 32, 33, 47, 64, 65, 127, 0x80, 0xfff)
            {
                for (size_t mask=0; mask <= ((1u << (buffers+2)) - 1); ++mask)
                {
                    printf("Testing %s for buffers=%d, count=%d, mask=0x%x\n", label, int(buffers), int(count), int(mask));

                    // Initialie buffers
                    FloatBuffer dst1(count, align, mask & 0x01);
                    FloatBuffer dst2(dst1);

                    FloatBuffer **vbuf      = new FloatBuffer *[buffers];
                    if (buffers > 0)
                        UTEST_ASSERT(vbuf != NULL);
                    for (size_t i=0; i<buffers; ++i)
                    {
                        vbuf[i]             = new FloatBuffer(count, align, mask & (1 << (i+1)));
                        UTEST_ASSERT(vbuf[i] != NULL);
                        vsrc[i]             = vbuf[i]->data();
                    }
                    lsp_finally {
                        for (size_t i=0; i<buffers; ++i)
                            delete vbuf[i];
                        delete [] vbuf;
                    };

                    // Issue computations
                    generic::mix_copyn(dst1, vsrc, vk, buffers, count);
                    func(dst2, vsrc, vk, buffers, count);

                    // validate buffers
                    for (size_t i=0; i<buffers; ++i)
                        UTEST_ASSERT_MSG(vbuf[i]->valid(), "Source buffer %d corrupted", int(i));
                    UTEST_ASSERT_MSG(dst1.valid(), "Destination buffer 1 corrupted");
                    UTEST_ASSERT_MSG(dst2.valid(), "Destination buffer 2 corrupted");

                    // Compare buffers
                    if (!dst1.equals_absolute(dst2))
                    {
                        char name[16];
                        for (size_t i=0; i<buffers; ++i)
                        {
                            snprintf(name, sizeof(name), "src%d", int(i));
                            vbuf[i]->dump(name);
                        }
                        dst1.dump("dst1");
                        dst2.dump("dst2");
                        UTEST_FAIL_MSG("Output of functions for test '%s' differs", label);
                    }
                }
            }
        }
    }

    UTEST_MAIN
    {
        #define CALL(func, align) \
            call(#func, align, func)

        // Do tests
        IF_ARCH_X86(CALL(sse::mix_copyn, 16));
        IF_ARCH_X86(CALL(avx::mix_copyn, 32));
        IF_ARCH_X86(CALL(avx::mix_copyn_fma3, 32));
        IF_ARCH_X86(CALL(avx512::mix_copyn, 64));
        IF_ARCH_ARM(CALL(neon_d32::mix_copyn, 16));
        IF_ARCH_AARCH64(CALL(asimd::mix_copyn, 16));
    }
UTEST_END;



