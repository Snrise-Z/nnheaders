/**
 * @file math.h
 * @brief Four-float vector operations and scalar math helpers.
 */

#pragma once

#include <arm_neon.h>
#include <cmath>

#include <nn/types.h>
#include <nn/util/MathTypes.h>

namespace nn::math {

/// Returns the component-wise difference of two four-float vectors.
inline util::Float4 Sub(const util::Float4& a, const util::Float4& b) {
    util::Float4 result;
    vst1q_f32(result.v, vsubq_f32(vld1q_f32(a.v), vld1q_f32(b.v)));
    return result;
}

/// Returns the dot product of two four-float vectors; the w component is included.
inline f32 Dot(const util::Float4& a, const util::Float4& b) {
    const float32x4_t products = vmulq_f32(vld1q_f32(a.v), vld1q_f32(b.v));
    const float32x2_t sums = vadd_f32(vget_low_f32(products), vget_high_f32(products));
    return vget_lane_f32(vpadd_f32(sums, sums), 0);
}

/// Returns the length of a four-float vector.
inline f32 Length(const util::Float4& v) {
    return sqrtf(Dot(v, v));
}

/// Returns the absolute value of a float.
inline f32 Abs(f32 v) {
    return fabsf(v);
}

/// Returns the component-wise absolute value of a four-float vector.
inline util::Float4 Abs(const util::Float4& v) {
    util::Float4 result;
    for (int i = 0; i < 4; ++i)
        result.v[i] = Abs(v.v[i]);
    return result;
}

/// Returns the larger of two floats.
inline f32 Max(f32 a, f32 b) {
    return fmaxf(a, b);
}

}  // namespace nn::math
