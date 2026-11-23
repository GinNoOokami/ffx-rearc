#include <math.h>
#include <stdio.h>
#include <sdk/libvu0.h>

#include "common.h"

#define PI 3.14159265358979323846F

// m0 = m1 * m2: same result as sceVu0MulMatrix(m0, m1, m2), unrolled
void MsMulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x10(%1)\n"
        "lqc2 vf6, 0x20(%1)\n"
        "lqc2 vf7, 0x30(%1)\n"
        "lqc2 vf8, 0x0(%2)\n"
        "lqc2 vf9, 0x10(%2)\n"
        "vmulax.xyzw ACC, vf4, vf8\n"
        "vmadday.xyzw ACC, vf5, vf8\n"
        "vmaddaz.xyzw ACC, vf6, vf8\n"
        "vmaddw.xyzw vf12, vf7, vf8\n"
        "lqc2 vf10, 0x20(%2)\n"
        "vmulax.xyzw ACC, vf4, vf9\n"
        "vmadday.xyzw ACC, vf5, vf9\n"
        "vmaddaz.xyzw ACC, vf6, vf9\n"
        "vmaddw.xyzw vf13, vf7, vf9\n"
        "sqc2 vf12, 0x0(%0)\n"
        "lqc2 vf11, 0x30(%2)\n"
        "vmulax.xyzw ACC, vf4, vf10\n"
        "vmadday.xyzw ACC, vf5, vf10\n"
        "vmaddaz.xyzw ACC, vf6, vf10\n"
        "vmaddw.xyzw vf14, vf7, vf10\n"
        "sqc2 vf13, 0x10(%0)\n"
        "vmulax.xyzw ACC, vf4, vf11\n"
        "vmadday.xyzw ACC, vf5, vf11\n"
        "vmaddaz.xyzw ACC, vf6, vf11\n"
        "vmaddw.xyzw vf15, vf7, vf11\n"
        "sqc2 vf14, 0x20(%0)\n"
        "sqc2 vf15, 0x30(%0)\n"
        :
        : "r"(m0), "r"(m1), "r"(m2));
}

// v0 = m0 * v1: same as sceVu0ApplyMatrix
void MsApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x10(%1)\n"
        "lqc2 vf6, 0x20(%1)\n"
        "lqc2 vf7, 0x30(%1)\n"
        "lqc2 vf8, 0x0(%2)\n"
        "vmulax.xyzw ACC, vf4, vf8\n"
        "vmadday.xyzw ACC, vf5, vf8\n"
        "vmaddaz.xyzw ACC, vf6, vf8\n"
        "vmaddw.xyzw vf12, vf7, vf8\n"
        "sqc2 vf12, 0x0(%0)\n"
        :
        : "r"(v0), "r"(m0), "r"(v1));
}

// v0.xyz = v1.xyz normalized, w kept from v1; uses vrsqrt, which Sony's sceVu0Normalize
// replaced with vsqrt + vdiv (its "rsqrt bug" comment)
void MsVectorNormal(sceVu0FVECTOR v0, sceVu0FVECTOR v1) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "vmul.xyz vf5, vf4, vf4\n"
        "vaddy.x vf5, vf5, vf5\n"
        "vaddz.x vf5, vf5, vf5\n"
        "vrsqrt Q, vf0w, vf5x\n"
        "vwaitq\n"
        "vmulq.xyz vf4, vf4, Q\n"
        "sqc2 vf4, 0x0(%0)\n"
        :
        : "r"(v0), "r"(v1));
}

// v0.xyz = (v1 - v2).xyz normalized and scaled by t, w kept from v1
void MsVectorNormal2(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, f32 t) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf6, 0x0(%2)\n"
        "vsub.xyz vf4, vf4, vf6\n"
        "qmtc2 %3, vf6\n"
        "vmul.xyz vf5, vf4, vf4\n"
        "vaddy.x vf5, vf5, vf5\n"
        "vaddz.x vf5, vf5, vf5\n"
        "vrsqrt Q, vf0w, vf5x\n"
        "vwaitq\n"
        "vmulq.xyz vf4, vf4, Q\n"
        "vmulx.xyz vf4, vf4, vf6\n"
        "sqc2 vf4, 0x0(%0)\n"
        :
        : "r"(v0), "r"(v1), "r"(v2), "r"(t));
}

// v0.xyz = (v1 * t1 + v2 * t0) / (t0 + t1), w kept from v1
void MsMiddlePoint(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, f32 t0, f32 t1) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x0(%2)\n"
        "qmtc2 %3, vf6\n"
        "qmtc2 %4, vf7\n"
        "vaddx.x vf8, vf6, vf7\n"
        "vdiv Q, vf0w, vf8x\n"
        "vmulx.xyz vf4, vf4, vf7\n"
        "vmulx.xyz vf5, vf5, vf6\n"
        "vadd.xyz vf4, vf4, vf5\n"
        "vwaitq\n"
        "vmulq.xyz vf4, vf4, Q\n"
        "sqc2 vf4, 0x0(%0)\n"
        :
        : "r"(v0), "r"(v1), "r"(v2), "r"(t0), "r"(t1));
}

// |v.xyz|: length of the xyz part
f32 MsVectorLen(sceVu0FVECTOR v) {
    volatile f32 r;

    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "vmul.xyz vf5, vf4, vf4\n"
        "vaddy.x vf5, vf5, vf5\n"
        "vaddz.x vf5, vf5, vf5\n"
        "vsqrt Q, vf5x\n"
        "vwaitq\n"
        "vaddq.xyzw vf5, vf0, Q\n"
        "qmfc2.ni %0, vf5\n"
        : "=r"(r)
        : "r"(v));
    return r;
}

// |v.xz|: length of xz (ignores y)
f32 MsVectorLen2D(sceVu0FVECTOR v) {
    volatile f32 r;

    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "vmul.xz vf5, vf4, vf4\n"
        "vaddz.x vf5, vf5, vf5\n"
        "vsqrt Q, vf5x\n"
        "vwaitq\n"
        "vaddq.xyzw vf5, vf0, Q\n"
        "qmfc2.ni %0, vf5\n"
        : "=r"(r)
        : "r"(v));
    return r;
}

// xz distance between two points
f32 MsPointLen2D(sceVu0FVECTOR v0, sceVu0FVECTOR v1) {
    volatile f32 r;

    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf6, 0x0(%2)\n"
        "vsub.xz vf4, vf4, vf6\n"
        "vmul.xz vf5, vf4, vf4\n"
        "vaddz.x vf5, vf5, vf5\n"
        "vsqrt Q, vf5x\n"
        "vwaitq\n"
        "vaddq.xyzw vf5, vf0, Q\n"
        "qmfc2.ni %0, vf5\n"
        : "=r"(r)
        : "r"(v0), "r"(v1));
    return r;
}

// xyz distance between two points
f32 MsPointLen(sceVu0FVECTOR v0, sceVu0FVECTOR v1) {
    volatile f32 r;

    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf6, 0x0(%2)\n"
        "vsub.xyz vf4, vf4, vf6\n"
        "vmul.xyz vf5, vf4, vf4\n"
        "vaddy.x vf5, vf5, vf5\n"
        "vaddz.x vf5, vf5, vf5\n"
        "vsqrt Q, vf5x\n"
        "vwaitq\n"
        "vaddq.xyzw vf5, vf0, Q\n"
        "qmfc2.ni %0, vf5\n"
        : "=r"(r)
        : "r"(v0), "r"(v1));
    return r;
}

// v0.xyz = v1 + v2; v0.w is whatever vf6.w held
void MsAddPoint(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x0(%2)\n"
        "vadd.xyz vf6, vf4, vf5\n"
        "sqc2 vf6, 0x0(%0)\n"
        :
        : "r"(v0), "r"(v1), "r"(v2));
}

// v0.xyz = v1 - v2; v0.w is whatever vf6.w held
void MsSubPoint(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x0(%2)\n"
        "vsub.xyz vf6, vf4, vf5\n"
        "sqc2 vf6, 0x0(%0)\n"
        :
        : "r"(v0), "r"(v1), "r"(v2));
}

// m0 = translation to m1 * (v0 + (0, 0, 0, 1)): rows 0-2 identity, row 3 the transformed point
void MsBillBoardMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR v0) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x10(%1)\n"
        "lqc2 vf6, 0x20(%1)\n"
        "lqc2 vf7, 0x30(%1)\n"
        "lqc2 vf12, 0x0(%2)\n"
        "vsub.xyzw vf8, vf8, vf8\n"
        "vaddw.x vf8, vf0, vf0\n"
        "vsub.xyzw vf9, vf9, vf9\n"
        "vaddw.y vf9, vf0, vf0\n"
        "vsub.xyzw vf10, vf10, vf10\n"
        "vaddw.z vf10, vf0, vf0\n"
        "vadd.xyzw vf11, vf0, vf12\n"
        "vmulax.xyzw ACC, vf4, vf11\n"
        "vmadday.xyzw ACC, vf5, vf11\n"
        "vmaddaz.xyzw ACC, vf6, vf11\n"
        "vmaddw.xyzw vf11, vf7, vf11\n"
        "sqc2 vf8, 0x0(%0)\n"
        "sqc2 vf9, 0x10(%0)\n"
        "sqc2 vf10, 0x20(%0)\n"
        "sqc2 vf11, 0x30(%0)\n"
        :
        : "r"(m0), "r"(m1), "r"(v0));
}

// v0 = m0 * v1 projected (xyz / w): x, y scaled by 16 (12.4 fixed point), z and w truncated; returns 1 / w
f32 MsRotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1) {
    sceVu0FVECTOR v;

    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x10(%1)\n"
        "lqc2 vf6, 0x20(%1)\n"
        "lqc2 vf7, 0x30(%1)\n"
        "lqc2 vf8, 0x0(%2)\n"
        "vmulax.xyzw ACC, vf4, vf8\n"
        "vmadday.xyzw ACC, vf5, vf8\n"
        "vmaddaz.xyzw ACC, vf6, vf8\n"
        "vmaddw.xyzw vf12, vf7, vf8\n"
        "vdiv Q, vf0w, vf12w\n"
        "vwaitq\n"
        "vmulq.xyz vf12, vf12, Q\n"
        "sqc2 vf12, 0x0(%0)\n"
        :
        : "r"(v), "r"(m0), "r"(v1));

    v0[0] = v[0] * 16.0;
    v0[1] = v[1] * 16.0;
    v0[2] = v[2];
    v0[3] = v[3];
    return 1.0F / v[3];
}

void MsRotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, f32 rx) {
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;

    a[1] = cosf(rx);
    a[2] = sinf(rx);
    b[1] = -a[2];
    b[2] = a[1];
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x10(%1)\n"
        "lqc2 vf6, 0x20(%1)\n"
        "lqc2 vf7, 0x30(%1)\n"
        "lqc2 vf8, 0x0(%2)\n"
        "lqc2 vf9, 0x0(%3)\n"
        "vmulay.yz ACC, vf8, vf4\n"
        "vmaddz.yz vf10, vf9, vf4\n"
        "vmove.xw vf10, vf4\n"
        "sqc2 vf10, 0x0(%0)\n"
        "vmulay.yz ACC, vf8, vf5\n"
        "vmaddz.yz vf11, vf9, vf5\n"
        "vmove.xw vf11, vf5\n"
        "sqc2 vf11, 0x10(%0)\n"
        "vmulay.yz ACC, vf8, vf6\n"
        "vmaddz.yz vf12, vf9, vf6\n"
        "vmove.xw vf12, vf6\n"
        "sqc2 vf12, 0x20(%0)\n"
        "vmulay.yz ACC, vf8, vf7\n"
        "vmaddz.yz vf13, vf9, vf7\n"
        "vmove.xw vf13, vf7\n"
        "sqc2 vf13, 0x30(%0)\n"
        :
        : "r"(m0), "r"(m1), "r"(a), "r"(b));
}

void MsRotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, f32 ry) {
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;

    a[0] = cosf(ry);
    a[2] = sinf(ry);
    b[0] = -a[2];
    b[2] = a[0];
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x10(%1)\n"
        "lqc2 vf6, 0x20(%1)\n"
        "lqc2 vf7, 0x30(%1)\n"
        "lqc2 vf8, 0x0(%2)\n"
        "lqc2 vf9, 0x0(%3)\n"
        "vmulax.xz ACC, vf8, vf4\n"
        "vmaddz.xz vf10, vf9, vf4\n"
        "vmove.yw vf10, vf4\n"
        "sqc2 vf10, 0x0(%0)\n"
        "vmulax.xz ACC, vf8, vf5\n"
        "vmaddz.xz vf11, vf9, vf5\n"
        "vmove.yw vf11, vf5\n"
        "sqc2 vf11, 0x10(%0)\n"
        "vmulax.xz ACC, vf8, vf6\n"
        "vmaddz.xz vf12, vf9, vf6\n"
        "vmove.yw vf12, vf6\n"
        "sqc2 vf12, 0x20(%0)\n"
        "vmulax.xz ACC, vf8, vf7\n"
        "vmaddz.xz vf13, vf9, vf7\n"
        "vmove.yw vf13, vf7\n"
        "sqc2 vf13, 0x30(%0)\n"
        :
        : "r"(m0), "r"(m1), "r"(a), "r"(b));
}

void MsRotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, f32 rz) {
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;

    a[0] = cosf(rz);
    a[1] = sinf(rz);
    b[0] = -a[1];
    b[1] = a[0];
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x10(%1)\n"
        "lqc2 vf6, 0x20(%1)\n"
        "lqc2 vf7, 0x30(%1)\n"
        "lqc2 vf8, 0x0(%2)\n"
        "lqc2 vf9, 0x0(%3)\n"
        "vmulax.xy ACC, vf8, vf4\n"
        "vmaddy.xy vf10, vf9, vf4\n"
        "vmove.zw vf10, vf4\n"
        "sqc2 vf10, 0x0(%0)\n"
        "vmulax.xy ACC, vf8, vf5\n"
        "vmaddy.xy vf11, vf9, vf5\n"
        "vmove.zw vf11, vf5\n"
        "sqc2 vf11, 0x10(%0)\n"
        "vmulax.xy ACC, vf8, vf6\n"
        "vmaddy.xy vf12, vf9, vf6\n"
        "vmove.zw vf12, vf6\n"
        "sqc2 vf12, 0x20(%0)\n"
        "vmulax.xy ACC, vf8, vf7\n"
        "vmaddy.xy vf13, vf9, vf7\n"
        "vmove.zw vf13, vf7\n"
        "sqc2 vf13, 0x30(%0)\n"
        :
        : "r"(m0), "r"(m1), "r"(a), "r"(b));
}

// v0 = r * (cos t1 * cos t0, sin t1, cos t1 * sin t0, 0), plus v1.xyz when v1 isn't NULL
void MsVectorPolar2Rect(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 t0, f32 t1, f32 r) {
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;

    a[0] = cosf(t1);
    a[1] = sinf(t1);
    b[0] = cosf(t0);
    b[2] = sinf(t0);
    asm __volatile__(
        "lqc2 vf4, 0x0(%0)\n"
        "vsub.zw vf4, vf4, vf4\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmulx.xz vf6, vf5, vf4\n"
        "vmove.yw vf6, vf4\n"
        "qmtc2.ni %2, vf8\n"
        "vmulx.xyzw vf7, vf6, vf8\n"
        :
        : "r"(a), "r"(b), "r"(r));
    if (v1 != NULL) {
        asm __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vadd.xyz vf7, vf7, vf8\n"
                         :
                         : "r"(v1));
    }
    asm __volatile__("sqc2 vf7, 0x0(%0)\n" : : "r"(v0));
}

// inverse of MsVectorPolar2Rect for dir = v0 - v1 (v1 may be NULL); each output may be NULL;
// prints "POL ERR" when the xz angle is outside +-20 pi
void MsVectorRect2Polar(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32* t0, f32* t1, f32* r) {
    sceVu0FVECTOR dir;
    sceVu0FVECTOR len;
    f32 ratio;
    u32 e;

    asm __volatile__(
        "lqc2 vf6, 0x0(%0)\n"
        "beqz %1, 1f\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vsub.xyzw vf6, vf6, vf5\n"
        "1:\n"
        "sqc2 vf6, 0x0(%2)\n"
        "vmul.xyz vf7, vf6, vf6\n"
        "vmove.xz vf8, vf7\n"
        "vaddy.x vf7, vf7, vf7\n"
        "vaddz.x vf7, vf7, vf7\n"
        "vsqrt Q, vf7x\n"
        "vaddz.x vf8, vf8, vf8\n"
        "vwaitq\n"
        "vaddq.x vf9, vf0, Q\n"
        "vsqrt Q, vf8x\n"
        "vwaitq\n"
        "vaddq.y vf9, vf0, Q\n"
        "sqc2 vf9, 0x0(%3)\n"
        :
        : "r"(v0), "r"(v1), "r"(dir), "r"(len));

    if (t0 != NULL) {
        ratio = dir[2] / dir[0];
        e = *(u32*)&ratio;
        e &= 0x7F800000;

        if (e == 0x7F800000) {
            if (dir[2] >= 0.0) {
                *t0 = (PI / 2);
            } else {
                *t0 = -(PI / 2);
            }
        } else if (dir[0] > 0.0) {
            *t0 = atanf(ratio);
        } else {
            *t0 = atanf(ratio) - PI;
        }

        if (*t0 < -(PI * 20) || *t0 > (PI * 20)) {
            printf("POL ERR : %f : %f / %f = %f : %x\n", *t0, dir[2], dir[0], ratio, e);
        }
    }
    if (t1 != NULL) {
        ratio = dir[1] / len[1];
        e = *(u32*)&ratio;
        e &= 0x7F800000;

        if (e == 0x7F800000) {
            if (dir[1] >= 0.0) {
                *t1 = (PI / 2);
            } else {
                *t1 = -(PI / 2);
            }
        } else if (len[1] > 0.0) {
            *t1 = atanf(ratio);
        } else {
            *t1 = atanf(ratio) - PI;
        }
    }
    if (r != NULL) {
        if (0.0F <= len[0]) {
            *r = len[0];
        } else {
            *r = -len[0];
            if (t1 != NULL) {
                *t1 = -*t1;
            }
        }
    }
}

// v0 = (v0 - v1) * v2 + v1, per component (scale v0 about v1); v1 may be NULL
void MsVectorScale(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    // bug? vmove writes vf0 (read-only), so vf2 keeps a stale value when v1 is NULL
    asm __volatile__("lqc2 vf1, 0x0(%0)\n"
                     "vmove.xyzw vf0, vf2\n"
                     "lqc2 vf3, 0x0(%1)\n"
                     :
                     : "r"(v0), "r"(v2));
    if (v1 != NULL) {
        asm __volatile__("lqc2 vf2, 0x0(%0)\n"
                         "vsub.xyzw vf1, vf1, vf2\n"
                         :
                         : "r"(v1));
    }
    asm __volatile__("vmul.xyzw vf1, vf1, vf3\n"
                     "vadd.xyzw vf1, vf1, vf2\n"
                     "sqc2 vf1, 0x0(%0)\n"
                     :
                     : "r"(v0));
}

// v0 *= t (xyzw): sceVu0ScaleVector(v0, v0, t) in place
void MsMulVector(sceVu0FVECTOR v0, f32 t) {
    asm __volatile__(
        "lqc2 vf1, 0x0(%0)\n"
        "qmtc2 %1, vf2\n"
        "vmulx.xyzw vf1, vf1, vf2\n"
        "sqc2 vf1, 0x0(%0)\n"
        :
        : "r"(v0), "r"(t));
}

// v0 /= q (xyzw): sceVu0DivVector(v0, v0, q) in place
void MsDivVector(sceVu0FVECTOR v0, f32 q) {
    asm __volatile__(
        "lqc2 vf1, 0x0(%0)\n"
        "qmtc2 %1, vf2\n"
        "vdiv Q, vf0w, vf2x\n"
        "vwaitq\n"
        "vmulq.xyzw vf1, vf1, Q\n"
        "sqc2 vf1, 0x0(%0)\n"
        :
        : "r"(v0), "r"(q));
}

// view matrix for a camera at v0 looking at v1 with up vector v2, rolled by rz about the view axis
void MsCameraMatrix(sceVu0FMATRIX m0, sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, f32 rz) {
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;

    a[0] = cosf(rz);
    a[1] = sinf(rz);
    b[0] = -a[1];
    b[1] = a[0];
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x0(%2)\n"
        "lqc2 vf8, 0x0(%3)\n"
        "vsub.xyz vf6, vf5, vf4\n"
        "vmul.xyz vf7, vf6, vf6\n"
        "vaddy.x vf7, vf7, vf7\n"
        "vaddz.x vf7, vf7, vf7\n"
        "vrsqrt Q, vf0w, vf7x\n"
        "vwaitq\n"
        "vmulq.xyz vf6, vf6, Q\n"
        "vopmula.xyz ACC, vf6, vf8\n"
        "vopmsub.xyz vf9, vf8, vf6\n"
        "vmul.xyz vf7, vf9, vf9\n"
        "vaddy.x vf7, vf7, vf7\n"
        "vaddz.x vf7, vf7, vf7\n"
        "vrsqrt Q, vf0w, vf7x\n"
        "vwaitq\n"
        "vmulq.xyz vf9, vf9, Q\n"
        "vopmula.xyz ACC, vf6, vf9\n"
        "vopmsub.xyz vf10, vf9, vf6\n"
        "vmul.xyz vf7, vf10, vf10\n"
        "vaddy.x vf7, vf7, vf7\n"
        "vaddz.x vf7, vf7, vf7\n"
        "vrsqrt Q, vf0w, vf7x\n"
        "vwaitq\n"
        "vmulq.xyz vf10, vf10, Q\n"
        "vsub.w vf6, vf6, vf6\n"
        "vsub.w vf9, vf9, vf9\n"
        "vsub.w vf10, vf10, vf10\n"
        "vmove.xyzw vf7, vf9\n"
        "vmove.xyzw vf8, vf10\n"
        "vaddx.y vf9, vf0, vf10\n"
        "vaddx.z vf9, vf0, vf6\n"
        "vaddy.x vf10, vf0, vf7\n"
        "vaddy.z vf10, vf0, vf6\n"
        "vaddz.x vf6, vf0, vf7\n"
        "vaddz.y vf6, vf0, vf8\n"
        "vmulax.xyzw ACC, vf9, vf4\n"
        "vmadday.xyzw ACC, vf10, vf4\n"
        "vmaddz.xyzw vf11, vf6, vf4\n"
        "vsub.xyz vf12, vf0, vf11\n"
        "vmove.w vf12, vf0\n"
        "lqc2 vf4, 0x0(%4)\n"
        "lqc2 vf5, 0x0(%5)\n"
        "vmulax.xy ACC, vf4, vf9\n"
        "vmaddy.xy vf8, vf5, vf9\n"
        "vmove.zw vf8, vf9\n"
        "sqc2 vf8, 0x0(%0)\n"
        "vmulax.xy ACC, vf4, vf10\n"
        "vmaddy.xy vf9, vf5, vf10\n"
        "vmove.zw vf9, vf10\n"
        "sqc2 vf9, 0x10(%0)\n"
        "vmulax.xy ACC, vf4, vf6\n"
        "vmaddy.xy vf10, vf5, vf6\n"
        "vmove.zw vf10, vf6\n"
        "sqc2 vf10, 0x20(%0)\n"
        "vmulax.xy ACC, vf4, vf12\n"
        "vmaddy.xy vf11, vf5, vf12\n"
        "vmove.zw vf11, vf12\n"
        "sqc2 vf11, 0x30(%0)\n"
        :
        : "r"(m0), "r"(v0), "r"(v1), "r"(v2), "r"(a), "r"(b));
}

// builds a matrix from entries 1-5 and 7 of its vec array: x/y scales divided by v[5].z/v[5].w, and a summed xy offset
void MsScreenMatrix(sceVu0FMATRIX m0, sceVu0FVECTOR* v0) {
    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x0(%2)\n"
        "lqc2 vf6, 0x0(%3)\n"
        "lqc2 vf7, 0x0(%4)\n"
        "lqc2 vf8, 0x0(%5)\n"
        "lqc2 vf9, 0x0(%6)\n"
        "vadd.xy vf5, vf5, vf6\n"
        "vadd.xy vf5, vf5, vf9\n"
        "vsub.xy vf5, vf5, vf7\n"
        "vmulw.xy vf4, vf4, vf4\n"
        "vmulz.x vf4, vf4, vf8\n"
        "vmulw.y vf4, vf4, vf8\n"
        "vdiv Q, vf4x, vf7z\n"
        "vwaitq\n"
        "vaddq.x vf4, vf0, Q\n"
        "vdiv Q, vf4y, vf7w\n"
        "vwaitq\n"
        "vaddq.y vf4, vf0, Q\n"
        "vmove.xyz vf1, vf0\n"
        "vsub.w vf1, vf1, vf1\n"
        "vmove.yzw vf2, vf1\n"
        "vmove.x vf2, vf4\n"
        "sqc2 vf2, 0x0(%0)\n"
        "vmove.xzw vf3, vf1\n"
        "vmove.y vf3, vf4\n"
        "sqc2 vf3, 0x10(%0)\n"
        "vmove.w vf5, vf0\n"
        "sqc2 vf5, 0x20(%0)\n"
        "vmove.xyw vf4, vf1\n"
        "sqc2 vf4, 0x30(%0)\n"
        :
        : "r"(m0), "r"(v0[1]), "r"(v0[2]), "r"(v0[3]), "r"(v0[5]), "r"(v0[4]), "r"(v0[7]));
}

// -1 when (x1, z1) lies on the negative side of (x0, z0) (cross product y < 0), else 0
s32 MsVectorGetSide(f32 x0, f32 z0, f32 x1, f32 z1) {
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;
    sceVu0FVECTOR c;

    a[0] = x0;
    a[1] = 0;
    a[2] = z0;
    b[0] = x1;
    b[1] = 0;
    b[2] = z1;

    asm __volatile__(
        "lqc2 vf4, 0x0(%1)\n"
        "lqc2 vf5, 0x0(%2)\n"
        "vopmula.xyz ACC, vf4, vf5\n"
        "vopmsub.xyz vf6, vf5, vf4\n"
        "sqc2 vf6, 0x0(%0)\n"
        :
        : "r"(c), "r"(a), "r"(b));

    if (c[1] < 0.0) {
        return -1;
    }
    return 0;
}
