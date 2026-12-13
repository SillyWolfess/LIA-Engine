#ifndef LIA_V_HPP
#define LIA_V_HPP

namespace LIA {
    struct LIAV3 {
        float x, y, z;
    };
    struct LIAV2 {
        float x, y;
    };
    struct Int2D {
        int x, y;
    };

    namespace VECTORS {
        void setZero(LIAV3& target);
        void setZero(LIAV2& target);

        void setOne(LIAV3& target);
        void setOne(LIAV2& target);

        void setAll(LIAV3& target, float);
        void setAll(LIAV2&, float);

        void copy(LIAV3& target, const LIAV3& source);
        void sum(LIAV3& target, const LIAV3& source);
        void sum(LIAV3& target, LIAV3& a, const LIAV3& b);
        void mul(LIAV3& a, LIAV3& b);
    }
}
#endif