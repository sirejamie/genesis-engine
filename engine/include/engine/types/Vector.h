#ifndef GENESIS_ENGINE_TYPES_VECTOR_H_
#define GENESIS_ENGINE_TYPES_VECTOR_H_


template <typename T>
struct Vector2 {
    T x;
    T y;

    Vector2<T> operator+(T right) const {
        return { x + right, y + right };
    }

    Vector2<T> operator-(T right) const {
        return { x - right, y - right };
    }

    Vector2<T> operator*(T right) const {
        return { x * right, y * right };
    }

    Vector2<T> operator/(T right) const { 
        return { x / right, y / right };
    }

    Vector2<T> operator+(const Vector2& right) const {
        return { x + right.x, y + right.y };
    }

    Vector2<T> operator-(const Vector2& right) const {
        return { x - right.x, y - right.y };
    }

    Vector2<T> operator*(const Vector2& right) const {
        return { x * right.x, y * right.y };
    }

    Vector2<T> operator/(const Vector2& right) const {
        return { x / right.x, y / right.y };
    }

    Vector2<T>& operator+=(const Vector2& right) {
        x += right.x;
        y += right.y;
        return *this;
    }

    Vector2<T>& operator-=(const Vector2& right) {
        x -= right.x;
        y -= right.y;
        return *this;
    }

    Vector2<T>& operator*=(const Vector2& right) {
        x *= right.x;
        y *= right.y;
        return *this;
    }

    Vector2<T>& operator/=(const Vector2& right) {
        x /= right.x;
        y /= right.y;
        return *this;
    }
};

#endif // GENESIS_ENGINE_TYPES_VECTOR_H_