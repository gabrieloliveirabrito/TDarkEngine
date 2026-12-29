#pragma once

#include <CoreApi/Export.h>
#include <CoreApi/Types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- Vector2 ---------- */
TDARK_CORE_API const char* tdark_version(void);

TDARK_CORE_API TDarkVector2 tdark_vec2_add(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API TDarkVector2 tdark_vec2_sub(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API TDarkVector2 tdark_vec2_mul(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API TDarkVector2 tdark_vec2_div(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API TDarkVector2 tdark_vec2_scale(TDarkVector2 value, float scalar);
TDARK_CORE_API TDarkVector2 tdark_vec2_div_scalar(TDarkVector2 value, float scalar);
TDARK_CORE_API TDarkVector2 tdark_vec2_neg(TDarkVector2 value);
TDARK_CORE_API TDarkVector2 tdark_vec2_norm(TDarkVector2 value);
TDARK_CORE_API float tdark_vec2_len(TDarkVector2 value);
TDARK_CORE_API float tdark_vec2_dot(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API float tdark_vec2_dist(TDarkVector2 left, TDarkVector2 right);

/* ---------- Vector3 ---------- */
TDARK_CORE_API TDarkVector3 tdark_vec3_add(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API TDarkVector3 tdark_vec3_sub(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API TDarkVector3 tdark_vec3_mul(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API TDarkVector3 tdark_vec3_div(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API TDarkVector3 tdark_vec3_scale(TDarkVector3 value, float scalar);
TDARK_CORE_API TDarkVector3 tdark_vec3_div_scalar(TDarkVector3 value, float scalar);
TDARK_CORE_API TDarkVector3 tdark_vec3_neg(TDarkVector3 value);
TDARK_CORE_API TDarkVector3 tdark_vec3_norm(TDarkVector3 value);
TDARK_CORE_API TDarkVector3 tdark_vec3_cross(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API float tdark_vec3_len(TDarkVector3 value);
TDARK_CORE_API float tdark_vec3_dot(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API float tdark_vec3_dist(TDarkVector3 left, TDarkVector3 right);

/* ---------- Quaternion ---------- */
TDARK_CORE_API TDarkQuaternion tdark_quat_from_axis(TDarkVector3 axis, float angleRadians);
TDARK_CORE_API TDarkQuaternion tdark_quat_from_euler(float xDeg, float yDeg, float zDeg);
TDARK_CORE_API TDarkVector3 tdark_quat_to_euler(TDarkQuaternion value);
TDARK_CORE_API TDarkQuaternion tdark_quat_mul(TDarkQuaternion left, TDarkQuaternion right);
TDARK_CORE_API TDarkVector3 tdark_quat_rotate_vec(TDarkQuaternion rot, TDarkVector3 vec);
TDARK_CORE_API TDarkQuaternion tdark_quat_norm(TDarkQuaternion value);
TDARK_CORE_API TDarkQuaternion tdark_quat_conj(TDarkQuaternion value);
TDARK_CORE_API TDarkQuaternion tdark_quat_inv(TDarkQuaternion value);
TDARK_CORE_API TDarkQuaternion tdark_quat_slerp(TDarkQuaternion from, TDarkQuaternion to, float t);
TDARK_CORE_API float tdark_quat_len(TDarkQuaternion value);
TDARK_CORE_API float tdark_quat_dot(TDarkQuaternion left, TDarkQuaternion right);

#ifdef __cplusplus
}
#endif
