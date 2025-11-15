#include <iostream>
#include <cmath>
#include <cstdint>

class Vec2 {
    double x, y;
public:
    Vec2() = delete;
    Vec2(double a, double b) : x(a), y(b) {}
    double X() const { return x; }
    double Y() const { return y; }
    Vec2 operator-() const { return Vec2(-x, -y); }
    bool operator==(const Vec2& o) const {
        const double EPS = 1e-9;
        return std::abs(x - o.x) <= EPS && std::abs(y - o.y) <= EPS;
    }
    double norm() const { return std::sqrt(x * x + y * y); }
    double dot(const Vec2& o) const { return x * o.x + y * o.y; }
    friend Vec2 operator+(const Vec2& a, const Vec2& b);
    friend Vec2 operator-(const Vec2& a, const Vec2& b);
    friend Vec2 operator*(const Vec2& v, double s);
    friend Vec2 operator*(double s, const Vec2& v);
};

Vec2 operator+(const Vec2& a, const Vec2& b) { return Vec2(a.x + b.x, a.y + b.y); }
Vec2 operator-(const Vec2& a, const Vec2& b) { return Vec2(a.x - b.x, a.y - b.y); }
Vec2 operator*(const Vec2& v, double s) { return Vec2(v.x * s, v.y * s); }
Vec2 operator*(double s, const Vec2& v) { return Vec2(v.x * s, v.y * s); }

class Mat2 {
    double m[2][2];
public:
    Mat2() = delete;
    Mat2(double a, double b, double c, double d) {
        m[0][0] = a; m[0][1] = b;
        m[1][0] = c; m[1][1] = d;
    }
    Vec2 operator*(const Vec2& v) const {
        return Vec2(m[0][0] * v.X() + m[0][1] * v.Y(),
            m[1][0] * v.X() + m[1][1] * v.Y());
    }
    Vec2 col0() const { return Vec2(m[0][0], m[1][0]); }
    Vec2 col1() const { return Vec2(m[0][1], m[1][1]); }
    bool isOrtho(double eps = 1e-9) const {
        Vec2 c0 = col0();
        Vec2 c1 = col1();
        return std::abs(c0.dot(c1)) <= eps &&
            std::abs(c0.norm() - 1.0) <= eps &&
            std::abs(c1.norm() - 1.0) <= eps;
    }
};

class FileSize {
    uint64_t b;
public:
    FileSize() = delete;
    FileSize(uint64_t bytes) : b(bytes) {}
    uint64_t get() const { return b; }

    FileSize operator+(const FileSize& f) const { return FileSize(b + f.get()); }
    FileSize operator-(const FileSize& f) const { return FileSize(b - f.get()); }

    bool operator>(const FileSize& f) const { return b > f.get(); }
    bool operator==(const FileSize& f) const { return b == f.get(); }

    FileSize operator*(double coef) const { return FileSize(static_cast<uint64_t>(b * coef)); }
    FileSize operator>>(int n) const { return FileSize(b >> n); }

    std::ostream& print(std::ostream& os) const { os << b << " B"; return os; }
};

class KiB {
    uint64_t kb;
public:
    KiB() = delete;
    KiB(uint64_t k) : kb(k) {}
    uint64_t get() const { return kb; }
};

// Перевантаження без friend
FileSize operator+(const FileSize& f, const KiB& k) {
    return FileSize(f.get() + (k.get() << 10));
}

std::ostream& operator<<(std::ostream& os, const FileSize& f) {
    return f.print(os);
}

int main() {
    FileSize f1(1024), f2(2048);
    FileSize f3 = f1 + f2;
    FileSize f4 = f2 - f1;
    FileSize f5 = f1 * 2.5;
    FileSize f6 = f5 >> 2;

    std::cout << "f3 = " << f3 << "\n";
    std::cout << "f4 = " << f4 << "\n";
    std::cout << "f5 = " << f5 << "\n";
    std::cout << "f6 = " << f6 << "\n";

    std::cout << "f2 > f1? " << (f2 > f1 ? "yes" : "no") << "\n";
    std::cout << "f1 == f2? " << (f1 == f2 ? "yes" : "no") << "\n";

    KiB k(10);
    FileSize f7 = f1 + k;
    std::cout << "f1 + 10 KiB = " << f7 << "\n";

    return 0;
}

const double PI = 3.14;

class Degrees;

class Angle {
    double rad;
    static double normalize(double r) {
        while (r >= PI) r -= 2 * PI;
        while (r < -PI) r += 2 * PI;
        return r;
    }
public:
    Angle() = delete;
    Angle(double r) : rad(normalize(r)) {}
    double get() const { return rad; }

    Angle operator+(const Angle& a) const { return Angle(rad + a.rad); }
    Angle operator-(const Angle& a) const { return Angle(rad - a.rad); }
    Angle operator*(int n) const { return Angle(rad * n); }

    Angle operator+() const { return Angle(rad); }
    Angle operator-() const { return Angle(-rad); }

    bool operator==(const Degrees& d) const;

    friend std::ostream& operator<<(std::ostream& os, const Angle& a);
};

class Degrees {
    double deg;
public:
    Degrees() = delete;
    Degrees(double d) : deg(d) {}
    double get() const { return deg; }
};

bool Angle::operator==(const Degrees& d) const {
    double d_rad = d.get() * PI / 180.0;
    return fabs(rad - d_rad) < 1e-9;
}

std::ostream& operator<<(std::ostream& os, const Angle& a) {
    os << a.get() * 180.0 / PI << "°";
    return os;
}

int main() {
    Angle a1(PI / 2), a2(PI);
    Angle a3 = a1 + a2;
    Angle a4 = a3 - a1;
    Angle a5 = a1 * 3;
    Angle a6 = -a1;

    std::cout << "a3 = " << a3 << "\n";
    std::cout << "a4 = " << a4 << "\n";
    std::cout << "a5 = " << a5 << "\n";
    std::cout << "a6 = " << a6 << "\n";

    Degrees d(180);
    std::cout << "a2 == 180°? " << (a2 == d ? "yes" : "no") << "\n";

    Angle a7(4 * PI); // 360° кратність
    std::cout << "a7 = " << a7 << "\n";

    return 0;
}
