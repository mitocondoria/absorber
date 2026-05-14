#pragma once

// よく使われるイージング関数の実装
#pragma once
#include <cmath>

namespace Easing {

    // Linear
    inline float Linear(float t) {
        return t;
    }

    // Quad
    inline float InQuad(float t) {
        return t * t;
    }
    inline float OutQuad(float t) {
        return t * (2.0f - t);
    }
    inline float InOutQuad(float t) {
        return (t < 0.5f) ? (2.0f * t * t) : (-1.0f + (4.0f - 2.0f * t) * t);
    }

    // Cubic
    inline float InCubic(float t) {
        return t * t * t;
    }
    inline float OutCubic(float t) {
        t -= 1.0f;
        return t * t * t + 1.0f;
    }
    inline float InOutCubic(float t) {
        return (t < 0.5f) ? (4.0f * t * t * t) : ((t - 1.0f) * (2.0f * t - 2.0f) * (2.0f * t - 2.0f) + 1.0f);
    }

    // Quart
    inline float InQuart(float t) {
        return t * t * t * t;
    }
    inline float OutQuart(float t) {
        t -= 1.0f;
        return 1.0f - t * t * t * t;
    }
    inline float InOutQuart(float t) {
        return (t < 0.5f) ? (8.0f * t * t * t * t) : (1.0f - 8.0f * (--t) * t * t * t);
    }

    // Quint
    inline float InQuint(float t) {
        return t * t * t * t * t;
    }
    inline float OutQuint(float t) {
        t -= 1.0f;
        return t * t * t * t * t + 1.0f;
    }
    inline float InOutQuint(float t) {
        return (t < 0.5f) ? (16.0f * t * t * t * t * t) : (1.0f + 16.0f * (--t) * t * t * t * t);
    }

    // Sine
    inline float InSine(float t) {
        return 1.0f - cosf((t * PI) / 2.0f);
    }
    inline float OutSine(float t) {
        return sinf((t * PI) / 2.0f);
    }
    inline float InOutSine(float t) {
        return -0.5f * (cosf(PI * t) - 1.0f);
    }

    // Expo
    inline float InExpo(float t) {
        return (t == 0.0f) ? 0.0f : powf(2.0f, 10.0f * (t - 1.0f));
    }
    inline float OutExpo(float t) {
        return (t == 1.0f) ? 1.0f : 1.0f - powf(2.0f, -10.0f * t);
    }
    inline float InOutExpo(float t) {
        if (t == 0.0f) return 0.0f;
        if (t == 1.0f) return 1.0f;
        if (t < 0.5f) return powf(2.0f, 20.0f * t - 10.0f) / 2.0f;
        return (2.0f - powf(2.0f, -20.0f * t + 10.0f)) / 2.0f;
    }

    // Circ
    inline float InCirc(float t) {
        return 1.0f - sqrtf(1.0f - t * t);
    }
    inline float OutCirc(float t) {
        t -= 1.0f;
        return sqrtf(1.0f - t * t);
    }
    inline float InOutCirc(float t) {
        return (t < 0.5f)
            ? (0.5f * (1.0f - sqrtf(1.0f - 4.0f * t * t)))
            : (0.5f * (sqrtf(1.0f - (2.0f * t - 2.0f) * (2.0f * t - 2.0f)) + 1.0f));
    }

    // Back
    inline float InBack(float t) {
        const float c1 = 1.70158f;
        const float c3 = c1 + 1.0f;
        return c3 * t * t * t - c1 * t * t;
    }
    inline float OutBack(float t) {
        const float c1 = 1.70158f;
        const float c3 = c1 + 1.0f;
        t -= 1.0f;
        return 1.0f + c3 * t * t * t + c1 * t * t;
    }
    inline float InOutBack(float t) {
        const float c1 = 1.70158f;
        const float c2 = c1 * 1.525f;
        return (t < 0.5f)
            ? (powf(2.0f * t, 2.0f) * ((c2 + 1.0f) * 2.0f * t - c2)) / 2.0f
            : (powf(2.0f * t - 2.0f, 2.0f) * ((c2 + 1.0f) * (t * 2.0f - 2.0f) + c2) + 2.0f) / 2.0f;
    }

    // Bounce
    inline float OutBounce(float t) {
        const float n1 = 7.5625f;
        const float d1 = 2.75f;
        if (t < 1.0f / d1) {
            return n1 * t * t;
        }
        else if (t < 2.0f / d1) {
            t -= 1.5f / d1;
            return n1 * t * t + 0.75f;
        }
        else if (t < 2.5f / d1) {
            t -= 2.25f / d1;
            return n1 * t * t + 0.9375f;
        }
        else {
            t -= 2.625f / d1;
            return n1 * t * t + 0.984375f;
        }
    }
    inline float InBounce(float t) {
        return 1.0f - OutBounce(1.0f - t);
    }
    inline float InOutBounce(float t) {
        return (t < 0.5f)
            ? (0.5f * (1.0f - OutBounce(1.0f - 2.0f * t)))
            : (0.5f * OutBounce(2.0f * t - 1.0f) + 0.5f);
    }

    // Elastic
    inline float InElastic(float t) {
        if (t == 0.0f) return 0.0f;
        if (t == 1.0f) return 1.0f;
        return -powf(2.0f, 10.0f * t - 10.0f) * sinf((t * 10.0f - 10.75f) * (2.0f * PI / 3.0f));
    }
    inline float OutElastic(float t) {
        if (t == 0.0f) return 0.0f;
        if (t == 1.0f) return 1.0f;
        return powf(2.0f, -10.0f * t) * sinf((t * 10.0f - 0.75f) * (2.0f * PI / 3.0f)) + 1.0f;
    }
    inline float InOutElastic(float t) {
        if (t == 0.0f) return 0.0f;
        if (t == 1.0f) return 1.0f;
        if (t < 0.5f) {
            return -(powf(2.0f, 20.0f * t - 10.0f) * sinf((20.0f * t - 11.125f) * (2.0f * PI / 4.5f))) / 2.0f;
        }
        return (powf(2.0f, -20.0f * t + 10.0f) * sinf((20.0f * t - 11.125f) * (2.0f * PI / 4.5f))) / 2.0f + 1.0f;
    }

} // namespace Easing