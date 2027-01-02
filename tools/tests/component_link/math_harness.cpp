// Exercise the public Math interfaces using only library headers and the CRT.
#include "math/MathMatrix4D.h"
#include "math/math.h"
#include "trig.h"
#include <stdio.h>

static int failures;

static void check(bool result, const char *description)
{
    printf("%s %s\n", result ? "PASS" : "FAIL", description);
    if (!result)
        ++failures;
}

static bool nearValue(float actual, float expected)
{
    float error = actual - expected;
    return error > -0.00001f && error < 0.00001f;
}

static void coordinates()
{
    Coord3D a(3.0f, -4.0f, 9.0f);
    float length = a.Normalize2D();
    check(length == 5 && nearValue(a.x, 0.6f) && nearValue(a.y, -0.8f) && a.z == 9,
          "planar normalization preserves height");

    Coord3D x(1.0f, 0.0f, 0.0f), y(0.0f, 1.0f, 0.0f), cross;
    cross.CrossProduct(x, y);
    check(cross.x == 0 && cross.y == 0 && cross.z == 1, "right-handed cross product");
    cross.CrossProduct(y, x);
    check(cross.x == 0 && cross.y == 0 && cross.z == -1, "reversed cross product");

    ICoord3D point(-2, 3, 6);
    check(point.length() == 7, "integer vector length");
    point.zero();
    check(point.x == 0 && point.y == 0 && point.z == 0, "integer vector reset");

#ifndef MATH_SMOKE
    Coord3D v(3.0f, 4.0f, 12.0f), step(-1.0f, 2.0f, 3.0f), saved(v);
    check(v.lengthSqr() == 169 && v.length() == 13 && v.GetLength() == 13 &&
          v.GetLengthSqrd2D() == 25, "3D lengths and planar square");
    check(v * step == 41, "3D dot product");
    v += step;
    check(v.x == 2 && v.y == 6 && v.z == 15, "3D addition assignment");
    v -= step;
    check(v.equals(saved) && !v.equals(step), "3D subtraction assignment and equality");
    v.add(&step);
    v.scale(0.5f);
    check(v.x == 1 && v.y == 3 && v.z == 7.5f, "3D pointer addition and scaling");
    v.Scale(2.0f).Sub(step);
    check(v.equals(saved) && v.Add(step).z == 15, "3D chained arithmetic");
    v.Sub(saved, step);
    check(v.x == 4 && v.y == 2 && v.z == 9, "3D difference of two vectors");
    v.Sub2D(step);
    check(v.x == 5 && v.y == 0 && v.z == 9, "planar subtraction preserves height");
    check(saved.Normalize() == 13 && nearValue(saved.x, 3.0f / 13) &&
          nearValue(saved.y, 4.0f / 13) && nearValue(saved.z, 12.0f / 13),
          "3D normalization and original length");
    v.zero();
    v.normalize();
    check(v.x == 0 && v.y == 0 && v.z == 0, "zero 3D vector stays zero");
    v.Set(2.0f, -3.0f, 6.0f);
    v.normalize();
    check(nearValue(v.x, 2.0f / 7) && nearValue(v.y, -3.0f / 7) &&
          nearValue(v.z, 6.0f / 7), "3D normalization with a negative component");

    Coord2D direction(0.0f, -4.0f);
    direction.normalize();
    check(direction.x == 0 && direction.y == -1, "2D normalization");
    check(nearValue(direction.toAngle(), -1.57079633f), "signed 2D angle");
    Coord2D zero(0.0f, 0.0f);
    zero.normalize();
    check(zero.x == 0 && zero.y == 0 && zero.toAngle() == 0, "zero 2D vector");
    Coord2D diagonal(-3.0f, 4.0f);
    check(diagonal.GetLengthEstimate() == 4.75f, "2D length estimate");
    check(diagonal.Normalize() == 5 && nearValue(diagonal.x, -0.6f) &&
          nearValue(diagonal.y, 0.8f), "2D normalization returns original length");
    check(nearValue(diagonal.toAngle(), 2.21429744f), "upper left quadrant");
    diagonal.y = -diagonal.y;
    check(nearValue(diagonal.toAngle(), -2.21429744f), "lower left quadrant");
    check(Coord2D(1, 0).toAngle() == 0 && nearValue(Coord2D(-1, 0).toAngle(), 3.14159265f),
          "2D angle at both cosine endpoints");

    check(nearValue(deg2rad(180), 3.14159265f) && nearValue(rad2deg(-0.78539816f), -45),
          "degree and radian conversion");
    check(nearValue(Sin(-0.52359878f), -0.5f) && nearValue(Cos(1.04719755f), 0.5f) &&
          nearValue(Tan(0.78539816f), 1.0f), "trig functions in radians");
    check(nearValue(ASin(-0.5f), -0.52359878f) && nearValue(ACos(-0.5f), 2.0943951f),
          "inverse trig functions");
#endif
}

static void matrices()
{
    Matrix4D translation;
    Coord3D offset(5.0f, -3.0f, 1.0f), point(2.0f, 4.0f, -1.0f), out;
    translation.Set(offset);
    translation.TransformCoord(point, out);
    check(out.x == 7 && out.y == 1 && out.z == 0, "translation of a point");
    translation.RotateCoord(point, out);
    check(out.x == 2 && out.y == 4 && out.z == -1, "rotation excludes translation");

    Matrix4D scale(true);
    scale.values[0] = 2;
    scale.values[5] = -4;
    scale.values[10] = 8;
    check(scale.Determinant() == -64, "signed determinant");
    Matrix4D inverse(scale);
    check(inverse.Inverse() == -64 && inverse.values[0] == 0.5f &&
          inverse.values[5] == -0.25f && inverse.values[10] == 0.125f, "diagonal inverse");
    Matrix4D product, identity(true);
    product.Multiply(scale, inverse);
    check(product.IsExactlyEqualTo(identity), "matrix times diagonal inverse");
    scale.values[0] = 0;
    Matrix4D singular(scale);
    check(scale.Inverse() == 0 && scale.IsExactlyEqualTo(singular), "singular inverse leaves input intact");
}

static void bounds()
{
    IRegion2D box = { -1, -2, 3, 4 };
    box.expandBy(ICoord2D(-5, 6));
    check(box.x_min == -5 && box.y_min == -2 && box.x_max == 3 && box.y_max == 6,
          "region expands on opposite axes");
    box.expandBy(ICoord2D(0, 0));
    check(box.x_min == -5 && box.y_min == -2 && box.x_max == 3 && box.y_max == 6,
          "interior point preserves bounds");
    check(box.width() == 8 && box.height() == 8, "integer region dimensions");
#ifndef MATH_SMOKE
    Region2D rect(Coord2D(-1.25f, 1.5f), Coord2D(3.5f, 2.0f));
    check(rect.width() == 4.75f && rect.height() == 0.5f, "floating region dimensions");
    IRegion2D integerCopy;
    integerCopy = box;
    ICoord2D corner;
    corner.x = 7;
    corner.y = -4;
    integerCopy.expandBy(corner);
    check(integerCopy.x_min == -5 && integerCopy.y_min == -4 &&
          integerCopy.x_max == 7 && integerCopy.y_max == 6 &&
          box.x_max == 3 && box.y_min == -2, "independent integer region copy");

    Region3D volume;
    volume.x_min = -2; volume.y_min = -1; volume.z_min = -5;
    volume.x_max = 4; volume.y_max = 7; volume.z_max = 6;
    Region3D frozen(volume);
    volume.zero();
    check(frozen.width() == 6 && frozen.height() == 8 && frozen.depth() == 11 &&
          frozen.x_min == -2 && frozen.y_min == -1 && frozen.z_min == -5, "3D region copy");
    check(volume.x_min == 0 && volume.y_min == 0 && volume.z_min == 0 &&
          volume.x_max == 0 && volume.y_max == 0 && volume.z_max == 0, "3D region reset");
#endif
    RealRange range = { -4.0f, 1.0f }, other = { 0.0f, 7.0f };
    range.combine(other);
    check(range.min == -4 && range.max == 7, "range union");
}

#ifndef MATH_SMOKE
#include <float.h>

static bool xy(const Coord2DBase &v, float x, float y)
{
    return nearValue(v.x, x) && nearValue(v.y, y);
}

static bool xyz(const Coord3DBase &v, float x, float y, float z)
{
    return nearValue(v.x, x) && nearValue(v.y, y) && nearValue(v.z, z);
}

// A plain copy may become field stores even with inlining disabled.
// Use the member pointer to exercise the generated assignment operator.
template<class T>
static T &assignCoordinates(T &dest, const T &source)
{
    T &(T::*assign)(const T &) = &T::operator=;
    return (dest.*assign)(source);
}

static void planarOperations()
{
    Coord2DBase b = { 3, 4 }, base;
    Coord3DBase t = { 1, -2, 8 };
    check(&assignCoordinates(base, b) == &base && xy(base, 3, 4),
          "2D base assignment through a member pointer");
    Coord2D a(base), p(t), copy(a), v;
    check(xy(base, 3, 4) && xy(a, 3, 4) && xy(p, 1, -2) && xy(copy, 3, 4),
          "2D copy and projection constructors");
    check(xy(v = base, 3, 4) && xy(v = t, 1, -2), "2D assignment from base and projection");
    check(&assignCoordinates(v, a) == &v && xy(v, 3, 4),
          "2D assignment through a member pointer");
    check(a.IsExactlyEqualTo(copy) && !a.IsExactlyEqualTo(p), "2D exact comparison");
    check(a.GetLength() == 5 && a.length() == 5 && a.GetLengthSqrd() == 25, "2D lengths");
    check(a * p == -5 && a * t == -5, "2D dot products ignore height");
    check(xy(v += p, 4, 2) && xy(v -= p, 3, 4), "2D addition and subtraction assignment");
    check(xy(v += t, 4, 2) && xy(v -= t, 3, 4), "2D assignment with a 3D operand");
    check(xy(v *= 2, 6, 8) && xy(v /= -2, -3, -4), "2D scalar assignment");
    check(xy(v.Negate(), 3, 4) && xy(v.Scale(-2), -6, -8), "2D negation and scale");
    v.Set(3, 4);
    check(xy(v.Add(p), 4, 2) && xy(v.Sub(p), 3, 4), "2D vector arithmetic");
    check(xy(v.Add(t), 4, 2) && xy(v.Sub(t), 3, 4), "2D arithmetic with a 3D operand");
    const float quarter = 1.57079633f;
    check(xy(v.Rotate(quarter), -4, 3) && xy(v.Rotate(-1, 0), 3, 4),
          "in-place 2D rotations by angle and sine/cosine");
    check(xy(v.Rotate(a, -quarter), 4, -3) && xy(v.Rotate(a, 1, 0), -4, 3) && xy(a, 3, 4),
          "2D rotations preserve their source");
    check(xy(v.SetXAxis(), 1, 0) && xy(v.SetYAxis(), 0, 1) && xy(v.SetZero(), 0, 0),
          "2D axis and zero setters");
    check(xy(v.SetMaxVect(), FLT_MAX, FLT_MAX) && xy(v.SetMinVect(), -FLT_MAX, -FLT_MAX),
          "2D finite extrema");
}

static void spatialOperations()
{
    Coord2D p(3, 4);
    Coord2DBase b = { 2, -1 };
    Coord3DBase t = { 1, -2, 8 }, base;
    assignCoordinates(base, t);
    Coord3D a(p), v(base), u(3, 4, 12);
    check(xyz(a, 3, 4, 0) && xyz(v, 1, -2, 8) && xyz(u, 3, 4, 12),
          "3D construction from 2D, base copy and integers");
    check(xyz(v = p, 3, 4, 0) && xyz(v = b, 2, -1, 0) && xyz(v = t, 1, -2, 8) &&
          xyz(assignCoordinates(v, u), 3, 4, 12), "3D assignment overloads");
    check(v == u && !(a == u) && v.IsExactlyEqualTo(u) && !a.IsExactlyEqualTo(u),
          "3D exact comparisons include height");
    check(u.GetLength2D() == 5 && u.GetLengthSqrd() == 169 && u * p == 25,
          "3D planar length, full square and planar dot product");
    check(u.GetLengthEstimate2D() == 4.75f && u.GetLengthEstimate() == 13.1875f &&
          u.lengthEstimate() == 13.1875f, "3D length estimates");
    check(xyz(v += p, 6, 8, 12) && xyz(v -= p, 3, 4, 12), "3D assignment with 2D operand");
    check(xyz(v *= 2, 6, 8, 24) && xyz(v /= -2, -3, -4, -12) &&
          xyz(v.Negate(), 3, 4, 12), "3D scalar assignment and negation");
    check(xyz(v.Add(p), 6, 8, 12) && xyz(v.Sub(p), 3, 4, 12), "3D addition and subtraction with 2D");
    check(xyz(v.Add(t, p), 4, 2, 8) && xyz(v.Add(p, t), 4, 2, 8) &&
          xyz(v.Add(u, t), 4, 2, 20), "3D sums with mixed operands");
    check(xyz(v.Sub(t, p), -2, -6, 8) && xyz(v.Sub(p, t), 2, 6, -8),
          "3D differences with mixed operands");
    check(xyz(v.Scale(t, 2), 2, -4, 16) && xyz(v.Scale2D(0.5f), 1, -2, 16) &&
          xyz(v.Scale2D(u, 2), 6, 8, 16), "3D and planar scale into destination");
    check(xyz(v.Set2D(0, 1), 0, 1, 16) && xyz(v.Add2D(t), 1, -1, 16) &&
          xyz(v.Add2D(u, t), 4, 2, 16) && xyz(v.Sub2D(u, t), 2, 6, 16),
          "planar operations preserve destination height");
    v.set(4, 2, 20);
    v.sub(&t);
    check(xyz(v, 3, 4, 12), "3D scalar setter and pointer subtraction");
    v.set(&t);
    check(xyz(v, 1, -2, 8), "3D pointer setter");
    Coord3D::crossProduct(&a, &u, &v);
    check(xyz(v, 48, -36, 0), "3D static cross product");
    check(xyz(v.SetXAxis(), 1, 0, 0) && xyz(v.SetYAxis(), 0, 1, 0) &&
          xyz(v.SetZAxis(), 0, 0, 1) && xyz(v.SetZero(), 0, 0, 0), "3D axis and zero setters");
    check(xyz(v.SetMaxVect(), FLT_MAX, FLT_MAX, FLT_MAX) &&
          xyz(v.SetMinVect(), -FLT_MAX, -FLT_MAX, -FLT_MAX), "3D finite extrema");
}

static void matrixOperations()
{
    Matrix4D a(1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16), b;
    Coord3D out;
    check(xyz(a.GetXVector(out), 1, 5, 9) && xyz(a.GetYVector(out), 2, 6, 10) &&
          xyz(a.GetZVector(out), 3, 7, 11) && xyz(a.GetTranslationVector(out), 4, 8, 12),
          "matrix basis and translation columns");
    b.Set(1,5,9,13, 2,6,10,14, 3,7,11,15, 4,8,12,16);
    check(!b.IsExactlyEqualTo(a) && b.Transpose().IsExactlyEqualTo(a), "non-symmetric transpose");
    Matrix4D unit(true);
    check(b.SetIdentity().IsExactlyEqualTo(unit), "matrix identity reset");
    b = a;
    check((b += a).values[9] == 20 && (b -= a).IsExactlyEqualTo(a), "matrix addition and subtraction");
    check((b *= -2).values[15] == -32 && (b /= -2).IsExactlyEqualTo(a), "matrix scalar operations");
    Coord3D z(0, 0, 1), x(1, 0, 0);
    Matrix4D shift(z), rotation(z, 1.57079633f);
    check(xyz(shift.TransformCoord(x, out), 1, 0, 1), "translation constructor");
    check(xyz(rotation.RotateCoord(x, out), 0, 1, 0), "axis-angle constructor");
    b.Set(z, -1.57079633f);
    check(xyz(b.RotateCoord(x, out), 0, -1, 0), "axis-angle setter");
}

static void copiesAndBounds()
{
    ICoord2DBase raw = { -4, 3 }, base;
    base = raw;
    ICoord2D p(base), other(1, 7), copy;
    check(p == raw && p != other && !(p != base) && !(p == other), "integer point comparisons");
    copy = other;
    check(copy == other && (copy = base) == raw, "integer point assignment");
    ICoord3D hi(4, 9, 8), point;
    point = hi;
    check(point.x == 4 && point.y == 9 && point.z == 8, "integer 3D copy");
    IRegion2D rect = { -1, 2, 3, 4 }, same = rect;
    check(same == rect && !(same != rect), "integer region equality");
    ++same.y_max;
    check(same != rect && !(same == rect), "integer region inequality");
    IRegion3D volume, saved;
    volume.x_min = volume.y_min = volume.z_min = 0;
    volume.x_max = volume.y_max = volume.z_max = 1;
    volume.expandBy(hi);
    saved = volume;
    volume.expandBy(ICoord3D(-1, -3, -2));
    check(saved.width() == 4 && saved.height() == 9 && saved.depth() == 8 &&
          volume.width() == 5 && volume.height() == 12 && volume.depth() == 10,
          "integer 3D expansion and independent copy");
    Region2D a(Coord2D(-2, -1), Coord2D(3, 4)), b(a), c;
    c = a;
    b.expandBy(Coord2D(5, -4));
    check(c.IsExactlyEqualTo(a) && !b.IsExactlyEqualTo(a) && b.width() == 7 && b.height() == 8,
          "floating region assignment, copy and expansion");
    check(a.isInside(Coord2D(1, 1)) && !a.isInside(Coord2D(3, 1)) &&
          !a.isInside(Coord2D(-2, -1)), "2D bounds exclude edges and corners");
    Region3D region, snapshot;
    region.zero();
    region.expandBy(Coord3D(4, 5, 6));
    snapshot = region;
    region.zero();
    Coord3D edge(1, 2, 6), center(1, 2, 3);
    Coord3D outside(1, 2, -10), side(4, 2, 3);
    check(snapshot.isInRegionNoZ(&edge) && snapshot.isInRegionNoZ(&outside) &&
          !snapshot.isInRegionNoZ(&side) && !region.isInRegionNoZ(&center),
          "3D planar containment ignores height and excludes sides");
    check(!snapshot.isInRegionWithZ(&edge) && snapshot.isInRegionWithZ(&center) &&
          !region.isInRegionWithZ(&center), "3D bounds exclude the upper face");
    RealRange range = { -1, 2 }, r;
    r = range;
    check(r.min == -1 && r.max == 2, "range assignment");
}

// The operators belong to Math. Capture the typed stream events they send to
// Debug without starting the game's logging subsystem.
// Only the derived receiver is instantiated. Skip MSVC's temporary base
// vtable during construction so the harness needs no Debug implementation.
class __declspec(novtable) Debug;
#include "debug/debug_debug.h"
#include <string.h>

Debug &operator<<(Debug &, const Coord2D &);
Debug &operator<<(Debug &, const Coord3D &);
Debug &operator<<(Debug &, const ICoord2DBase &);
Debug &operator<<(Debug &, const ICoord3D &);
Debug &operator<<(Debug &, const Region2D &);
Debug &operator<<(Debug &, const Region3D &);
Debug &operator<<(Debug &, const IRegion2D &);
Debug &operator<<(Debug &, const IRegion3D &);
Debug &operator<<(Debug &, const RealRange &);

class RecordingDebug : public Debug {
    const char *remaining;
    bool valid;

    void unexpected() { valid = false; }
    virtual void v0() { unexpected(); }
    virtual void v1() { unexpected(); }
    virtual void v2() { unexpected(); }
    virtual void v3() { unexpected(); }
    virtual void v4() { unexpected(); }
    virtual void v5() { unexpected(); }
    virtual void v6() { unexpected(); }
    virtual void v7() { unexpected(); }
    virtual void v9() { unexpected(); }
    virtual void v10() { unexpected(); }
    virtual void v11() { unexpected(); }
    virtual void v12() { unexpected(); }
    virtual void v13() { unexpected(); }
    virtual Debug &operator<<(unsigned char) { unexpected(); return *this; }
    virtual Debug &operator<<(short) { unexpected(); return *this; }
    virtual Debug &operator<<(unsigned short) { unexpected(); return *this; }
    virtual Debug &operator<<(const char *text)
    {
        if (!text || !*text || strncmp(remaining, text, strlen(text)) != 0)
            unexpected();
        else
            remaining += strlen(text);
        return *this;
    }
    virtual Debug &operator<<(int value)
    {
        char text[32];
        sprintf(text, "i%d", value);
        return *this << text;
    }
    virtual Debug &operator<<(unsigned int value)
    {
        char text[32];
        sprintf(text, "u%u", value);
        return *this << text;
    }
    virtual Debug &operator<<(float value)
    {
        char text[32];
        sprintf(text, "f%.7g", value);
        return *this << text;
    }

public:
    template<class T>
    void expect(const T &value, const char *events, const char *description)
    {
        remaining = events;
        valid = true;
        Debug &stream = *this;
        Debug &result = stream << value;
        check(&result == &stream && valid && !*remaining, description);
    }
};

static void debugOperators()
{
    RecordingDebug log;
    log.expect(Coord2D(-1.5f, 2.0f), "(f-1.5, f2)", "Debug Coord2D");
    log.expect(Coord3D(-1, 2, 3), "(f-1, f2, f3)", "Debug Coord3D");
    ICoord2DBase point = { -7, 8 };
    log.expect(point, "(i-7, i8)", "Debug ICoord2DBase");
    log.expect(ICoord3D(1, -2, 3), "(i1, i-2, i3)", "Debug ICoord3D");
    Region2D rect(Coord2D(-1, 2), Coord2D(3, 4));
    log.expect(rect, "(f-1, f2) - (f3, f4)", "Debug Region2D");
    Region3D volume;
    volume.x_min = -1; volume.y_min = -2; volume.z_min = -3;
    volume.x_max = 4; volume.y_max = 5; volume.z_max = 6;
    log.expect(volume, "(f-1, f-2, f-3) - (f4, f5, f6)", "Debug Region3D");
    IRegion2D bounds = { -1, 2, 3, 4 };
    log.expect(bounds, "(i-1, i2) - (i3, i4)", "Debug IRegion2D");
    IRegion3D box;
    box.x_min = -1; box.y_min = -2; box.z_min = -3;
    box.x_max = 4; box.y_max = 5; box.z_max = 6;
    log.expect(box, "(i-1, i-2, i-3) - (i4, i5, i6)", "Debug IRegion3D");
    RealRange range = { -2.5f, 8 };
    log.expect(range, "[f-2.5, f8]", "Debug RealRange");
}

static float fromBits(unsigned int bits)
{
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

static bool sameBits(float a, float b)
{
    return memcmp(&a, &b, sizeof(a)) == 0;
}

static bool identityWithin(const Matrix4D &m, float tolerance)
{
    for (int i = 0; i < 16; ++i) {
        float error = m.values[i] - (i % 5 == 0 ? 1.0f : 0.0f);
        if (!(error <= tolerance && error >= -tolerance))
            return false;
    }
    return true;
}

static void edgeCases()
{
    const float negativeZero = fromBits(0x80000000u);
    const float infinity = fromBits(0x7f800000u);
    const float nan = fromBits(0x7fc00000u);
    Coord2D p(negativeZero, 0.0f);
    Coord3D v(0.0f, negativeZero, 0.0f);
    p.normalize();
    v.normalize();
    check(sameBits(p.x, negativeZero) && sameBits(v.y, negativeZero),
          "lowercase normalization preserves signed zero");
    // The uppercase methods divide by length even for a zero vector.
    check(p.Normalize() == 0 && _isnan(p.x) && _isnan(p.y), "2D zero Normalize returns zero and NaNs");
    check(v.Normalize() == 0 && _isnan(v.x) && _isnan(v.y) && _isnan(v.z),
          "3D zero Normalize returns zero and NaNs");
    v.Set(0, 0, 7);
    check(v.Normalize2D() == 0 && _isnan(v.x) && _isnan(v.y) && v.z == 7,
          "zero planar Normalize2D keeps height");
    v.Set(1.0e-15f, 0, 0);
    v.normalize();
    check(xyz(v, 1, 0, 0), "tiny nonzero normalization");
    v.Set(infinity, 1, -2);
    v.normalize();
    check(_isnan(v.x) && v.y == 0 && v.z == 0, "infinite component normalization");
    Coord3D invalid(nan, 1.0f, 2.0f);
    check(!invalid.equals(invalid) && _isnan(invalid.length()), "NaN length and comparison");
    _clearfp();

    Coord2D a(3, -4);
    Coord3D b(-3, 5, 7);
    check(&assignCoordinates(a, a) == &a && xy(a, 3, -4) &&
          &assignCoordinates(b, b) == &b && xyz(b, -3, 5, 7), "coordinate self-assignment");
    b.Add(b, b);
    check(xyz(b, -6, 10, 14) && xyz(b.Sub(b, b), 0, 0, 0), "aliased sum and difference");
    a.Rotate(6.283185307f);
    check(xy(a, 3, -4), "full 2D rotation");

    Matrix4D affine(2,1,0,3, 0,4,2,-5, 0,0,-1,7, 0,0,0,1);
    Matrix4D retail(affine);
    // The retail inverse of this translated shear is not a mathematical
    // inverse. Keep the observed output as a compatibility check.
    const float expected[] = { 0.5f,-0.125f,-0.25f,0.375f, 0,0.25f,-0.5f,-2.25f,
                               0,0,-1,-7, 0,0,0,1 };
    bool matches = retail.Inverse() == -8;
    for (int i = 0; i < 16; ++i)
        matches = matches && retail.values[i] == expected[i];
    check(matches, "retail inverse of a translated shear");
    b.Set(1, 2, 3);
    check(&affine.TransformCoord(b, b) == &b && xyz(b, 7, 9, 4), "point transformed in place");
    Matrix4D shear(2,1,0,0, 0,4,0,0, 0,0,-1,0, 0,0,0,1);
    Matrix4D inverse(shear), product;
    float det = inverse.Inverse();
    product.Multiply(shear, inverse);
    check(det == -8 && identityWithin(product, 0.00001f), "non-diagonal affine inverse");
    product.Multiply(inverse, shear);
    check(identityWithin(product, 0.00001f), "inverse also multiplies on the left");
    b.Set(1, 2, 3);
    check(&shear.TransformCoord(b, b) == &b && xyz(b, 4, 8, -3) &&
          xyz(inverse.TransformCoord(b, b), 1, 2, 3), "point transformed in place and restored");
    Matrix4D almost(1,1,0,0, 1,1.0009765625f,0,0, 0,0,1,0, 0,0,0,1);
    Matrix4D original(almost);
    det = almost.Inverse();
    product.Multiply(original, almost);
    check(det == 1.0f / 1024 && identityWithin(product, 0.00001f), "near-singular inverse");
    Matrix4D dependent(1,2,3,4, 2,4,6,8, 0,0,1,0, 0,0,0,1);
    original = dependent;
    check(dependent.Inverse() == 0 && dependent.IsExactlyEqualTo(original),
          "linearly dependent rows leave singular matrix intact");

    Region2D empty(Coord2D(1, 2), Coord2D(1, 2));
    Region2D inverted(Coord2D(2, 3), Coord2D(-1, -2));
    check(empty.width() == 0 && !empty.isInside(Coord2D(1, 2)) &&
          inverted.width() == -3 && inverted.height() == -5 && !inverted.isInside(Coord2D(0, 0)),
          "empty and inverted regions");
    RealRange left = { -5, -2 }, right = { 2, 9 }, nested = { 1, 4 };
    left.combine(right);
    left.combine(nested);
    check(left.min == -5 && left.max == 9, "disjoint range union includes its gap");
}

// Fixed 32-bit arithmetic gives the same inputs on Windows and Wine.
static unsigned int nextSample(unsigned int &state)
{
    state = state * 1664525u + 1013904223u;
    return state >> 8;
}

static int sampleCoordinate(unsigned int &state)
{
    return (int)(nextSample(state) % 33) - 16;
}

static bool randomCase(unsigned int &state)
{
    int x = sampleCoordinate(state);
    int y = sampleCoordinate(state);
    int z = sampleCoordinate(state);
    Coord3D a(x, y, z), b(y, z, x), cross;
    cross.CrossProduct(a, b);
    if (a * cross != 0 || b * cross != 0 || a * a != x*x + y*y + z*z)
        return false;
    if (x || y || z) {
        a.normalize();
        if (!nearValue(a.length(), 1))
            return false;
    }
    Coord2D planar(x, y);
    float angle = sampleCoordinate(state) * 0.25f;
    planar.Rotate(angle).Rotate(-angle);
    if (!xy(planar, (float)x, (float)y))
        return false;
    Matrix4D transform(2,(float)x,0,0, 0,-1,0,0, 0,0,4,0, 0,0,0,1);
    Matrix4D inverse(transform), product;
    if (inverse.Inverse() != -8 || !identityWithin(product.Multiply(transform, inverse), 0.00001f))
        return false;
    transform.TransformCoord(b, b);
    inverse.TransformCoord(b, b);
    if (!xyz(b, (float)y, (float)z, (float)x))
        return false;
    IRegion2D bounds = { x, y, x, y };
    bounds.expandBy(ICoord2D(y, z));
    return bounds.x_min == (x < y ? x : y) && bounds.x_max == (x > y ? x : y) &&
           bounds.y_min == (y < z ? y : z) && bounds.y_max == (y > z ? y : z);
}

static void randomized()
{
    unsigned int state = 0x4d415448u;
    int iteration;
    for (iteration = 0; iteration < 4096; ++iteration) {
        unsigned int prior = state;
        if (!randomCase(state)) {
            printf("random iteration %d input state 0x%08x\n", iteration, prior);
            break;
        }
    }
    check(iteration == 4096, "4096 seeded vector, matrix and region cases");
}
#endif

int main()
{
    coordinates();
    matrices();
    bounds();
#ifndef MATH_SMOKE
    planarOperations();
    spatialOperations();
    matrixOperations();
    copiesAndBounds();
    edgeCases();
    randomized();
    debugOperators();
#endif
    printf("%s: %d failure(s)\n", failures ? "FAIL" : "PASS", failures);
    return failures != 0;
}
