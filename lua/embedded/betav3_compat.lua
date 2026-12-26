
local raw = hooks.add
local keep = {}
hooks.add = function(target, a, b)
    if type(a) ~= 'string' then return raw(target, a) end
    local callback = ffi.cast(a, b)
    local hook = raw(target, callback)
    keep[hook] = callback
    return hook, ffi.cast(a, hook:original())
end

-- betav3 compatibility port: math types and selected non-mutating UI queries.
local native_require = require
local private_ffi = ffi
if private_ffi and not _G.__betav3_math_api_v1 then
  local function require(name)
    if name == "ffi" then return private_ffi end
    return native_require(name)
  end
local ffi = require "ffi"

ffi.cdef [[
    typedef struct NLB3Vector2D { float x, y; } Vector2D;
    typedef struct NLB3Color { unsigned char r, g, b, a; } Color;

    typedef struct Vector {
        float x, y, z;
    } Vector;

    typedef struct QAngle {
        float x, y, z;
    } QAngle;

    typedef struct Vector4D {
        float x, y, z, w;
    } Vector4D;

    typedef struct __declspec(align(16)) VectorAligned {
        float x, y, z, w;
    } VectorAligned;

    typedef struct QuaternionStorage {
        float x, y, z, w;
    } QuaternionStorage;

    typedef struct __declspec(align(16)) Quaternion {
        float x, y, z, w;
    } Quaternion;

    typedef struct RadianEuler {
        float x, y, z;
    } RadianEuler;

    typedef struct DegreeEuler {
        float x, y, z;
    } DegreeEuler;

    typedef struct RotationVector {
        float x, y, z;
    } RotationVector;

    typedef struct matrix3x4_t {
        float m_flMatVal[3][4];
    } matrix3x4_t;

    typedef struct __declspec(align(16)) matrix3x4a_t {
        float m_flMatVal[3][4];
    } matrix3x4a_t;

    typedef struct VMatrix {
        float m[4][4];
    } VMatrix;

    typedef struct EngineLoopState_t {
        void *m_hWnd;
        void *m_hSwapChain;
        void *m_hInputContext;
        int32_t m_nPlatWindowWidth;
        int32_t m_nPlatWindowHeight;
        int32_t m_nRenderWidth;
        int32_t m_nRenderHeight;
    } EngineLoopState_t;

    typedef struct ProjectionRect {
        Vector2D m_vMinBounds;
        Vector2D m_vMaxBounds;
    } ProjectionRect;

    typedef struct ProjectionEllipse {
        Vector2D center;
        float radius_major;
        float radius_minor;
        float rotation;
    } ProjectionEllipse;

    typedef struct __declspec(align(16)) CTransform {
        VectorAligned m_vPositionWScale;
        Quaternion m_orientation;
    } CTransform;

    typedef struct CTransformUnaligned {
        Vector m_vPosition;
        float m_flScale;
        QuaternionStorage m_orientation;
    } CTransformUnaligned;

    typedef struct AABB_t {
        Vector m_vMinBounds;
        Vector m_vMaxBounds;
    } AABB_t;

    typedef struct VPlane {
        Vector m_Normal;
        float m_Dist;
    } VPlane;

    typedef struct Rect_t {
        int x, y;
        int width, height;
    } Rect_t;

    typedef struct __declspec(align(16)) fourplanes_t {
        float nX[4], nY[4], nZ[4], dist[4];
        float xSign[4], ySign[4], zSign[4];
        float nXAbs[4], nYAbs[4], nZAbs[4];
    } fourplanes_t;

    typedef struct __declspec(align(16)) Frustum_t {
        fourplanes_t m_Planes[2];
    } Frustum_t;
]]

do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_atan2 = math.atan2
local math_deg = math.deg
local math_sqrt = math.sqrt
local math_abs = math.abs
local math_max = math.max
local math_min = math.min
local math_huge = math.huge
local string_format = string.format
local type = type

local angle = ffi_typeof "QAngle"
local vector = ffi_typeof "Vector"
local const_vector = ffi_typeof "const Vector"
local vector2_ptr = ffi_typeof "Vector2D *"

local FLT_MAX = 3.402823466e+38

local fake_up = vector(0, 0, 1)

local function sqr(x)
    return x * x
end

local function lerp(a, b, t)
    return a + (b - a) * t
end

local function clamp(x, min, max)
    return math_max(min, math_min(max, x))
end

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function angle_new(...)
    return ffi_new(angle, ...)
end

local function vector_new(...)
    return ffi_new(vector, ...)
end

local function vector_unpack(vec)
    return
        vec.x,
        vec.y,
        vec.z
end

local function vector_negate(vec)
    vec.x = -vec.x
    vec.y = -vec.y
    vec.z = -vec.z
end

local function vector_copy(src, dst)
    dst.x = src.x
    dst.y = src.y
    dst.z = src.z
end

local function vector_init(vec, ...)
    vector_copy(vector_new(...), vec)
end

-- Source 2 axis order is identity: FORWARD_AXIS = x, LEFT_AXIS = y, UP_AXIS = z
local function vector_init_flu(vec, f, l, u)
    vec.x = f or 0
    vec.y = l or 0
    vec.z = u or 0
end

local function vector_flu(f, l, u)
    return vector_new(f or 0, l or 0, u or 0)
end

local function vector_zero(vec)
    vec.x = 0
    vec.y = 0
    vec.z = 0
end

local function vector_invalidate(vec)
    local nan = 0 / 0
    vec.x = nan
    vec.y = nan
    vec.z = nan
end

local function vector_is_valid(vec)
    return is_finite(vec.x) and is_finite(vec.y) and is_finite(vec.z)
end

local function vector_lengthsqr(vec)
    return
        sqr(vec.x) +
        sqr(vec.y) +
        sqr(vec.z)
end

local function vector_length2dsqr(vec)
    return
        sqr(vec.x) +
        sqr(vec.y)
end

local function vector_length2d(vec)
    return math_sqrt(vector_length2dsqr(vec))
end

local function vector_length(vec)
    return math_sqrt(vector_lengthsqr(vec))
end

local function vector_is_zero(vec, tolerance)
    tolerance = tolerance or 0.01
    return
        vec.x > -tolerance and vec.x < tolerance and
        vec.y > -tolerance and vec.y < tolerance and
        vec.z > -tolerance and vec.z < tolerance
end

local function vector_equals_zero(vec)
    return vec.x == 0 and vec.y == 0 and vec.z == 0
end

local function vector_is_reasonable(vec, range)
    range = range or 1000000
    local lengthsqr = vector_lengthsqr(vec)
    return lengthsqr < range * range and is_finite(lengthsqr)
end

local function vector_is_length_greater_than(vec, val)
    return vector_lengthsqr(vec) > val * val
end

local function vector_is_length_less_than(vec, val)
    return vector_lengthsqr(vec) < val * val
end

local function vector_lerp(a, b, t)
    return vector_new(
        lerp(a.x, b.x, t),
        lerp(a.y, b.y, t),
        lerp(a.z, b.z, t)
    )
end

local function vector_cross(a, b)
    local ax, ay, az = vector_unpack(a)
    local bx, by, bz = vector_unpack(b)

    return vector_new(
        ay * bz - az * by,
        az * bx - ax * bz,
        ax * by - ay * bx
    )
end

local function vector_min(a, b)
    return vector_new(
        math_min(a.x, b.x),
        math_min(a.y, b.y),
        math_min(a.z, b.z)
    )
end

local function vector_max(a, b)
    return vector_new(
        math_max(a.x, b.x),
        math_max(a.y, b.y),
        math_max(a.z, b.z)
    )
end

-- self = a + b * scalar
local function vector_mul_add(vec, a, b, scalar)
    vec.x = a.x + b.x * scalar
    vec.y = a.y + b.y * scalar
    vec.z = a.z + b.z * scalar
end

local function vector_scale(vec, s)
    vec.x = vec.x * s
    vec.y = vec.y * s
    vec.z = vec.z * s
end

local function vector_scaled(vec, s)
    local result = vector_new(vec)
    vector_scale(result, s)
    return result
end

local function vector_normalize_in_place(vec)
    local length = vector_length(vec)

    -- special case zero
    if length == 0 then
        vector_init(vec)
        return 0
    end

    -- "normal" range
    vector_scale(vec, 1 / length)

    return length
end

local function vector_normalize_in_place_safe(vec, fallback)
    local length = vector_normalize_in_place(vec)
    if length == 0 then
        vector_init(vec, fallback)
    end

    return length
end

local function vector_normalized(vec)
    local norm = vector_new(vec)
    vector_normalize_in_place(norm)
    return norm
end

local function vector_normalized_safe(vec, fallback)
    local norm = vector_new(vec)
    local length = vector_normalize_in_place(norm)
    return length ~= 0 and norm or fallback
end

local function vector_to_angle(fwd, pseudo_up)
    if not pseudo_up then
        if fwd.x == 0 and fwd.y == 0 then
            return angle_new(
                fwd.z > 0 and -90 or 90,
                0,
                0
            )
        end

        return angle_new(
            math_deg(math_atan2(-fwd.z, vector_length2d(fwd))),
            math_deg(math_atan2(fwd.y, fwd.x)),
            0
        )
    end
    local left = vector_cross(pseudo_up, fwd)
    vector_normalize_in_place(left)

    local xy_dist = vector_length2d(fwd)
    if xy_dist > 0.001 then
        local up_z = left.y * fwd.x - left.x * fwd.y

        return angle_new(
            math_deg(math_atan2(-fwd.z, xy_dist)),
            math_deg(math_atan2(fwd.y, fwd.x)),
            math_deg(math_atan2(left.z, up_z))
        )
    end

    return angle_new(
        math_deg(math_atan2(-fwd.z, xy_dist)),
        math_deg(math_atan2(-left.x, left.y)),
        0
    )
end

local function vector_add(a, b)
    return vector_new(
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    )
end

local function vector_subtract(a, b)
    return vector_new(
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    )
end

local function vector_multiply(a, b)
    return vector_new(
        a.x * b.x,
        a.y * b.y,
        a.z * b.z
    )
end

local function vector_divide(a, b)
    return vector_new(
        a.x / b.x,
        a.y / b.y,
        a.z / b.z
    )
end

local function vector_equal(a, b)
    return
        a.x == b.x and
        a.y == b.y and
        a.z == b.z
end

local function vector_dot(a, b)
    return
        a.x * b.x +
        a.y * b.y +
        a.z * b.z
end

local function vector_project_onto(vec, onto)
    return vector_scaled(onto, vector_dot(vec, onto) / vector_lengthsqr(onto))
end

local function vector_flatten(vec, up)
    local n = vector_normalized(up)
    return vector_subtract(vec, vector_scaled(n, vector_dot(vec, n)))
end

local function vector_to(a, b)
    return vector_normalized(vector_subtract(b, a))
end

local function vector_dist_to(a, b)
    return vector_length(vector_subtract(a, b))
end

local function vector_dist_to_2d(a, b)
    return vector_length2d(vector_subtract(a, b))
end

local function vector_dist_to_2d_sqr(a, b)
    return vector_length2dsqr(vector_subtract(a, b))
end

local function vector_dist_to_sqr(a, b)
    return vector_lengthsqr(vector_subtract(a, b))
end

-- index (0, 1, 2) of the component with the largest magnitude
local function vector_largest_component(vec)
    local ax, ay, az = math_abs(vec.x), math_abs(vec.y), math_abs(vec.z)
    if ax > ay then
        return ax > az and 0 or 2
    end
    return ay > az and 1 or 2
end

local function vector_smallest_component(vec)
    local ax, ay, az = math_abs(vec.x), math_abs(vec.y), math_abs(vec.z)
    if ax < ay then
        return ax < az and 0 or 2
    end
    return ay < az and 1 or 2
end

local function vector_largest_component_value(vec)
    return math_max(math_abs(vec.x), math_abs(vec.y), math_abs(vec.z))
end

local function vector_smallest_component_value(vec)
    return math_min(math_abs(vec.x), math_abs(vec.y), math_abs(vec.z))
end

-- in-place view of x, y as a Vector2D, like the C++ reinterpret; keep the source alive while using it
local function vector_as_vector2d(vec)
    return ffi.cast(vector2_ptr, vec)[0]
end

-- VectorVectorsFLU: left and up for a forward direction, with the straight-up special case
local function vector_get_left_vectors(vec)
    local length = vector_length(vec)
    local fwd = length > 1e-5 and vector_scaled(vec, 1 / length) or vector_new(vec)
    local left, up
    if math_abs(fwd.x) < 1e-3 and math_abs(fwd.y) < 1e-3 then
        left = vector_new(0, 1, 0)
        up = vector_new(-fwd.z, 0, 0)
    else
        left = vector_cross(fake_up, fwd)
        vector_normalize_in_place(left)
        up = vector_cross(fwd, left)
        vector_normalize_in_place(up)
    end
    return left, up
end

local function vector_get_right_vectors(vec)
    local left, up = vector_get_left_vectors(vec)
    vector_negate(left)
    return left, up
end

local function vector_inverse_lerp(vec, a, b)
    local dir = vector_subtract(b, a)
    local div = vector_dot(dir, dir)
    if div < 0.00001 then
        return 0, dir
    else
        return (vector_dot(dir, vec) - vector_dot(dir, a)) / div, dir
    end
end

local function vector_closest_line_point(vec, a, b)
    local t, dir = vector_inverse_lerp(vec, a, b)
    t = clamp(t, 0, 1)
    vector_scale(dir, t)
    return vector_add(a, dir)
end

local function vector_ray_dist(vec, start, dir)
    return vector_length(vector_cross(dir, vector_subtract(vec, start)))
end

local function vector_to_2d_direction(vec)
    return math_deg(math_atan2(vec.y, vec.x))
end

local function vector_get_2d_direction(vec, other)
    return math_deg(math_atan2(vec.y - other.y, vec.x - other.x))
end

local function vector_get_vector_direction_2d(vec, b)
    local delta = vector_subtract(vec, b)
    delta.z = 0
    vector_normalize_in_place(delta)
    return delta
end

local function vector_is_intersect(vec, v, tolerance, ignore_z)
    local res = math_abs(vec.x - v.x) < tolerance and math_abs(vec.y - v.y) < tolerance
    if ignore_z then
        return res
    end
    return res and math_abs(vec.z - v.z) < tolerance
end

-- The C++ OffsetX subtracts the member instead of the parameter (see vector_base.hpp); this is the intent.
-- All three subtract, as the header does.
local function vector_offset_x(vec, d)
    return vector_new(vec.x - d, vec.y, vec.z)
end

local function vector_offset_y(vec, d)
    return vector_new(vec.x, vec.y - d, vec.z)
end

local function vector_offset_z(vec, d)
    return vector_new(vec.x, vec.y, vec.z - d)
end

local function vector_strval(vec)
    return string_format("%f, %f, %f", vector_unpack(vec))
end

local function vector_tostring(vec)
    return "Vector(" .. vector_strval(vec) .. ")"
end

-- LuaJIT invokes a cdata __eq for mixed operands too (vec == nil, vec == 5)
local function vector_equal_guarded(a, b)
    if not ffi_istype(vector, a) or not ffi_istype(vector, b) then
        return false
    end
    return vector_equal(a, b)
end

local vector_methods = {
    ToAngle = vector_to_angle,
    Copy = vector_copy,
    Cross = vector_cross,
    DistTo = vector_dist_to,
    DistTo2D = vector_dist_to_2d,
    DistTo2DSqr = vector_dist_to_2d_sqr,
    DistToSqr = vector_dist_to_sqr,
    Dot = vector_dot,
    Init = vector_init,
    InitFLU = vector_init_flu,
    FLU = vector_flu,
    Zero = vector_zero,
    Invalidate = vector_invalidate,
    IsValid = vector_is_valid,
    IsZero = vector_is_zero,
    EqualsZero = vector_equals_zero,
    IsReasonable = vector_is_reasonable,
    Length = vector_length,
    Length2D = vector_length2d,
    Length2DSqr = vector_length2dsqr,
    LengthSqr = vector_lengthsqr,
    IsLengthGreaterThan = vector_is_length_greater_than,
    IsLengthLessThan = vector_is_length_less_than,
    Lerp = vector_lerp,
    Min = vector_min,
    Max = vector_max,
    MulAdd = vector_mul_add,
    Negate = vector_negate,
    NormalizeInPlaceSafe = vector_normalize_in_place_safe,
    NormalizeInPlace = vector_normalize_in_place,
    NormalizedSafe = vector_normalized_safe,
    Normalized = vector_normalized,
    ProjectOnto = vector_project_onto,
    Flatten = vector_flatten,
    Scale = vector_scale,
    Scaled = vector_scaled,
    To = vector_to,
    Unpack = vector_unpack,
    LargestComponent = vector_largest_component,
    SmallestComponent = vector_smallest_component,
    LargestComponentValue = vector_largest_component_value,
    SmallestComponentValue = vector_smallest_component_value,
    AsVector2D = vector_as_vector2d,
    GetLeftVectors = vector_get_left_vectors,
    GetRightVectors = vector_get_right_vectors,
    RayDist = vector_ray_dist,
    To2DDirection = vector_to_2d_direction,
    Get2DDirection = vector_get_2d_direction,
    GetVectorDirection2D = vector_get_vector_direction_2d,
    IsIntersect = vector_is_intersect,
    OffsetX = vector_offset_x,
    OffsetY = vector_offset_y,
    OffsetZ = vector_offset_z,
    ClosestLinePoint = vector_closest_line_point,
    InverseLerp = vector_inverse_lerp,
}

local vector_mt = {
    __index = vector_methods,
    __tostring = vector_tostring,
    __eq = vector_equal_guarded,
    __add = vector_add,
    __sub = vector_subtract,
    __len = vector_length,
    __unm = function(vec)
        local result = vector_new(vec)
        vector_negate(result)
        return result
    end,
    __mul = function(a, b)
        if is_number(b) then
            return vector_scaled(a, b)
        elseif is_number(a) then
            return vector_scaled(b, a)
        end
        return vector_multiply(a, b)
    end,
    __div = function(a, b)
        if is_number(b) then
            return vector_scaled(a, 1 / b)
        end
        return vector_divide(a, b)
    end,
}

local Vector = ffi_metatype(vector, vector_mt)

vector_methods.vZero = ffi_new(const_vector, 0, 0, 0)
vector_methods.vOne = ffi_new(const_vector, 1, 1, 1)
vector_methods.vForward = ffi_new(const_vector, 1, 0, 0)
vector_methods.vLeft = ffi_new(const_vector, 0, 1, 0)
vector_methods.vUp = ffi_new(const_vector, 0, 0, 1)
vector_methods.vInvalid = ffi_new(const_vector, FLT_MAX, FLT_MAX, FLT_MAX)

return { Vector = Vector }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local string_format = string.format
local math_sqrt = math.sqrt
local math_rad = math.rad
local math_sin = math.sin
local math_cos = math.cos
local math_floor = math.floor
local math_abs = math.abs
local math_max = math.max
local math_min = math.min
local math_huge = math.huge
local type = type
local ffi_new = ffi.new

local DEGREES_TO_TURNS = 1 / 360
local FLT_MAX = 3.402823466e+38

local angle = ffi_typeof "QAngle"
local const_angle = ffi_typeof "const QAngle"
local vector = ffi_typeof "Vector"
local matrix3x4 = ffi_typeof "matrix3x4_t"
local quaternion = ffi_typeof "Quaternion"
local quaternion_storage = ffi_typeof "QuaternionStorage"

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function clamp(x, min, max)
    return math_max(min, math_min(max, x))
end

local function angle_unpack(ang)
    return
        ang.x,
        ang.y,
        ang.z
end

local function angle_new(...)
    return ffi_new(angle, ...)
end

local function angle_copy(src, dst)
    dst.x = src.x
    dst.y = src.y
    dst.z = src.z
end

local function angle_pitch(ang)
    return ang.x
end

local function angle_yaw(ang)
    return ang.y
end

local function angle_roll(ang)
    return ang.z
end

local function angle_scale(ang, s)
    ang.x = ang.x * s
    ang.y = ang.y * s
    ang.z = ang.z * s
end

local function angle_init(ang, ...)
    angle_copy(angle_new(...), ang)
end

local function angle_is_valid(ang)
    return is_finite(ang.x) and is_finite(ang.y) and is_finite(ang.z)
end

local function angle_invalidate(ang)
    local nan = 0 / 0
    ang.x = nan
    ang.y = nan
    ang.z = nan
end

local function angle_equal(a, b)
    if not a or not b then --
        return false
    end

    return
        a.x == b.x and
        a.y == b.y and
        a.z == b.z
end

local function angle_add(a, b)
    return angle_new(
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    )
end

local function angle_subtract(a, b)
    return angle_new(
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    )
end

local function angle_multiply(a, b)
    return angle_new(
        a.x * b.x,
        a.y * b.y,
        a.z * b.z
    )
end

local function angle_scaled(ang, s)
    local res = angle_new(ang)
    angle_scale(res, s)
    return res
end

local function angle_divide(a, b)
    return angle_new(
        a.x / b.x,
        a.y / b.y,
        a.z / b.z
    )
end

local function angle_normalize_degrees(degrees)
    return degrees - math_floor(degrees * DEGREES_TO_TURNS + 0.5) * 360
end

local function angle_normalize_degrees_positive(degrees)
    local normalized = angle_normalize_degrees(degrees)
    if normalized < 0 then
        normalized = normalized + 360
    end
    return normalized
end

local function angle_get_forward(ang)
    local rp, ry = math_rad(ang.x), math_rad(ang.y)
    local sp, sy = math_sin(rp), math_sin(ry)
    local cp, cy = math_cos(rp), math_cos(ry)

    return vector(
        cp * cy,
        cp * sy,
        -sp
    )
end

local function angle_get_left_vectors(ang)
    local rp, ry, rr = math_rad(ang.x), math_rad(ang.y), math_rad(ang.z)
    local sp, sy, sr = math_sin(rp), math_sin(ry), math_sin(rr)
    local cp, cy, cr = math_cos(rp), math_cos(ry), math_cos(rr)

    local forward = vector(
        cp * cy,
        cp * sy,
        -sp
    )

    local left = vector(
        sr * sp * cy + cr * -sy,
        sr * sp * sy + cr * cy,
        sr * cp
    )

    local up = vector(
        cr * sp * cy + -sr * -sy,
        cr * sp * sy + -sr * cy,
        cr * cp
    )

    return forward, left, up
end

local function angle_get_right_vectors(ang)
    local forward, left, up = angle_get_left_vectors(ang)
    left.x, left.y, left.z = -left.x, -left.y, -left.z
    return forward, left, up
end

-- QAngleToTransposeVectorsFLU: the rows of the rotation matrix instead of its columns
local function angle_get_left_vectors_transpose(ang)
    local rp, ry, rr = math_rad(ang.x), math_rad(ang.y), math_rad(ang.z)
    local sp, sy, sr = math_sin(rp), math_sin(ry), math_sin(rr)
    local cp, cy, cr = math_cos(rp), math_cos(ry), math_cos(rr)

    local forward = vector(
        cp * cy,
        sr * sp * cy + cr * -sy,
        cr * sp * cy + -sr * -sy
    )

    local left = vector(
        cp * sy,
        sr * sp * sy + cr * cy,
        cr * sp * sy + -sr * cy
    )

    local up = vector(
        -sp,
        sr * cp,
        cr * cp
    )

    return forward, left, up
end

local function angle_get_right_vectors_transpose(ang)
    local forward, left, up = angle_get_left_vectors_transpose(ang)
    left.x, left.y, left.z = -left.x, -left.y, -left.z
    return forward, left, up
end

-- rotate by the angle's matrix: the columns are forward, left and up
local function angle_rotate_vector(ang, v)
    local f, l, u = angle_get_left_vectors(ang)
    local x, y, z = v.x, v.y, v.z
    return vector(
        f.x * x + l.x * y + u.x * z,
        f.y * x + l.y * y + u.y * z,
        f.z * x + l.z * y + u.z * z
    )
end

local function angle_normalize_in_place(ang)
    ang.x = angle_normalize_degrees(ang.x)
    ang.y = angle_normalize_degrees(ang.y)
    ang.z = angle_normalize_degrees(ang.z)
end

local function angle_normalize_positive(ang)
    ang.x = angle_normalize_degrees_positive(ang.x)
    ang.y = angle_normalize_degrees_positive(ang.y)
    ang.z = angle_normalize_degrees_positive(ang.z)
end

local function angle_clamp(ang)
    ang.x = clamp(ang.x, -89, 89)
    ang.y = clamp(ang.y, -180, 180)
    ang.z = clamp(ang.z, -90, 90)
end

local function angle_is_equal(ang, other, tolerance)
    if math_abs(angle_normalize_degrees(ang.x - other.x)) > tolerance then
        return false
    end
    if math_abs(angle_normalize_degrees(ang.y - other.y)) > tolerance then
        return false
    end
    return math_abs(angle_normalize_degrees(ang.z - other.z)) <= tolerance
end

local function sqr(x)
    return x * x
end

local function angle_lengthsqr(ang)
    return sqr(ang.x) + sqr(ang.y) + sqr(ang.z)
end

local function angle_length(ang)
    return math_sqrt(angle_lengthsqr(ang))
end

local function angle_normalized(ang)
    local norm = angle_new(ang)
    angle_normalize_in_place(norm)
    return norm
end

local function angle_normalize(ang)
    if is_number(ang) then
        return angle_normalize_degrees(ang)
    end
    angle_normalize_in_place(ang)
end

local function angle_negate(ang)
    ang.x = -ang.x
    ang.y = -ang.y
    ang.z = -ang.z
end

local function angle_negated(ang)
    local res = angle_new(ang)
    angle_negate(res)
    return res
end

-- conversions dispatch through the target ctype's __new, attached by the later scripts
local function angle_to_matrix(ang)
    return matrix3x4(ang)
end

local function angle_to_quaternion(ang)
    return quaternion(ang)
end

local function angle_to_quaternion_storage(ang)
    return quaternion_storage(ang)
end

local function angle_strval(ang)
    return string_format("%f, %f, %f", angle_unpack(ang))
end

local function angle_tostring(ang)
    return "QAngle(" .. angle_strval(ang) .. ")"
end

-- LuaJIT invokes a cdata __eq for mixed operands too (ang == nil, ang == 5)
local function angle_equal_guarded(a, b)
    if not ffi_istype(angle, a) or not ffi_istype(angle, b) then
        return false
    end
    return angle_equal(a, b)
end

local angle_methods = {
    Copy = angle_copy,
    Pitch = angle_pitch,
    Yaw = angle_yaw,
    Roll = angle_roll,
    Init = angle_init,
    IsValid = angle_is_valid,
    Invalidate = angle_invalidate,
    Normalize = angle_normalize,
    NormalizePositive = angle_normalize_positive,
    Normalized = angle_normalized,
    Clamp = angle_clamp,
    IsEqual = angle_is_equal,
    Unpack = angle_unpack,
    GetForward = angle_get_forward,
    GetLeftVectors = angle_get_left_vectors,
    GetRightVectors = angle_get_right_vectors,
    GetLeftVectorsTranspose = angle_get_left_vectors_transpose,
    GetRightVectorsTranspose = angle_get_right_vectors_transpose,
    RotateVector = angle_rotate_vector,
    ToMatrix = angle_to_matrix,
    ToQuaternion = angle_to_quaternion,
    ToQuaternionStorage = angle_to_quaternion_storage,
    Length = angle_length,
    LengthSqr = angle_lengthsqr,
    Negate = angle_negate,
}

local angle_mt = {
    __index = angle_methods,
    __tostring = angle_tostring,
    __eq = angle_equal_guarded,
    __add = angle_add,
    __sub = angle_subtract,
    __unm = angle_negated,
    __mul = function(a, b)
        if is_number(b) then
            return angle_scaled(a, b)
        elseif is_number(a) then
            return angle_scaled(b, a)
        end
        return angle_multiply(a, b)
    end,
    __div = function(a, b)
        if is_number(b) then
            return angle_scaled(a, 1 / b)
        end
        return angle_divide(a, b)
    end
}

local QAngle = ffi_metatype(angle, angle_mt)

angle_methods.vZero = ffi_new(const_angle, 0, 0, 0)
angle_methods.vInvalid = ffi_new(const_angle, FLT_MAX, FLT_MAX, FLT_MAX)

return { QAngle = QAngle }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_sqrt = math.sqrt
local math_atan2 = math.atan2
local math_deg = math.deg
local math_abs = math.abs
local math_max = math.max
local math_min = math.min
local math_huge = math.huge
local string_format = string.format
local type = type

local vector = ffi_typeof "Vector"
local vector2 = ffi_typeof "Vector2D"
local const_vector2 = ffi_typeof "const Vector2D"

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function lerp(a, b, t)
    return a + (b - a) * t
end

local function sqr(x)
    return x * x
end

local function vector_new(...)
    return ffi_new(vector, ...)
end

local function vector2_unpack(vec)
    return vec.x, vec.y
end

local function vector2_new(...)
    return ffi_new(vector2, ...)
end

local function vector2_copy(src, dst)
    dst.x, dst.y = src.x, src.y
end

local function vector2_scale(vec, s)
    vec.x, vec.y = vec.x * s, vec.y * s
end

local function vector2_lengthsqr(vec)
    return sqr(vec.x) + sqr(vec.y)
end

local function vector2_length(vec)
    return math_sqrt(vector2_lengthsqr(vec))
end

local function vector2_dot(a, b)
    return a.x * b.x + a.y * b.y
end

local function vector2_cross(a, b)
    return a.x * b.y - a.y * b.x
end

local function vector2_equal(a, b)
    return a.x == b.x and a.y == b.y
end

local function vector2_init(vec, ...)
    vector2_copy(vector2_new(...), vec)
end

local function vector2_zero(vec)
    vec.x, vec.y = 0, 0
end

local function vector2_is_zero(vec, tolerance)
    tolerance = tolerance or 0.01
    return vec.x > -tolerance and vec.x < tolerance and vec.y > -tolerance and vec.y < tolerance
end

local function vector2_is_valid(vec)
    return is_finite(vec.x) and is_finite(vec.y)
end

local function vector2_negate(vec)
    vec.x, vec.y = -vec.x, -vec.y
end

-- self = a + b * scalar
local function vector2_mul_add(vec, a, b, scalar)
    vec.x, vec.y = a.x + b.x * scalar, a.y + b.y * scalar
end

local function vector2_min(a, b)
    return vector2_new(math_min(a.x, b.x), math_min(a.y, b.y))
end

local function vector2_max(a, b)
    return vector2_new(math_max(a.x, b.x), math_max(a.y, b.y))
end

-- the component (signed) with the larger magnitude, as in the header
local function vector2_largest_component_value(vec)
    if math_abs(vec.x) > math_abs(vec.y) then
        return vec.x
    end
    return vec.y
end

local function vector2_is_length_greater_than(vec, val)
    return vector2_lengthsqr(vec) > val * val
end

local function vector2_is_length_less_than(vec, val)
    return vector2_lengthsqr(vec) < val * val
end

local function vector2_add(a, b)
    return vector2_new(
        a.x + b.x,
        a.y + b.y
    )
end

local function vector2_subtract(a, b)
    return vector2_new(a.x - b.x, a.y - b.y)
end

local function vector2_multiply(a, b)
    return vector2_new(a.x * b.x, a.y * b.y)
end

local function vector2_divide(a, b)
    return vector2_new(a.x / b.x, a.y / b.y)
end

local function vector2_scaled(vec, s)
    local res = vector2_new(vec)
    vector2_scale(res, s)
    return res
end

local function vector2_normalize_in_place(vec)
    local length = vector2_length(vec)
    if length ~= 0 then
        vector2_scale(vec, 1 / length)
    else
        vector2_init(vec)
    end
    return length
end

local function vector2_normalize_in_place_safe(vec, fallback)
    local length = vector2_normalize_in_place(vec)
    if length == 0 then
        vector2_copy(fallback, vec)
    end
    return length
end

local function vector2_normalized(vec)
    local res = vector2_new(vec)
    vector2_normalize_in_place(res)
    return res
end

local function vector2_normalized_safe(vec, fallback)
    local res = vector2_new(vec)
    local length = vector2_normalize_in_place(res)
    if length == 0 then
        return vector2_new(fallback)
    end
    return res
end

local function vector2_as_vector(vec, z)
    return vector_new(vec.x, vec.y, z)
end

local function vector2_dist_to(a, b)
    return vector2_length(vector2_subtract(a, b))
end

local function vector2_dist_to_sqr(a, b)
    return vector2_lengthsqr(vector2_subtract(a, b))
end

local function vector2_lerp(a, b, t)
    return vector2_new(
        lerp(a.x, b.x, t),
        lerp(a.y, b.y, t)
    )
end

local function vector2_to_2d_direction(vec)
    return math_deg(math_atan2(vec.y, vec.x))
end

local function vector2_strval(vec)
    return string_format("%f, %f", vector2_unpack(vec))
end

local function vector2_tostring(vec)
    return "Vector2D(" .. vector2_strval(vec) .. ")"
end

-- LuaJIT invokes a cdata __eq for mixed operands too (vec == nil, vec == 5)
local function vector2_equal_guarded(a, b)
    if not ffi_istype(vector2, a) or not ffi_istype(vector2, b) then
        return false
    end
    return vector2_equal(a, b)
end

local vector2_methods = {
    Unpack = vector2_unpack,
    Copy = vector2_copy,
    Init = vector2_init,
    Zero = vector2_zero,
    IsZero = vector2_is_zero,
    IsValid = vector2_is_valid,
    Negate = vector2_negate,
    MulAdd = vector2_mul_add,
    Min = vector2_min,
    Max = vector2_max,
    LargestComponentValue = vector2_largest_component_value,
    IsLengthGreaterThan = vector2_is_length_greater_than,
    IsLengthLessThan = vector2_is_length_less_than,
    AsVector = vector2_as_vector,
    Cross = vector2_cross,
    DistTo = vector2_dist_to,
    DistToSqr = vector2_dist_to_sqr,
    Dot = vector2_dot,
    Length = vector2_length,
    LengthSqr = vector2_lengthsqr,
    Lerp = vector2_lerp,
    NormalizeInPlace = vector2_normalize_in_place,
    NormalizeInPlaceSafe = vector2_normalize_in_place_safe,
    Normalized = vector2_normalized,
    NormalizedSafe = vector2_normalized_safe,
    Scale = vector2_scale,
    Scaled = vector2_scaled,
    To2DDirection = vector2_to_2d_direction,
}

local vector2_mt = {
    __index = vector2_methods,
    __tostring = vector2_tostring,
    __eq = vector2_equal_guarded,
    __add = vector2_add,
    __sub = vector2_subtract,
    __len = vector2_length,
    __unm = function(vec)
        return vector2_new(-vec.x, -vec.y)
    end,
    __mul = function(a, b)
        if is_number(b) then
            return vector2_scaled(a, b)
        elseif is_number(a) then
            return vector2_scaled(b, a)
        end
        return vector2_multiply(a, b)
    end,
    __div = function(a, b)
        if is_number(b) then
            return vector2_scaled(a, 1 / b)
        end
        return vector2_divide(a, b)
    end,
}

local Vector2D = ffi_metatype(vector2, vector2_mt)

vector2_methods.vZero = ffi_new(const_vector2, 0, 0)
vector2_methods.vOne = ffi_new(const_vector2, 1, 1)

return { Vector2D = Vector2D }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_typeof = ffi.typeof
local ffi_new = ffi.new
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_floor = math.floor
local math_min = math.min
local math_max = math.max
local string_format = string.format

local color = ffi_typeof "Color"

local function lerp(a, b, t)
    return a + (b - a) * t
end

local function color_new(...)
    return ffi_new(color, ...)
end

local function color_unpack(col)
    return col.r, col.g, col.b, col.a
end

local function round(x)
    return math_floor(x + 0.5)
end

local function clamp(x, min, max)
    return math_max(min, math_min(max, x))
end

local function normalize_byte(byte)
    return clamp(round(byte), 0, 255)
end

local function color_lerp(a, b, t)
    return color_new(
        normalize_byte(lerp(a.r, b.r, t)),
        normalize_byte(lerp(a.g, b.g, t)),
        normalize_byte(lerp(a.b, b.b, t)),
        normalize_byte(lerp(a.a, b.a, t))
    )
end

local function color_hex(col)
    return string_format("%02X%02X%02X%02X", color_unpack(col))
end

local function color_equal(a, b)
    return a.r == b.r and a.g == b.g and a.b == b.b and a.a == b.a
end

local function color_strval(col)
    return string_format("%d, %d, %d, %d", color_unpack(col))
end

local function color_tostring(col)
    return "Color(" .. color_strval(col) .. ")"
end

-- LuaJIT invokes a cdata __eq for mixed operands too (col == nil, col == 5)
local function color_equal_guarded(a, b)
    if not ffi_istype(color, a) or not ffi_istype(color, b) then
        return false
    end
    return color_equal(a, b)
end

local color_methods = {
    Unpack = color_unpack,
    Lerp = color_lerp,
    Hex = color_hex,
}

-- Color(r, g, b) is opaque: an omitted alpha reads as 255, not the zero ffi.new would give.
-- Table and Color arguments keep plain ffi.new semantics.
local function color_construct(ct, r, g, b, a)
    if r == nil or type(r) == "number" then
        return ffi_new(ct, r or 0, g or 0, b or 0, a == nil and 255 or a)
    end
    return ffi_new(ct, r)
end

local color_mt = {
    __new = color_construct,
    __index = color_methods,
    __tostring = color_tostring,
    __eq = color_equal_guarded,
}

return { Color = ffi_metatype(color, color_mt) }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_sqrt = math.sqrt
local math_abs = math.abs
local math_max = math.max
local math_min = math.min
local math_huge = math.huge
local string_format = string.format
local type = type
local error = error

local vector = ffi_typeof "Vector"
local vector_aligned = ffi_typeof "VectorAligned"

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function sqr(x)
    return x * x
end

local function aligned_new(x, y, z, w)
    return ffi_new(vector_aligned, x, y, z, w)
end

-- Vector operands contribute w = 0 so mixed arithmetic keeps the aligned lane semantics
local function lanes(v)
    if ffi_istype(vector_aligned, v) then
        return v.x, v.y, v.z, v.w
    end
    return v.x, v.y, v.z, 0
end

local function aligned_unpack(vec)
    return vec.x, vec.y, vec.z, vec.w
end

local function aligned_copy(src, dst)
    dst.x, dst.y, dst.z, dst.w = src.x, src.y, src.z, src.w
end

local function aligned_init(vec, x, y, z)
    vec.x, vec.y, vec.z, vec.w = x or 0, y or 0, z or 0, 0
end

local function aligned_init_zero(vec)
    vec.x, vec.y, vec.z, vec.w = 0, 0, 0, 0
end

local function aligned_is_valid(vec)
    return is_finite(vec.x) and is_finite(vec.y) and is_finite(vec.z)
end

local function aligned_lengthsqr(vec)
    return sqr(vec.x) + sqr(vec.y) + sqr(vec.z)
end

local function aligned_lengthsqr_2d(vec)
    return sqr(vec.x) + sqr(vec.y)
end

local function aligned_length(vec)
    return math_sqrt(aligned_lengthsqr(vec))
end

local function aligned_length_2d(vec)
    return math_sqrt(aligned_lengthsqr_2d(vec))
end

local function aligned_length_4d(vec)
    return math_sqrt(sqr(vec.x) + sqr(vec.y) + sqr(vec.z) + sqr(vec.w))
end

local function aligned_normalize_in_place(vec)
    local length = aligned_length(vec)
    if length == 0 then
        vec.x, vec.y, vec.z = 0, 0, 0
        return 0
    end
    local inv = 1 / length
    vec.x, vec.y, vec.z = vec.x * inv, vec.y * inv, vec.z * inv
    return length
end

local function aligned_normalize_in_place_safe(vec, fallback)
    local length = aligned_normalize_in_place(vec)
    if length == 0 then
        vec.x, vec.y, vec.z = fallback.x, fallback.y, fallback.z
    end
    return length
end

local function aligned_normalized(vec)
    local norm = ffi_new(vector_aligned, vec)
    aligned_normalize_in_place(norm)
    return norm
end

local function aligned_normalized_safe(vec, fallback)
    local norm = ffi_new(vector_aligned, vec)
    local length = aligned_normalize_in_place(norm)
    if length == 0 then
        return ffi_new(vector_aligned, fallback)
    end
    return norm
end

local function aligned_normalize_in_place_2d(vec)
    local length = aligned_length_2d(vec)
    if length == 0 then
        vec.x, vec.y = 0, 0
        return 0
    end
    local inv = 1 / length
    vec.x, vec.y = vec.x * inv, vec.y * inv
    return length
end

local function aligned_normalize_in_place_safe_2d(vec, fallback)
    local length = aligned_normalize_in_place_2d(vec)
    if length == 0 then
        vec.x, vec.y = fallback.x, fallback.y
    end
    return length
end

local function aligned_normalized_2d(vec)
    local norm = ffi_new(vector_aligned, vec)
    aligned_normalize_in_place_2d(norm)
    return norm
end

local function aligned_normalized_safe_2d(vec, fallback)
    local norm = ffi_new(vector_aligned, vec)
    local length = aligned_normalize_in_place_2d(norm)
    if length == 0 then
        return ffi_new(vector_aligned, fallback)
    end
    return norm
end

local function aligned_dot(a, b)
    return a.x * b.x + a.y * b.y + a.z * b.z
end

local function aligned_dot_2d(a, b)
    return a.x * b.x + a.y * b.y
end

local function aligned_cross(a, b)
    return aligned_new(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x,
        0
    )
end

local function aligned_abs(vec)
    return aligned_new(math_abs(vec.x), math_abs(vec.y), math_abs(vec.z), math_abs(vec.w))
end

local function aligned_min(a, b)
    local bx, by, bz, bw = lanes(b)
    return aligned_new(math_min(a.x, bx), math_min(a.y, by), math_min(a.z, bz), math_min(a.w, bw))
end

local function aligned_max(a, b)
    local bx, by, bz, bw = lanes(b)
    return aligned_new(math_max(a.x, bx), math_max(a.y, by), math_max(a.z, bz), math_max(a.w, bw))
end

local function aligned_as_vector(vec)
    return ffi_new(vector, vec.x, vec.y, vec.z)
end

local function aligned_largest_component_value(vec)
    return math_max(math_abs(vec.x), math_abs(vec.y), math_abs(vec.z))
end

local function aligned_smallest_component_value(vec)
    return math_min(math_abs(vec.x), math_abs(vec.y), math_abs(vec.z))
end

local function within(x, tolerance)
    return x > -tolerance and x < tolerance
end

local function aligned_is_zero(vec, tolerance)
    tolerance = tolerance or 0.01
    return within(vec.x, tolerance) and within(vec.y, tolerance) and within(vec.z, tolerance)
end

local function aligned_is_zero_2d(vec, tolerance)
    tolerance = tolerance or 0.01
    return within(vec.x, tolerance) and within(vec.y, tolerance)
end

local function aligned_is_zero_4d(vec, tolerance)
    tolerance = tolerance or 0.01
    return aligned_is_zero(vec, tolerance) and within(vec.w, tolerance)
end

local function aligned_equals_zero(vec)
    return vec.x == 0 and vec.y == 0 and vec.z == 0
end

local function aligned_equals_zero_2d(vec)
    return vec.x == 0 and vec.y == 0
end

local function aligned_equals_zero_4d(vec)
    return aligned_equals_zero(vec) and vec.w == 0
end

local function aligned_equal(a, b)
    return a.x == b.x and a.y == b.y and a.z == b.z
end

local function aligned_is_equal_2d(a, b)
    return a.x == b.x and a.y == b.y
end

local function aligned_is_equal_4d(a, b)
    return aligned_equal(a, b) and a.w == b.w
end

local function aligned_is_approximately_equal(a, b, tolerance)
    tolerance = tolerance or 0.01
    return within(a.x - b.x, tolerance) and within(a.y - b.y, tolerance) and within(a.z - b.z, tolerance)
end

local function aligned_is_approximately_equal_2d(a, b, tolerance)
    tolerance = tolerance or 0.01
    return within(a.x - b.x, tolerance) and within(a.y - b.y, tolerance)
end

local function aligned_is_approximately_equal_4d(a, b, tolerance)
    tolerance = tolerance or 0.01
    return aligned_is_approximately_equal(a, b, tolerance) and within(a.w - b.w, tolerance)
end

local function aligned_is_approximately_zero(vec, tolerance)
    return aligned_is_zero(vec, tolerance or 0.0001)
end

local function aligned_is_approximately_zero_2d(vec, tolerance)
    return aligned_is_zero_2d(vec, tolerance or 0.0001)
end

local function aligned_is_approximately_zero_4d(vec, tolerance)
    return aligned_is_zero_4d(vec, tolerance or 0.0001)
end

local function aligned_add(a, b)
    local ax, ay, az, aw = lanes(a)
    local bx, by, bz, bw = lanes(b)
    return aligned_new(ax + bx, ay + by, az + bz, aw + bw)
end

local function aligned_subtract(a, b)
    local ax, ay, az, aw = lanes(a)
    local bx, by, bz, bw = lanes(b)
    return aligned_new(ax - bx, ay - by, az - bz, aw - bw)
end

local function aligned_scaled(vec, s)
    return aligned_new(vec.x * s, vec.y * s, vec.z * s, vec.w * s)
end

local function aligned_multiply(a, b)
    if is_number(b) then
        return aligned_scaled(a, b)
    elseif is_number(a) then
        return aligned_scaled(b, a)
    end
    local ax, ay, az, aw = lanes(a)
    local bx, by, bz, bw = lanes(b)
    return aligned_new(ax * bx, ay * by, az * bz, aw * bw)
end

local function aligned_divide(a, b)
    if is_number(b) then
        return aligned_scaled(a, 1 / b)
    end
    local ax, ay, az, aw = lanes(a)
    local bx, by, bz, bw = lanes(b)
    return aligned_new(ax / bx, ay / by, az / bz, aw / bw)
end

local function aligned_negated(vec)
    return aligned_new(-vec.x, -vec.y, -vec.z, -vec.w)
end

local function aligned_tostring(vec)
    return string_format("VectorAligned(%f, %f, %f, %f)", aligned_unpack(vec))
end

-- LuaJIT invokes a cdata __eq for mixed operands too (vec == nil, vec == 5)
local function aligned_equal_guarded(a, b)
    if not ffi_istype(vector_aligned, a) or not ffi_istype(vector_aligned, b) then
        return false
    end
    return aligned_equal(a, b)
end

local function aligned_construct(ct, a, b, c, d)
    if a == nil then
        return ffi_new(ct)
    elseif is_number(a) then
        return ffi_new(ct, a, b or 0, c or 0, d or 0)
    elseif ffi_istype(vector_aligned, a) then
        return ffi_new(ct, a)
    elseif ffi_istype(vector, a) then
        return ffi_new(ct, a.x, a.y, a.z, 0)
    end
    error("VectorAligned: expected numbers, Vector or VectorAligned", 2)
end

local aligned_methods = {
    Unpack = aligned_unpack,
    Copy = aligned_copy,
    Init = aligned_init,
    InitZero = aligned_init_zero,
    IsValid = aligned_is_valid,
    Length = aligned_length,
    Length2D = aligned_length_2d,
    Length4D = aligned_length_4d,
    LengthSqr = aligned_lengthsqr,
    LengthSqr2D = aligned_lengthsqr_2d,
    NormalizeInPlace = aligned_normalize_in_place,
    NormalizeInPlaceSafe = aligned_normalize_in_place_safe,
    Normalized = aligned_normalized,
    NormalizedSafe = aligned_normalized_safe,
    NormalizeInPlace2D = aligned_normalize_in_place_2d,
    NormalizeInPlaceSafe2D = aligned_normalize_in_place_safe_2d,
    Normalized2D = aligned_normalized_2d,
    NormalizedSafe2D = aligned_normalized_safe_2d,
    Dot = aligned_dot,
    Dot2D = aligned_dot_2d,
    Cross = aligned_cross,
    Abs = aligned_abs,
    Min = aligned_min,
    Max = aligned_max,
    AsVector = aligned_as_vector,
    AsVector3D = aligned_as_vector,
    LargestComponentValue = aligned_largest_component_value,
    SmallestComponentValue = aligned_smallest_component_value,
    IsZero = aligned_is_zero,
    IsZero2D = aligned_is_zero_2d,
    IsZero4D = aligned_is_zero_4d,
    EqualsZero = aligned_equals_zero,
    EqualsZero2D = aligned_equals_zero_2d,
    EqualsZero4D = aligned_equals_zero_4d,
    IsEqual2D = aligned_is_equal_2d,
    IsEqual4D = aligned_is_equal_4d,
    IsApproximatelyEqual = aligned_is_approximately_equal,
    IsApproximatelyEqual2D = aligned_is_approximately_equal_2d,
    IsApproximatelyEqual4D = aligned_is_approximately_equal_4d,
    IsApproximatelyZero = aligned_is_approximately_zero,
    IsApproximatelyZero2D = aligned_is_approximately_zero_2d,
    IsApproximatelyZero4D = aligned_is_approximately_zero_4d,
}

local aligned_mt = {
    __new = aligned_construct,
    __index = aligned_methods,
    __tostring = aligned_tostring,
    __eq = aligned_equal_guarded,
    __add = aligned_add,
    __sub = aligned_subtract,
    __mul = aligned_multiply,
    __div = aligned_divide,
    __unm = aligned_negated,
    __len = aligned_length,
}

local VectorAligned = ffi_metatype(vector_aligned, aligned_mt)

local const_aligned = ffi_typeof "const VectorAligned"

local function const_new(x, y, z)
    return ffi_new(const_aligned, x, y, z, 0)
end

aligned_methods.vZero = const_new(0, 0, 0)
aligned_methods.vOne = const_new(1, 1, 1)
aligned_methods.vNegativeOne = const_new(-1, -1, -1)
aligned_methods.vForward = const_new(1, 0, 0)
aligned_methods.vBackward = const_new(-1, 0, 0)
aligned_methods.vLeft = const_new(0, 1, 0)
aligned_methods.vRight = const_new(0, -1, 0)
aligned_methods.vUp = const_new(0, 0, 1)
aligned_methods.vDown = const_new(0, 0, -1)

return { VectorAligned = VectorAligned }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_sqrt = math.sqrt
local math_abs = math.abs
local math_max = math.max
local math_min = math.min
local math_rad = math.rad
local math_deg = math.deg
local math_sin = math.sin
local math_cos = math.cos
local math_atan2 = math.atan2
local math_huge = math.huge
local string_format = string.format
local type = type
local error = error

local vector = ffi_typeof "Vector"
local angle = ffi_typeof "QAngle"
local quaternion = ffi_typeof "Quaternion"
local quaternion_storage = ffi_typeof "QuaternionStorage"
local radian_euler = ffi_typeof "RadianEuler"
local ctransform = ffi_typeof "CTransform"
local aabb = ffi_typeof "AABB_t"
local vplane = ffi_typeof "VPlane"

-- (mins, maxs) methods also accept one AABB_t and then return one
local function with_aabb(fn)
    return function(self, a, b)
        if b == nil and ffi_istype(aabb, a) then
            return ffi_new(aabb, fn(self, a.m_vMinBounds, a.m_vMaxBounds))
        end
        return fn(self, a, b)
    end
end
local matrix3x4 = ffi_typeof "matrix3x4_t"
local matrix3x4a = ffi_typeof "matrix3x4a_t"

local FORWARD_AXIS, LEFT_AXIS, UP_AXIS, ORIGIN = 0, 1, 2, 3

local MatrixAxisType_t = {
    FORWARD_AXIS = 0,
    LEFT_AXIS = 1,
    UP_AXIS = 2,
    X_AXIS = 0,
    Y_AXIS = 1,
    Z_AXIS = 2,
    ORIGIN = 3,
    PROJECTIVE = 3,
}

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function is_matrix(value)
    return ffi_istype(matrix3x4, value) or ffi_istype(matrix3x4a, value)
end

local function is_quaternion(value)
    return ffi_istype(quaternion, value) or ffi_istype(quaternion_storage, value)
end

local function vector_new(x, y, z)
    return ffi_new(vector, x, y, z)
end

-- Both matrix ctypes share one method table; results take the ctype of the receiver
local function build(ct, name)
    local function matrix_new()
        return ffi_new(ct)
    end

    local function matrix_set_to_identity(mat)
        local m = mat.m_flMatVal
        m[0][0], m[0][1], m[0][2], m[0][3] = 1, 0, 0, 0
        m[1][0], m[1][1], m[1][2], m[1][3] = 0, 1, 0, 0
        m[2][0], m[2][1], m[2][2], m[2][3] = 0, 0, 1, 0
    end

    local function matrix_set_to_zero(mat)
        local m = mat.m_flMatVal
        for r = 0, 2 do
            m[r][0], m[r][1], m[r][2], m[r][3] = 0, 0, 0, 0
        end
    end

    local function matrix_invalidate(mat)
        local nan = 0 / 0
        local m = mat.m_flMatVal
        for r = 0, 2 do
            m[r][0], m[r][1], m[r][2], m[r][3] = nan, nan, nan, nan
        end
    end

    local function matrix_is_valid(mat)
        local m = mat.m_flMatVal
        for r = 0, 2 do
            local row = m[r]
            if not (is_finite(row[0]) and is_finite(row[1]) and is_finite(row[2]) and is_finite(row[3])) then
                return false
            end
        end
        return true
    end

    local function matrix_copy(src, dst)
        local s, d = src.m_flMatVal, dst.m_flMatVal
        for r = 0, 2 do
            d[r][0], d[r][1], d[r][2], d[r][3] = s[r][0], s[r][1], s[r][2], s[r][3]
        end
    end

    local function matrix_init_values(mat, m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23)
        local m = mat.m_flMatVal
        m[0][0], m[0][1], m[0][2], m[0][3] = m00, m01, m02, m03
        m[1][0], m[1][1], m[1][2], m[1][3] = m10, m11, m12, m13
        m[2][0], m[2][1], m[2][2], m[2][3] = m20, m21, m22, m23
    end

    local function matrix_init_xyz(mat, x_axis, y_axis, z_axis, origin)
        matrix_init_values(mat,
            x_axis.x, y_axis.x, z_axis.x, origin.x,
            x_axis.y, y_axis.y, z_axis.y, origin.y,
            x_axis.z, y_axis.z, z_axis.z, origin.z)
    end

    -- Source 2 maps forward/left/up onto x/y/z, so FLU and XYZ share one layout
    local matrix_init_flu = matrix_init_xyz

    local function matrix_init_from_qangles(mat, ang, position)
        local rp, ry, rr = math_rad(ang.x), math_rad(ang.y), math_rad(ang.z)
        local sp, sy, sr = math_sin(rp), math_sin(ry), math_sin(rr)
        local cp, cy, cr = math_cos(rp), math_cos(ry), math_cos(rr)
        local m = mat.m_flMatVal

        m[0][0] = cp * cy
        m[1][0] = cp * sy
        m[2][0] = -sp
        m[0][1] = sr * sp * cy + cr * -sy
        m[1][1] = sr * sp * sy + cr * cy
        m[2][1] = sr * cp
        m[0][2] = cr * sp * cy + -sr * -sy
        m[1][2] = cr * sp * sy + -sr * cy
        m[2][2] = cr * cp

        if position then
            m[0][3], m[1][3], m[2][3] = position.x, position.y, position.z
        else
            m[0][3], m[1][3], m[2][3] = 0, 0, 0
        end
    end

    local function matrix_init_from_radian_euler(mat, euler, position)
        matrix_init_from_qangles(mat, ffi_new(angle, math_deg(euler.y), math_deg(euler.z), math_deg(euler.x)), position)
    end

    local function matrix_init_from_quaternion(mat, q, position)
        local x, y, z, w = q.x, q.y, q.z, q.w
        local xx, yy, zz = x * x, y * y, z * z
        local xy, xz, yz = x * y, x * z, y * z
        local wx, wy, wz = w * x, w * y, w * z
        local m = mat.m_flMatVal

        m[0][0] = 1 - 2 * (yy + zz)
        m[0][1] = 2 * (xy - wz)
        m[0][2] = 2 * (xz + wy)
        m[1][0] = 2 * (xy + wz)
        m[1][1] = 1 - 2 * (xx + zz)
        m[1][2] = 2 * (yz - wx)
        m[2][0] = 2 * (xz - wy)
        m[2][1] = 2 * (yz + wx)
        m[2][2] = 1 - 2 * (xx + yy)

        if position then
            m[0][3], m[1][3], m[2][3] = position.x, position.y, position.z
        else
            m[0][3], m[1][3], m[2][3] = 0, 0, 0
        end
    end

    local function matrix_init_from_diagonal(mat, diagonal)
        matrix_set_to_identity(mat)
        local m = mat.m_flMatVal
        m[0][0], m[1][1], m[2][2] = diagonal.x, diagonal.y, diagonal.z
    end

    local function matrix_init_from_ctransform(mat, transform)
        matrix_init_from_quaternion(mat, transform.m_orientation, transform.m_vPositionWScale)
        local scale = transform.m_vPositionWScale.w
        if scale ~= 1 then
            local m = mat.m_flMatVal
            for r = 0, 2 do
                m[r][0], m[r][1], m[r][2] = m[r][0] * scale, m[r][1] * scale, m[r][2] * scale
            end
        end
    end

    local function matrix_get_column(mat, column)
        local m = mat.m_flMatVal
        return vector_new(m[0][column], m[1][column], m[2][column])
    end

    local function matrix_set_column(mat, v, column)
        local m = mat.m_flMatVal
        m[0][column], m[1][column], m[2][column] = v.x, v.y, v.z
    end

    local function matrix_get_origin(mat)
        return matrix_get_column(mat, ORIGIN)
    end

    local function matrix_set_origin(mat, origin)
        matrix_set_column(mat, origin, ORIGIN)
    end

    local function matrix_get_forward(mat)
        return matrix_get_column(mat, FORWARD_AXIS)
    end

    local function matrix_get_left(mat)
        return matrix_get_column(mat, LEFT_AXIS)
    end

    local function matrix_get_up(mat)
        return matrix_get_column(mat, UP_AXIS)
    end

    local function matrix_get_basis_vectors_flu(mat)
        return matrix_get_forward(mat), matrix_get_left(mat), matrix_get_up(mat)
    end

    local function matrix_get_row(mat, row)
        local r = mat.m_flMatVal[row]
        return vector_new(r[0], r[1], r[2])
    end

    local function matrix_set_row(mat, row, v)
        local r = mat.m_flMatVal[row]
        r[0], r[1], r[2] = v.x, v.y, v.z
    end

    local function matrix_scale_upper_3x3(mat, scale)
        local m = mat.m_flMatVal
        for r = 0, 2 do
            m[r][0], m[r][1], m[r][2] = m[r][0] * scale, m[r][1] * scale, m[r][2] * scale
        end
    end

    local function matrix_rotate_vector(mat, v)
        local m = mat.m_flMatVal
        local x, y, z = v.x, v.y, v.z
        return vector_new(
            m[0][0] * x + m[0][1] * y + m[0][2] * z,
            m[1][0] * x + m[1][1] * y + m[1][2] * z,
            m[2][0] * x + m[2][1] * y + m[2][2] * z)
    end

    local function matrix_transform_vector(mat, v)
        local m = mat.m_flMatVal
        local x, y, z = v.x, v.y, v.z
        return vector_new(
            m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3],
            m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3],
            m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3])
    end

    local function matrix_rotate_vector_by_inverse(mat, v)
        local m = mat.m_flMatVal
        local x, y, z = v.x, v.y, v.z
        return vector_new(
            m[0][0] * x + m[1][0] * y + m[2][0] * z,
            m[0][1] * x + m[1][1] * y + m[2][1] * z,
            m[0][2] * x + m[1][2] * y + m[2][2] * z)
    end

    local function matrix_transform_vector_by_inverse(mat, v)
        local m = mat.m_flMatVal
        local x, y, z = v.x - m[0][3], v.y - m[1][3], v.z - m[2][3]
        return vector_new(
            m[0][0] * x + m[1][0] * y + m[2][0] * z,
            m[0][1] * x + m[1][1] * y + m[2][1] * z,
            m[0][2] * x + m[1][2] * y + m[2][2] * z)
    end

    -- extents stay positive/symmetric: each output lane is the abs-weighted sum of a row
    local function matrix_rotate_extents(mat, extents)
        local m = mat.m_flMatVal
        local x, y, z = extents.x, extents.y, extents.z
        return vector_new(
            math_abs(m[0][0] * x) + math_abs(m[0][1] * y) + math_abs(m[0][2] * z),
            math_abs(m[1][0] * x) + math_abs(m[1][1] * y) + math_abs(m[1][2] * z),
            math_abs(m[2][0] * x) + math_abs(m[2][1] * y) + math_abs(m[2][2] * z))
    end

    local function matrix_rotate_extents_by_inverse(mat, extents)
        local m = mat.m_flMatVal
        local x, y, z = extents.x, extents.y, extents.z
        return vector_new(
            math_abs(m[0][0] * x) + math_abs(m[1][0] * y) + math_abs(m[2][0] * z),
            math_abs(m[0][1] * x) + math_abs(m[1][1] * y) + math_abs(m[2][1] * z),
            math_abs(m[0][2] * x) + math_abs(m[1][2] * y) + math_abs(m[2][2] * z))
    end

    local function aabb_center_extents(mins, maxs)
        local center = vector_new((mins.x + maxs.x) * 0.5, (mins.y + maxs.y) * 0.5, (mins.z + maxs.z) * 0.5)
        local extents = vector_new(maxs.x - center.x, maxs.y - center.y, maxs.z - center.z)
        return center, extents
    end

    local function aabb_from_center_extents(center, extents)
        return
            vector_new(center.x - extents.x, center.y - extents.y, center.z - extents.z),
            vector_new(center.x + extents.x, center.y + extents.y, center.z + extents.z)
    end

    local function matrix_transform_aabb(mat, mins, maxs)
        local center, extents = aabb_center_extents(mins, maxs)
        return aabb_from_center_extents(matrix_transform_vector(mat, center), matrix_rotate_extents(mat, extents))
    end

    local function matrix_transform_aabb_by_inverse(mat, mins, maxs)
        local center, extents = aabb_center_extents(mins, maxs)
        return aabb_from_center_extents(
            matrix_transform_vector_by_inverse(mat, center),
            matrix_rotate_extents_by_inverse(mat, extents))
    end

    local function matrix_rotate_aabb(mat, mins, maxs)
        local center, extents = aabb_center_extents(mins, maxs)
        return aabb_from_center_extents(matrix_rotate_vector(mat, center), matrix_rotate_extents(mat, extents))
    end

    local function matrix_rotate_aabb_by_inverse(mat, mins, maxs)
        local center, extents = aabb_center_extents(mins, maxs)
        return aabb_from_center_extents(
            matrix_rotate_vector_by_inverse(mat, center),
            matrix_rotate_extents_by_inverse(mat, extents))
    end

    local function matrix_get_orthogonality_error(mat)
        local m = mat.m_flMatVal
        return math_abs(m[0][0] * m[0][1] + m[1][0] * m[1][1] + m[2][0] * m[2][1])
            + math_abs(m[0][1] * m[0][2] + m[1][1] * m[1][2] + m[2][1] * m[2][2])
            + math_abs(m[0][2] * m[0][0] + m[1][2] * m[1][0] + m[2][2] * m[2][0])
    end

    local function matrix_get_determinant(mat)
        local m = mat.m_flMatVal
        return m[0][0] * (m[1][1] * m[2][2] - m[2][1] * m[1][2])
            - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
            + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0])
    end

    local function matrix_get_trace(mat)
        local m = mat.m_flMatVal
        return m[0][0] + m[1][1] + m[2][2]
    end

    local function matrix_transposed(mat)
        local m = mat.m_flMatVal
        local out = matrix_new()
        matrix_init_values(out,
            m[0][0], m[1][0], m[2][0], 0,
            m[0][1], m[1][1], m[2][1], 0,
            m[0][2], m[1][2], m[2][2], 0)
        return out
    end

    -- inverse of a translation+rotation matrix: transpose the 3x3, carry the origin through it
    local function matrix_inverse_tr(mat)
        local m = mat.m_flMatVal
        local tx, ty, tz = m[0][3], m[1][3], m[2][3]
        local out = matrix_new()
        matrix_init_values(out,
            m[0][0], m[1][0], m[2][0], -(m[0][0] * tx + m[1][0] * ty + m[2][0] * tz),
            m[0][1], m[1][1], m[2][1], -(m[0][1] * tx + m[1][1] * ty + m[2][1] * tz),
            m[0][2], m[1][2], m[2][2], -(m[0][2] * tx + m[1][2] * ty + m[2][2] * tz))
        return out
    end

    local function matrix_concat(a, b)
        local p, q = a.m_flMatVal, b.m_flMatVal
        local out = matrix_new()
        local o = out.m_flMatVal
        for r = 0, 2 do
            local pr = p[r]
            local p0, p1, p2, p3 = pr[0], pr[1], pr[2], pr[3]
            local orow = o[r]
            orow[0] = p0 * q[0][0] + p1 * q[1][0] + p2 * q[2][0]
            orow[1] = p0 * q[0][1] + p1 * q[1][1] + p2 * q[2][1]
            orow[2] = p0 * q[0][2] + p1 * q[1][2] + p2 * q[2][2]
            orow[3] = p0 * q[0][3] + p1 * q[1][3] + p2 * q[2][3] + p3
        end
        return out
    end

    local function matrix_add(a, b)
        local p, q = a.m_flMatVal, b.m_flMatVal
        local out = matrix_new()
        local o = out.m_flMatVal
        for r = 0, 2 do
            o[r][0], o[r][1], o[r][2], o[r][3] = p[r][0] + q[r][0], p[r][1] + q[r][1], p[r][2] + q[r][2], p[r][3] + q[r][3]
        end
        return out
    end

    local function matrix_subtract(a, b)
        local p, q = a.m_flMatVal, b.m_flMatVal
        local out = matrix_new()
        local o = out.m_flMatVal
        for r = 0, 2 do
            o[r][0], o[r][1], o[r][2], o[r][3] = p[r][0] - q[r][0], p[r][1] - q[r][1], p[r][2] - q[r][2], p[r][3] - q[r][3]
        end
        return out
    end

    local function matrix_equal(a, b)
        local p, q = a.m_flMatVal, b.m_flMatVal
        for r = 0, 2 do
            if p[r][0] ~= q[r][0] or p[r][1] ~= q[r][1] or p[r][2] ~= q[r][2] or p[r][3] ~= q[r][3] then
                return false
            end
        end
        return true
    end

    local function matrix_is_equal_to(a, b, tolerance)
        tolerance = tolerance or 1e-5
        local p, q = a.m_flMatVal, b.m_flMatVal
        for r = 0, 2 do
            for c = 0, 3 do
                if math_abs(p[r][c] - q[r][c]) > tolerance then
                    return false
                end
            end
        end
        return true
    end

    -- MatrixQuaternion: branch on the trace, pick the largest diagonal term as the pivot
    local function matrix_to_quaternion(mat)
        local m = mat.m_flMatVal
        local m00, m01, m02 = m[0][0], m[0][1], m[0][2]
        local m10, m11, m12 = m[1][0], m[1][1], m[1][2]
        local m20, m21, m22 = m[2][0], m[2][1], m[2][2]
        local tr = m00 + m11 + m22
        local h

        if tr < 0 then
            if m22 > m00 then
                if m22 > m11 then
                    h = math_sqrt((m22 - (m00 + m11)) + 1)
                    local z = 0.5 * h
                    h = 0.5 / h
                    return ffi_new(quaternion, (m20 + m02) * h, (m12 + m21) * h, z, (m10 - m01) * h)
                end
            elseif m11 <= m00 then
                h = math_sqrt((m00 - (m11 + m22)) + 1)
                local x = 0.5 * h
                h = 0.5 / h
                return ffi_new(quaternion, x, (m01 + m10) * h, (m20 + m02) * h, (m21 - m12) * h)
            end
            h = math_sqrt((m11 - (m22 + m00)) + 1)
            local y = 0.5 * h
            h = 0.5 / h
            return ffi_new(quaternion, (m01 + m10) * h, y, (m12 + m21) * h, (m02 - m20) * h)
        end

        h = math_sqrt(tr + 1)
        local w = 0.5 * h
        h = 0.5 / h
        return ffi_new(quaternion, (m21 - m12) * h, (m02 - m20) * h, (m10 - m01) * h, w)
    end

    local function matrix_to_qangle(mat)
        local m = mat.m_flMatVal
        local fx, fy, fz = m[0][0], m[1][0], m[2][0]
        local lx, ly, lz = m[0][1], m[1][1], m[2][1]
        local up_z = m[2][2]

        local xy_dist = math_sqrt(fx * fx + fy * fy)
        if xy_dist > 0.001 then
            return ffi_new(angle,
                math_deg(math_atan2(-fz, xy_dist)),
                math_deg(math_atan2(fy, fx)),
                math_deg(math_atan2(lz, up_z)))
        end
        return ffi_new(angle,
            math_deg(math_atan2(-fz, xy_dist)),
            math_deg(math_atan2(-lx, ly)),
            0)
    end

    -- MatrixNormalize: divide each basis column by its length; returns the per-axis scale
    local function matrix_normalize(mat, out)
        local m = mat.m_flMatVal
        local sx = math_sqrt(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0])
        local sy = math_sqrt(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1])
        local sz = math_sqrt(m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2])
        local ix = sx ~= 0 and 1 / sx or 1
        local iy = sy ~= 0 and 1 / sy or 1
        local iz = sz ~= 0 and 1 / sz or 1
        local o = out.m_flMatVal
        for r = 0, 2 do
            o[r][0], o[r][1], o[r][2], o[r][3] = m[r][0] * ix, m[r][1] * iy, m[r][2] * iz, m[r][3]
        end
        return vector_new(sx, sy, sz)
    end

    local function matrix_to_ctransform(mat)
        local norm = matrix_new()
        local scale = matrix_normalize(mat, norm)
        local q = matrix_to_quaternion(norm)
        local m = norm.m_flMatVal
        local out = ffi_new(ctransform)
        out.m_orientation = q
        local p = out.m_vPositionWScale
        p.x, p.y, p.z, p.w = m[0][3], m[1][3], m[2][3], math_max(math_abs(scale.x), math_abs(scale.y), math_abs(scale.z))
        return out
    end

    -- MatrixTransformPlane: n' = R n, d' = d (n'.n') + n'.t
    local function matrix_transform_plane(mat, plane)
        local n = matrix_rotate_vector(mat, plane.m_Normal)
        local m = mat.m_flMatVal
        local dist = plane.m_Dist * (n.x * n.x + n.y * n.y + n.z * n.z) + n.x * m[0][3] + n.y * m[1][3] + n.z * m[2][3]
        return ffi_new(vplane, n, dist)
    end

    -- MatrixITransformPlane: n' = R^T n, d' = d - n.t
    local function matrix_transform_plane_by_inverse(mat, plane)
        local pn = plane.m_Normal
        local m = mat.m_flMatVal
        local n = matrix_rotate_vector_by_inverse(mat, pn)
        return ffi_new(vplane, n, plane.m_Dist - (pn.x * m[0][3] + pn.y * m[1][3] + pn.z * m[2][3]))
    end

    local function matrix_tostring(mat)
        local m = mat.m_flMatVal
        return string_format("%s(%f, %f, %f, %f | %f, %f, %f, %f | %f, %f, %f, %f)", name,
            m[0][0], m[0][1], m[0][2], m[0][3],
            m[1][0], m[1][1], m[1][2], m[1][3],
            m[2][0], m[2][1], m[2][2], m[2][3])
    end

    local function matrix_equal_guarded(a, b)
        if not is_matrix(a) or not is_matrix(b) then
            return false
        end
        return matrix_equal(a, b)
    end

    local function matrix_multiply(a, b)
        if is_matrix(b) then
            return matrix_concat(a, b)
        end
        return matrix_transform_vector(a, b)
    end

    local function matrix_construct(ct, a, b, c, d, ...)
        local mat = ffi_new(ct)
        if a == nil then
            matrix_set_to_identity(mat)
        elseif is_number(a) then
            matrix_init_values(mat, a, b, c, d, ...)
        elseif is_matrix(a) then
            matrix_copy(a, mat)
        elseif is_quaternion(a) then
            matrix_init_from_quaternion(mat, a, b)
        elseif ffi_istype(ctransform, a) then
            matrix_init_from_ctransform(mat, a)
        elseif ffi_istype(angle, a) then
            matrix_init_from_qangles(mat, a, b)
        elseif ffi_istype(vector, a) then
            matrix_init_xyz(mat, a, b, c, d)
        else
            error(name .. ": expected 12 numbers, three axes and an origin, a quaternion, a QAngle, a CTransform or a matrix", 2)
        end
        return mat
    end

    local methods = {
        Copy = matrix_copy,
        Init = matrix_init_values,
        InitXYZ = matrix_init_xyz,
        InitFLU = matrix_init_flu,
        InitFromQAngles = matrix_init_from_qangles,
        InitFromRadianEuler = matrix_init_from_radian_euler,
        InitFromQuaternion = matrix_init_from_quaternion,
        InitFromCTransform = matrix_init_from_ctransform,
        InitFromDiagonal = matrix_init_from_diagonal,
        SetToZero = matrix_set_to_zero,
        SetToIdentity = matrix_set_to_identity,
        Invalidate = matrix_invalidate,
        IsValid = matrix_is_valid,
        GetOrigin = matrix_get_origin,
        SetOrigin = matrix_set_origin,
        GetColumn = matrix_get_column,
        SetColumn = matrix_set_column,
        GetForward = matrix_get_forward,
        GetLeft = matrix_get_left,
        GetUp = matrix_get_up,
        GetRow = matrix_get_row,
        SetRow = matrix_set_row,
        GetBasisVectorsFLU = matrix_get_basis_vectors_flu,
        ToQuaternion = matrix_to_quaternion,
        ToQAngle = matrix_to_qangle,
        ToCTransform = matrix_to_ctransform,
        ScaleUpper3x3Matrix = matrix_scale_upper_3x3,
        TransformVector = matrix_transform_vector,
        RotateVector = matrix_rotate_vector,
        TransformVectorByInverse = matrix_transform_vector_by_inverse,
        RotateVectorByInverse = matrix_rotate_vector_by_inverse,
        RotateExtents = matrix_rotate_extents,
        TransformAABB = with_aabb(matrix_transform_aabb),
        TransformAABBByInverse = with_aabb(matrix_transform_aabb_by_inverse),
        RotateAABB = with_aabb(matrix_rotate_aabb),
        RotateAABBByInverse = with_aabb(matrix_rotate_aabb_by_inverse),
        GetOrthogonalityError = matrix_get_orthogonality_error,
        GetDeterminant = matrix_get_determinant,
        GetTrace = matrix_get_trace,
        Transposed = matrix_transposed,
        InverseTR = matrix_inverse_tr,
        IsEqualTo = matrix_is_equal_to,
        TransformPlane = matrix_transform_plane,
        TransformPlaneByInverse = matrix_transform_plane_by_inverse,
    }

    local mt = {
        __new = matrix_construct,
        __index = methods,
        __tostring = matrix_tostring,
        __eq = matrix_equal_guarded,
        __add = matrix_add,
        __sub = matrix_subtract,
        __mul = matrix_multiply,
    }

    return ffi_metatype(ct, mt)
end

local matrix3x4_t = build(matrix3x4, "matrix3x4_t")
local matrix3x4a_t = build(matrix3x4a, "matrix3x4a_t")

return {
    matrix3x4_t = matrix3x4_t,
    matrix3x4a_t = matrix3x4a_t,
    MatrixAxisType_t = MatrixAxisType_t,
}

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_sqrt = math.sqrt
local math_abs = math.abs
local math_sin = math.sin
local math_cos = math.cos
local math_acos = math.acos
local math_rad = math.rad
local math_deg = math.deg
local math_max = math.max
local math_min = math.min
local math_huge = math.huge
local string_format = string.format
local type = type
local error = error

local vector = ffi_typeof "Vector"
local vector_aligned = ffi_typeof "VectorAligned"
local angle = ffi_typeof "QAngle"
local quaternion = ffi_typeof "Quaternion"
local quaternion_storage = ffi_typeof "QuaternionStorage"
local radian_euler = ffi_typeof "RadianEuler"
local degree_euler = ffi_typeof "DegreeEuler"
local rotation_vector = ffi_typeof "RotationVector"
local matrix3x4 = ffi_typeof "matrix3x4_t"
local matrix3x4a = ffi_typeof "matrix3x4a_t"
local aabb = ffi_typeof "AABB_t"

-- (mins, maxs) methods also accept one AABB_t and then return one
local function with_aabb(fn)
    return function(self, a, b)
        if b == nil and ffi_istype(aabb, a) then
            return ffi_new(aabb, fn(self, a.m_vMinBounds, a.m_vMaxBounds))
        end
        return fn(self, a, b)
    end
end

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function is_quaternion(value)
    return ffi_istype(quaternion, value) or ffi_istype(quaternion_storage, value)
end

local function is_vector(value)
    return ffi_istype(vector, value) or ffi_istype(vector_aligned, value)
end

local function clamp(x, min, max)
    return math_max(min, math_min(max, x))
end

local function vector_new(x, y, z)
    return ffi_new(vector, x, y, z)
end

-- same-typed output for a Vector or VectorAligned input
local function vector_like(v, x, y, z)
    if ffi_istype(vector_aligned, v) then
        return ffi_new(vector_aligned, x, y, z, 0)
    end
    return ffi_new(vector, x, y, z)
end

-- AngleQuaternion: half-angle products of QAngle pitch (x), yaw (y), roll (z)
local function angle_to_quaternion_components(ang)
    local hp, hy, hr = math_rad(ang.x) * 0.5, math_rad(ang.y) * 0.5, math_rad(ang.z) * 0.5
    local sp, sy, sr = math_sin(hp), math_sin(hy), math_sin(hr)
    local cp, cy, cr = math_cos(hp), math_cos(hy), math_cos(hr)

    local srXcp, crXsp = sr * cp, cr * sp
    local crXcp, srXsp = cr * cp, sr * sp

    return
        srXcp * cy - crXsp * sy,
        crXsp * cy + srXcp * sy,
        crXcp * sy - srXsp * cy,
        crXcp * cy + srXsp * sy
end

-- RadianEuler/DegreeEuler are axis-aligned (x roll, y pitch, z yaw); QAngle is pitch, yaw, roll
local function radian_euler_to_angle(euler)
    return ffi_new(angle, math_deg(euler.y), math_deg(euler.z), math_deg(euler.x))
end

local function degree_euler_to_angle(euler)
    return ffi_new(angle, euler.y, euler.z, euler.x)
end

-- v' = v + 2w(q x v) + 2 q x (q x v)
local function rotate_components(qx, qy, qz, qw, x, y, z)
    local tx = 2 * (qy * z - qz * y)
    local ty = 2 * (qz * x - qx * z)
    local tz = 2 * (qx * y - qy * x)
    return
        x + qw * tx + (qy * tz - qz * ty),
        y + qw * ty + (qz * tx - qx * tz),
        z + qw * tz + (qx * ty - qy * tx)
end

local function rotate_components_by_inverse(qx, qy, qz, qw, x, y, z)
    local tx = 2 * (y * qz - z * qy)
    local ty = 2 * (z * qx - x * qz)
    local tz = 2 * (x * qy - y * qx)
    return
        x + qw * tx + (ty * qz - tz * qy),
        y + qw * ty + (tz * qx - tx * qz),
        z + qw * tz + (tx * qy - ty * qx)
end

-- Hamilton product p * q
local function mult_components(px, py, pz, pw, qx, qy, qz, qw)
    return
        pw * qx + px * qw + py * qz - pz * qy,
        pw * qy - px * qz + py * qw + pz * qx,
        pw * qz + px * qy - py * qx + pz * qw,
        pw * qw - px * qx - py * qy - pz * qz
end

-- Both quaternion ctypes share one implementation; results take the ctype of the receiver
local function build(ct, name, matrix_ct)
    local function q_new(x, y, z, w)
        return ffi_new(ct, x, y, z, w)
    end

    local function q_unpack(q)
        return q.x, q.y, q.z, q.w
    end

    local function q_copy(src, dst)
        dst.x, dst.y, dst.z, dst.w = src.x, src.y, src.z, src.w
    end

    local function q_init(q, a, b, c, d)
        if is_vector(a) then
            q.x, q.y, q.z, q.w = a.x, a.y, a.z, b
        else
            q.x, q.y, q.z, q.w = a or 0, b or 0, c or 0, d or 0
        end
    end

    local function q_is_valid(q)
        return is_finite(q.x) and is_finite(q.y) and is_finite(q.z) and is_finite(q.w)
    end

    local function q_invalidate(q)
        local nan = 0 / 0
        q.x, q.y, q.z, q.w = nan, nan, nan, nan
    end

    local function q_imaginary_part(q)
        return vector_new(q.x, q.y, q.z)
    end

    local function q_real_part(q)
        return q.w
    end

    local function q_lengthsqr(q)
        return q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w
    end

    local function q_length(q)
        return math_sqrt(q_lengthsqr(q))
    end

    local function q_dot(a, b)
        return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w
    end

    -- zero length falls back to identity, like the SIMD SafeDivide path
    local function q_normalize(q)
        local length = q_length(q)
        if length == 0 then
            q.x, q.y, q.z, q.w = 0, 0, 0, 1
            return 0
        end
        local inv = 1 / length
        q.x, q.y, q.z, q.w = q.x * inv, q.y * inv, q.z * inv, q.w * inv
        return length
    end

    local function q_normalized(q)
        local out = ffi_new(ct, q)
        q_normalize(out)
        return out
    end

    local function q_is_normalized(q, tolerance)
        return math_abs(q_length(q) - 1) < (tolerance or 1e-6)
    end

    local function q_conjugate(q)
        return q_new(-q.x, -q.y, -q.z, q.w)
    end

    local function q_inverse(q)
        local lengthsqr = q_lengthsqr(q)
        if lengthsqr == 0 then
            return q_new(0, 0, 0, 1)
        end
        local inv = 1 / lengthsqr
        return q_new(-q.x * inv, -q.y * inv, -q.z * inv, q.w * inv)
    end

    local function q_rotate_vector(q, v)
        return vector_like(v, rotate_components(q.x, q.y, q.z, q.w, v.x, v.y, v.z))
    end

    local function q_rotate_vector_by_inverse(q, v)
        return vector_like(v, rotate_components_by_inverse(q.x, q.y, q.z, q.w, v.x, v.y, v.z))
    end

    local function q_get_forward(q)
        return vector_new(rotate_components(q.x, q.y, q.z, q.w, 1, 0, 0))
    end

    local function q_get_left(q)
        return vector_new(rotate_components(q.x, q.y, q.z, q.w, 0, 1, 0))
    end

    local function q_get_up(q)
        return vector_new(rotate_components(q.x, q.y, q.z, q.w, 0, 0, 1))
    end

    local function q_get_axis(q)
        local x, y, z = q.x, q.y, q.z
        local length = math_sqrt(x * x + y * y + z * z)
        if length == 0 then
            return vector_new(0, 0, 1)
        end
        local inv = 1 / length
        return vector_new(x * inv, y * inv, z * inv)
    end

    -- w is cos(half angle); the C++ header calls cos where acos is meant
    local function q_get_angle_degrees(q)
        local degrees = math_deg(math_acos(clamp(q.w, -1, 1)) * 2)
        if degrees > 180 then
            degrees = degrees - 360
        end
        return degrees
    end

    local function q_get_axis_angle(q)
        return q_get_axis(q), math_acos(clamp(q.w, -1, 1)) * 2
    end

    local function q_set_axis_angle(q, axis, radians)
        local half = radians * 0.5
        local s = math_sin(half)
        q.x, q.y, q.z, q.w = axis.x * s, axis.y * s, axis.z * s, math_cos(half)
    end

    local function q_to_matrix(q, origin)
        return matrix_ct(q, origin)
    end

    local function q_to_qangle(q)
        return q_to_matrix(q):ToQAngle()
    end

    local function q_to_radian_euler(q)
        local ang = q_to_qangle(q)
        return ffi_new(radian_euler, math_rad(ang.z), math_rad(ang.x), math_rad(ang.y))
    end

    local function q_to_degree_euler(q)
        local ang = q_to_qangle(q)
        return ffi_new(degree_euler, ang.z, ang.x, ang.y)
    end

    local function q_to_rotation_vector(q)
        local axis = q_get_axis(q)
        local degrees = q_get_angle_degrees(q)
        return ffi_new(rotation_vector, axis.x * degrees, axis.y * degrees, axis.z * degrees)
    end

    local function q_to_quaternion(q)
        return ffi_new(quaternion, q.x, q.y, q.z, q.w)
    end

    local function q_to_quaternion_storage(q)
        return ffi_new(quaternion_storage, q.x, q.y, q.z, q.w)
    end

    -- abs-weighted projection of the extents onto the inverse rotation's basis
    local function extents_through(qx, qy, qz, qw, extents)
        local ex, ey, ez = extents.x, extents.y, extents.z
        local fx, fy, fz = rotate_components(qx, qy, qz, qw, 1, 0, 0)
        local lx, ly, lz = rotate_components(qx, qy, qz, qw, 0, 1, 0)
        local ux, uy, uz = rotate_components(qx, qy, qz, qw, 0, 0, 1)
        return
            math_abs(ex * fx) + math_abs(ey * fy) + math_abs(ez * fz),
            math_abs(ex * lx) + math_abs(ey * ly) + math_abs(ez * lz),
            math_abs(ex * ux) + math_abs(ey * uy) + math_abs(ez * uz)
    end

    local function inverse_components(q)
        local x, y, z, w = -q.x, -q.y, -q.z, q.w
        local length = math_sqrt(x * x + y * y + z * z + w * w)
        if length == 0 then
            return 0, 0, 0, 1
        end
        local inv = 1 / length
        return x * inv, y * inv, z * inv, w * inv
    end

    local function q_rotate_extents(q, extents)
        local ix, iy, iz, iw = inverse_components(q)
        return vector_like(extents, extents_through(ix, iy, iz, iw, extents))
    end

    local function rotate_aabb(qx, qy, qz, qw, ix, iy, iz, iw, mins, maxs)
        local cx, cy, cz = (mins.x + maxs.x) * 0.5, (mins.y + maxs.y) * 0.5, (mins.z + maxs.z) * 0.5
        local extents = vector_new(maxs.x - cx, maxs.y - cy, maxs.z - cz)
        local wx, wy, wz = rotate_components(qx, qy, qz, qw, cx, cy, cz)
        local ex, ey, ez = extents_through(ix, iy, iz, iw, extents)
        return vector_new(wx - ex, wy - ey, wz - ez), vector_new(wx + ex, wy + ey, wz + ez)
    end

    local function q_rotate_aabb(q, mins, maxs)
        local ix, iy, iz, iw = inverse_components(q)
        return rotate_aabb(q.x, q.y, q.z, q.w, ix, iy, iz, iw, mins, maxs)
    end

    local function q_rotate_aabb_by_inverse(q, mins, maxs)
        local ix, iy, iz, iw = inverse_components(q)
        return rotate_aabb(ix, iy, iz, iw, q.x, q.y, q.z, q.w, mins, maxs)
    end

    local function q_add(a, b)
        return q_new(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w)
    end

    local function q_subtract(a, b)
        return q_new(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w)
    end

    local function q_scaled(q, s)
        return q_new(q.x * s, q.y * s, q.z * s, q.w * s)
    end

    local function q_multiply(a, b)
        if is_number(b) then
            return q_scaled(a, b)
        elseif is_number(a) then
            return q_scaled(b, a)
        elseif is_vector(b) then
            return q_rotate_vector(a, b)
        end
        return q_new(mult_components(a.x, a.y, a.z, a.w, b.x, b.y, b.z, b.w))
    end

    local function q_divide(q, s)
        return q_scaled(q, 1 / s)
    end

    local function q_negated(q)
        return q_new(-q.x, -q.y, -q.z, -q.w)
    end

    local function q_equal(a, b)
        return a.x == b.x and a.y == b.y and a.z == b.z and a.w == b.w
    end

    -- LuaJIT invokes a cdata __eq for mixed operands too (q == nil, q == 5)
    local function q_equal_guarded(a, b)
        if not is_quaternion(a) or not is_quaternion(b) then
            return false
        end
        return q_equal(a, b)
    end

    local function q_tostring(q)
        return string_format("%s(%f, %f, %f, %f)", name, q_unpack(q))
    end

    local function q_from_axis_angle(axis, degrees)
        local q = ffi_new(ct)
        q_set_axis_angle(q, axis, math_rad(degrees))
        return q
    end

    local function q_from_qangle(ang)
        return q_new(angle_to_quaternion_components(ang))
    end

    local function q_construct(ct_, a, b, c, d)
        if a == nil then
            return ffi_new(ct_)
        elseif is_number(a) then
            return ffi_new(ct_, a, b or 0, c or 0, d or 0)
        elseif is_quaternion(a) then
            return ffi_new(ct_, a.x, a.y, a.z, a.w)
        elseif is_vector(a) then
            return ffi_new(ct_, a.x, a.y, a.z, b)
        elseif ffi_istype(angle, a) then
            return ffi_new(ct_, angle_to_quaternion_components(a))
        elseif ffi_istype(radian_euler, a) then
            return ffi_new(ct_, angle_to_quaternion_components(radian_euler_to_angle(a)))
        elseif ffi_istype(degree_euler, a) then
            return ffi_new(ct_, angle_to_quaternion_components(degree_euler_to_angle(a)))
        end
        error(name .. ": expected numbers, imaginary Vector and real part, QAngle, RadianEuler, DegreeEuler or a quaternion", 2)
    end

    local methods = {
        Unpack = q_unpack,
        Copy = q_copy,
        Init = q_init,
        IsValid = q_is_valid,
        Invalidate = q_invalidate,
        ImaginaryPart = q_imaginary_part,
        RealPart = q_real_part,
        Length = q_length,
        LengthSqr = q_lengthsqr,
        Dot = q_dot,
        Normalize = q_normalize,
        Normalized = q_normalized,
        IsNormalized = q_is_normalized,
        Conjugate = q_conjugate,
        Inverse = q_inverse,
        RotateVector = q_rotate_vector,
        RotateVectorByInverse = q_rotate_vector_by_inverse,
        RotateExtents = q_rotate_extents,
        RotateAABB = with_aabb(q_rotate_aabb),
        RotateAABBByInverse = with_aabb(q_rotate_aabb_by_inverse),
        GetForward = q_get_forward,
        GetLeft = q_get_left,
        GetUp = q_get_up,
        GetAxis = q_get_axis,
        GetAngleDegrees = q_get_angle_degrees,
        GetAxisAngle = q_get_axis_angle,
        SetAxisAngle = q_set_axis_angle,
        ToMatrix = q_to_matrix,
        ToQAngle = q_to_qangle,
        ToRadianEuler = q_to_radian_euler,
        ToDegreeEuler = q_to_degree_euler,
        ToRotationVector = q_to_rotation_vector,
        ToQuaternion = q_to_quaternion,
        ToQuaternionStorage = q_to_quaternion_storage,
        FromAxisAngle = q_from_axis_angle,
        FromQAngle = q_from_qangle,
    }

    local mt = {
        __new = q_construct,
        __index = methods,
        __tostring = q_tostring,
        __eq = q_equal_guarded,
        __add = q_add,
        __sub = q_subtract,
        __mul = q_multiply,
        __div = q_divide,
        __unm = q_negated,
    }

    local bound = ffi_metatype(ct, mt)
    local const_ct = ffi_typeof("const $", ct)
    methods.qIdentity = ffi_new(const_ct, 0, 0, 0, 1)
    methods.qZero = ffi_new(const_ct, 0, 0, 0, 0)
    return bound
end

local Quaternion = build(quaternion, "Quaternion", matrix3x4a)
local QuaternionStorage = build(quaternion_storage, "QuaternionStorage", matrix3x4)

return {
    Quaternion = Quaternion,
    QuaternionStorage = QuaternionStorage,
}

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_abs = math.abs
local math_frexp = math.frexp
local math_sqrt = math.sqrt
local math_huge = math.huge
local string_format = string.format
local type = type
local error = error

local vector = ffi_typeof "Vector"
local vector_aligned = ffi_typeof "VectorAligned"
local angle = ffi_typeof "QAngle"
local quaternion = ffi_typeof "Quaternion"
local quaternion_storage = ffi_typeof "QuaternionStorage"
local matrix3x4 = ffi_typeof "matrix3x4_t"
local matrix3x4a = ffi_typeof "matrix3x4a_t"
local ctransform = ffi_typeof "CTransform"
local ctransform_unaligned = ffi_typeof "CTransformUnaligned"
local aabb = ffi_typeof "AABB_t"
local float4 = ffi_typeof "float[4]"
local float_type = ffi_typeof "float"
local FLT_EPSILON = 1.1920928955078125e-7

-- (mins, maxs) methods also accept one AABB_t and then return one
local function with_aabb(fn)
    return function(self, a, b)
        if b == nil and ffi_istype(aabb, a) then
            return ffi_new(aabb, fn(self, a.m_vMinBounds, a.m_vMaxBounds))
        end
        return fn(self, a, b)
    end
end

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function is_vector(value)
    return ffi_istype(vector, value) or ffi_istype(vector_aligned, value)
end

local function is_quaternion(value)
    return ffi_istype(quaternion, value) or ffi_istype(quaternion_storage, value)
end

local function is_matrix(value)
    return ffi_istype(matrix3x4, value) or ffi_istype(matrix3x4a, value)
end

local function vector_new(x, y, z)
    return ffi_new(vector, x, y, z)
end

local function float32(value)
    return tonumber(ffi_new(float_type, value))
end

-- DPPS rounds the four products and sums them as (x + y) + (z + w).
local function squared_length_float32(work)
    work[0], work[1], work[2], work[3] = work[0] * work[0], work[1] * work[1], work[2] * work[2], work[3] * work[3]
    work[0], work[2] = work[0] + work[1], work[2] + work[3]
    work[0] = work[0] + work[2]
    return work[0]
end

local function align_orientation_float32(a, b, work)
    work[0], work[1], work[2], work[3] = a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w
    local minus = squared_length_float32(work)
    work[0], work[1], work[2], work[3] = a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w
    if minus > squared_length_float32(work) then
        return ffi_new(quaternion, -b.x, -b.y, -b.z, -b.w)
    end
    return b
end

local function multiply_orientation_float32(a, b, work)
    local product = ffi_new(quaternion, a.w * b.x, a.w * b.y, a.w * b.z, a.w * b.w)
    work[0], work[1], work[2], work[3] = a.x * b.w, a.x * b.z, a.x * b.y, a.x * b.x
    product.x, product.y, product.z, product.w = product.x + work[0], product.y - work[1], product.z + work[2], product.w - work[3]
    work[0], work[1], work[2], work[3] = a.y * b.z, a.y * b.w, a.y * b.x, a.y * b.y
    product.x, product.y, product.z, product.w = product.x + work[0], product.y + work[1], product.z - work[2], product.w - work[3]
    work[0], work[1], work[2], work[3] = a.z * b.y, a.z * b.x, a.z * b.w, a.z * b.z
    product.x, product.y, product.z, product.w = product.x - work[0], product.y + work[1], product.z + work[2], product.w - work[3]
    work[0], work[1], work[2], work[3] = product.x, product.y, product.z, product.w
    local length = float32(math_sqrt(squared_length_float32(work)))
    if length == 0 then
        product.x, product.y, product.z, product.w = 0, 0, 0, 1
    else
        product.x, product.y, product.z, product.w = product.x / length, product.y / length, product.z / length, product.w / length
    end
    return product
end

-- Transform equality aligns mantissas but does not amplify tolerance near zero.
local function floats_are_equal(f1, f2, tolerance)
    local frac1, exp1 = math_frexp(f1)
    local frac2, exp2 = math_frexp(f2)
    if exp1 < exp2 then
        exp1, exp2 = exp2, exp1
        frac1, frac2 = frac2, frac1
    end
    if exp1 <= -18 then
        return true
    end
    if exp1 ~= exp2 then
        frac2 = float32(frac2 / 2 ^ (exp1 - exp2))
    end
    return math_abs(float32(frac1 - frac2)) <= tolerance
end

local function quaternions_are_equal(a, b, tolerance)
    if floats_are_equal(a.x, b.x, tolerance) and floats_are_equal(a.y, b.y, tolerance)
        and floats_are_equal(a.z, b.z, tolerance) and floats_are_equal(a.w, b.w, tolerance) then
        return true
    end
    return floats_are_equal(a.x, -b.x, tolerance) and floats_are_equal(a.y, -b.y, tolerance)
        and floats_are_equal(a.z, -b.z, tolerance) and floats_are_equal(a.w, -b.w, tolerance)
end

-- QuaternionLookAt: orthonormalise the reference up against forward, build FLU, convert
local function quaternion_look_at(forward, reference_up)
    local fwd = vector(forward):Normalized()
    local ratio = fwd:Dot(reference_up)
    local up = (vector(reference_up) - fwd * ratio):Normalized()
    local right = fwd:Cross(up):Normalized()
    return matrix3x4(fwd, -right, up, vector_new(0, 0, 0)):ToQuaternion()
end

local function quaternion_from_forward_vector(forward)
    if forward.y == 0 and forward.x == 0 then
        if forward.z > 0 then
            return quaternion_look_at(forward, vector_new(-1, 0, 0))
        end
        return quaternion_look_at(forward, vector_new(1, 0, 0))
    end
    return quaternion_look_at(forward, vector_new(0, 0, 1))
end

local function set_orientation(t, q)
    local o = t.m_orientation
    o.x, o.y, o.z, o.w = q.x, q.y, q.z, q.w
end

local function set_position_and_scale(t, v, scale)
    local p = t.m_vPositionWScale
    p.x, p.y, p.z, p.w = v.x, v.y, v.z, scale
end

local function t_copy(src, dst)
    set_position_and_scale(dst, src.m_vPositionWScale, src.m_vPositionWScale.w)
    set_orientation(dst, src.m_orientation)
end

local function t_is_valid(t)
    local p, o = t.m_vPositionWScale, t.m_orientation
    return is_finite(p.x) and is_finite(p.y) and is_finite(p.z)
        and is_finite(o.x) and is_finite(o.y) and is_finite(o.z) and is_finite(o.w)
end

local function t_set_to_identity(t)
    local p = t.m_vPositionWScale
    p.x, p.y, p.z, p.w = 0, 0, 0, 1
    local o = t.m_orientation
    o.x, o.y, o.z, o.w = 0, 0, 0, 1
end

local function t_get_origin(t)
    local p = t.m_vPositionWScale
    return vector_new(p.x, p.y, p.z)
end

local function t_set_origin(t, v)
    local p = t.m_vPositionWScale
    p.x, p.y, p.z = v.x, v.y, v.z
end

local function t_shift_origin(t, v)
    local p = t.m_vPositionWScale
    p.x, p.y, p.z = p.x + v.x, p.y + v.y, p.z + v.z
end

local function t_get_scale(t)
    return t.m_vPositionWScale.w
end

local function t_set_scale(t, scale)
    t.m_vPositionWScale.w = scale
end

-- (Vector, scale) sets both; a lone VectorAligned copies its w lane as the scale
local function t_set_position_and_scale(t, v, scale)
    if scale == nil and ffi_istype(vector_aligned, v) then
        scale = v.w
    end
    set_position_and_scale(t, v, scale)
end

local function t_get_position_and_scale(t)
    return t.m_vPositionWScale
end

local function t_get_orientation(t)
    return t.m_orientation
end

local function t_set_orientation(t, q)
    set_orientation(t, q)
end

local function t_set_angles(t, ang)
    set_orientation(t, quaternion(ang))
end

local function t_init_from_qangles(t, ang, position, scale)
    set_orientation(t, quaternion(ang))
    set_position_and_scale(t, position or vector_new(0, 0, 0), scale or 1)
end

local function t_init_from_quaternion(t, q, position, scale)
    set_orientation(t, q)
    set_position_and_scale(t, position or vector_new(0, 0, 0), scale or 1)
end

local function t_init_from_matrix(t, mat)
    t_copy(mat:ToCTransform(), t)
end

local function t_init_from_rotation_about_axis(t, axis, degrees, position, scale)
    set_orientation(t, quaternion.FromAxisAngle(axis, degrees))
    set_position_and_scale(t, position or vector_new(0, 0, 0), scale or 1)
end

local function t_init_flu(t, forward, left, up, origin)
    set_orientation(t, matrix3x4(forward, left, up, origin):ToQuaternion())
    set_position_and_scale(t, origin, 1)
end

local function t_init_from_forward_vector(t, forward, origin, scale)
    set_orientation(t, quaternion_from_forward_vector(forward))
    set_position_and_scale(t, origin, scale or 1)
end

local function t_to_quaternion(t)
    return quaternion(t.m_orientation)
end

local function t_to_qangle(t)
    return t.m_orientation:ToQAngle()
end

local function t_to_matrix(t)
    local out = matrix3x4(t.m_orientation, t.m_vPositionWScale)
    local scale = t.m_vPositionWScale.w
    if scale ~= 1 then
        out:ScaleUpper3x3Matrix(scale)
    end
    return out
end

local function t_unscaled(t)
    local out = ffi_new(ctransform, t)
    out.m_vPositionWScale.w = 1
    return out
end

local function t_get_forward(t)
    return t.m_orientation:GetForward()
end

local function t_get_left(t)
    return t.m_orientation:GetLeft()
end

local function t_get_up(t)
    return t.m_orientation:GetUp()
end

local function t_get_basis_vectors_flu(t)
    local o = t.m_orientation
    return o:GetForward(), o:GetLeft(), o:GetUp()
end

local function t_rotate_vector(t, v)
    return t.m_orientation:RotateVector(v)
end

local function t_rotate_and_scale_vector(t, v)
    local out = t.m_orientation:RotateVector(v)
    local scale = t.m_vPositionWScale.w
    out.x, out.y, out.z = out.x * scale, out.y * scale, out.z * scale
    return out
end

local function t_transform_vector(t, v)
    local out = t.m_orientation:RotateVector(v)
    local p = t.m_vPositionWScale
    local scale = p.w
    out.x, out.y, out.z = out.x * scale + p.x, out.y * scale + p.y, out.z * scale + p.z
    return out
end

local function inverse_orientation(t)
    local qi = t.m_orientation:Conjugate()
    qi:Normalize()
    return qi
end

local function t_rotate_vector_by_inverse(t, v)
    return inverse_orientation(t):RotateVector(v)
end

local function t_transform_vector_by_inverse(t, v)
    local p = t.m_vPositionWScale
    local scale = p.w
    local inv = scale ~= 0 and 1 / scale or scale
    local qi = inverse_orientation(t)
    local out = qi:RotateVector(v)
    -- (v - p) rotated == v rotated - p rotated
    local px, py, pz = qi:RotateVector(p):Unpack()
    out.x, out.y, out.z = (out.x - px) * inv, (out.y - py) * inv, (out.z - pz) * inv
    return out
end

local function t_inverse(t)
    local p = t.m_vPositionWScale
    local scale = p.w
    local inv = scale ~= 0 and float32(1 / scale) or (1 / scale < 0 and -8388608 or 8388608)
    local raw = t.m_orientation:Conjugate()
    local squares = ffi_new(float4, raw.x * raw.x, raw.y * raw.y, raw.z * raw.z, raw.w * raw.w)
    squares[0], squares[2] = squares[0] + squares[1], squares[2] + squares[3]
    squares[0] = squares[0] + squares[2]
    squares[0] = math_sqrt(squares[0])
    local divisor = squares[0] ~= 0 and squares[0] or FLT_EPSILON
    local qi = ffi_new(quaternion, raw.x / divisor, raw.y / divisor, raw.z / divisor, raw.w / divisor)
    -- Native unit-scale inversion rotates translation with the unnormalized conjugate.
    local rp = (scale == 1 and raw or qi):RotateVector(vector_new(p.x, p.y, p.z))
    local out = ffi_new(ctransform)
    set_orientation(out, qi)
    local op = out.m_vPositionWScale
    op.x, op.y, op.z, op.w = -rp.x * inv, -rp.y * inv, -rp.z * inv, inv
    return out
end

local function t_rotate_extents(t, extents)
    return t.m_orientation:RotateExtents(extents)
end

local function scaled(v, s)
    return vector_new(v.x * s, v.y * s, v.z * s)
end

local function t_transform_aabb(t, mins, maxs)
    local p = t.m_vPositionWScale
    local scale = p.w
    local out_mins, out_maxs = t.m_orientation:RotateAABB(scaled(mins, scale), scaled(maxs, scale))
    out_mins.x, out_mins.y, out_mins.z = out_mins.x + p.x, out_mins.y + p.y, out_mins.z + p.z
    out_maxs.x, out_maxs.y, out_maxs.z = out_maxs.x + p.x, out_maxs.y + p.y, out_maxs.z + p.z
    return out_mins, out_maxs
end

local function t_transform_aabb_by_inverse(t, mins, maxs)
    local p = t.m_vPositionWScale
    local scale = p.w
    local inv = scale ~= 0 and 1 / scale or scale
    local mins0 = vector_new((mins.x - p.x) * inv, (mins.y - p.y) * inv, (mins.z - p.z) * inv)
    local maxs0 = vector_new((maxs.x - p.x) * inv, (maxs.y - p.y) * inv, (maxs.z - p.z) * inv)
    return t.m_orientation:RotateAABBByInverse(mins0, maxs0)
end

local function t_rotate_aabb(t, mins, maxs)
    return t.m_orientation:RotateAABB(mins, maxs)
end

local function t_rotate_aabb_by_inverse(t, mins, maxs)
    return t.m_orientation:RotateAABBByInverse(mins, maxs)
end

local function t_rotate_and_scale_aabb(t, mins, maxs)
    local scale = t.m_vPositionWScale.w
    return t.m_orientation:RotateAABB(scaled(mins, scale), scaled(maxs, scale))
end

local function t_rotate_and_scale_aabb_by_inverse(t, mins, maxs)
    local scale = t.m_vPositionWScale.w
    local inv = scale ~= 0 and 1 / scale or scale
    return t.m_orientation:RotateAABBByInverse(scaled(mins, inv), scaled(maxs, inv))
end

-- ConcatTransforms: apply rhs first, then lhs
local function t_concat(a, b)
    local ap, bp = a.m_vPositionWScale, b.m_vPositionWScale
    local scale = ap.w
    local rotated = a.m_orientation:RotateVector(vector_new(bp.x, bp.y, bp.z))
    local out = ffi_new(ctransform)
    local aq, bq = a.m_orientation, b.m_orientation
    local work = ffi_new(float4)
    bq = align_orientation_float32(aq, bq, work)
    set_orientation(out, multiply_orientation_float32(aq, bq, work))
    local op = out.m_vPositionWScale
    op.x, op.y, op.z, op.w = ap.x + rotated.x * scale, ap.y + rotated.y * scale, ap.z + rotated.z * scale, scale * bp.w
    return out
end

local function t_multiply(a, b)
    if ffi_istype(ctransform, b) then
        return t_concat(a, b)
    end
    return t_transform_vector(a, b)
end

local function t_equal(a, b)
    local ap, bp = a.m_vPositionWScale, b.m_vPositionWScale
    local ao, bo = a.m_orientation, b.m_orientation
    return ap.x == bp.x and ap.y == bp.y and ap.z == bp.z and ap.w == bp.w
        and ao.x == bo.x and ao.y == bo.y and ao.z == bo.z and ao.w == bo.w
end

-- LuaJIT invokes a cdata __eq for mixed operands too (t == nil, t == 5)
local function t_equal_guarded(a, b)
    if not ffi_istype(ctransform, a) or not ffi_istype(ctransform, b) then
        return false
    end
    return t_equal(a, b)
end

-- The optional separate rotation tolerance also serves mathlib.TransformsAreEqual.
local function t_is_equal_to(a, b, tolerance, rotation_tolerance)
    tolerance = float32(tolerance or 1e-5)
    rotation_tolerance = float32(rotation_tolerance or tolerance * 2)
    local ap, bp = a.m_vPositionWScale, b.m_vPositionWScale
    return math_abs(float32(ap.x - bp.x)) <= tolerance and math_abs(float32(ap.y - bp.y)) <= tolerance
        and math_abs(float32(ap.z - bp.z)) <= tolerance and floats_are_equal(ap.w, bp.w, tolerance)
        and quaternions_are_equal(a.m_orientation, b.m_orientation, rotation_tolerance)
end

local function t_tostring(t)
    local p, o = t.m_vPositionWScale, t.m_orientation
    return string_format("CTransform(%f, %f, %f | %f, %f, %f, %f | scale %f)", p.x, p.y, p.z, o.x, o.y, o.z, o.w, p.w)
end

local function t_construct(ct, position, orientation, scale)
    local t = ffi_new(ct)
    if position == nil then
        t_set_to_identity(t)
    elseif ffi_istype(ctransform, position) then
        t_copy(position, t)
    elseif ffi_istype(ctransform_unaligned, position) then
        set_position_and_scale(t, position.m_vPosition, position.m_flScale)
        set_orientation(t, position.m_orientation)
    elseif is_matrix(position) then
        t_init_from_matrix(t, position)
    elseif is_vector(position) then
        if ffi_istype(angle, orientation) then
            orientation = quaternion(orientation)
        elseif not is_quaternion(orientation) then
            error("CTransform: orientation must be a Quaternion, QuaternionStorage or QAngle", 2)
        end
        set_orientation(t, orientation)
        set_position_and_scale(t, position, scale or 1)
    else
        error("CTransform: expected (position, orientation, scale?), a matrix or a transform", 2)
    end
    return t
end

local t_methods = {
    Copy = t_copy,
    IsValid = t_is_valid,
    IsEqualTo = t_is_equal_to,
    SetToIdentity = t_set_to_identity,
    InitFromQAngles = t_init_from_qangles,
    InitFromQuaternion = t_init_from_quaternion,
    InitFromMatrix = t_init_from_matrix,
    InitFromRotationAboutAxis = t_init_from_rotation_about_axis,
    InitFLU = t_init_flu,
    InitFromForwardVector = t_init_from_forward_vector,
    GetOrigin = t_get_origin,
    SetOrigin = t_set_origin,
    ShiftOrigin = t_shift_origin,
    GetScale = t_get_scale,
    SetScale = t_set_scale,
    SetPosition = t_set_origin,
    SetPositionAndScale = t_set_position_and_scale,
    GetPositionAndScale = t_get_position_and_scale,
    GetOrientation = t_get_orientation,
    SetOrientation = t_set_orientation,
    SetAngles = t_set_angles,
    ToQuaternion = t_to_quaternion,
    ToQAngle = t_to_qangle,
    ToMatrix = t_to_matrix,
    Unscaled = t_unscaled,
    GetForward = t_get_forward,
    GetLeft = t_get_left,
    GetUp = t_get_up,
    GetBasisVectorsFLU = t_get_basis_vectors_flu,
    TransformVector = t_transform_vector,
    RotateVector = t_rotate_vector,
    RotateAndScaleVector = t_rotate_and_scale_vector,
    TransformVectorByInverse = t_transform_vector_by_inverse,
    RotateVectorByInverse = t_rotate_vector_by_inverse,
    RotateExtents = t_rotate_extents,
    TransformAABB = with_aabb(t_transform_aabb),
    TransformAABBByInverse = with_aabb(t_transform_aabb_by_inverse),
    RotateAABB = with_aabb(t_rotate_aabb),
    RotateAABBByInverse = with_aabb(t_rotate_aabb_by_inverse),
    RotateAndScaleAABB = with_aabb(t_rotate_and_scale_aabb),
    RotateAndScaleAABBByInverse = with_aabb(t_rotate_and_scale_aabb_by_inverse),
    Inverse = t_inverse,
    InverseTR = t_inverse,
}

local t_mt = {
    __new = t_construct,
    __index = t_methods,
    __tostring = t_tostring,
    __eq = t_equal_guarded,
    __mul = t_multiply,
}

local CTransform = ffi_metatype(ctransform, t_mt)

local function u_as_transform(u)
    return CTransform(u.m_vPosition, u.m_orientation, u.m_flScale)
end

local function u_is_valid(u)
    local p, o = u.m_vPosition, u.m_orientation
    return is_finite(p.x) and is_finite(p.y) and is_finite(p.z) and is_finite(u.m_flScale)
        and is_finite(o.x) and is_finite(o.y) and is_finite(o.z) and is_finite(o.w)
end

local function u_copy(src, dst)
    local sp, dp = src.m_vPosition, dst.m_vPosition
    dp.x, dp.y, dp.z = sp.x, sp.y, sp.z
    dst.m_flScale = src.m_flScale
    local so, d = src.m_orientation, dst.m_orientation
    d.x, d.y, d.z, d.w = so.x, so.y, so.z, so.w
end

local function u_tostring(u)
    local p, o = u.m_vPosition, u.m_orientation
    return string_format("CTransformUnaligned(%f, %f, %f | %f, %f, %f, %f | scale %f)", p.x, p.y, p.z, o.x, o.y, o.z, o.w, u.m_flScale)
end

local function u_equal_guarded(a, b)
    if not ffi_istype(ctransform_unaligned, a) or not ffi_istype(ctransform_unaligned, b) then
        return false
    end
    local ap, bp = a.m_vPosition, b.m_vPosition
    local ao, bo = a.m_orientation, b.m_orientation
    return ap.x == bp.x and ap.y == bp.y and ap.z == bp.z and a.m_flScale == b.m_flScale
        and ao.x == bo.x and ao.y == bo.y and ao.z == bo.z and ao.w == bo.w
end

local function u_construct(ct, position, orientation, scale)
    local u = ffi_new(ct)
    if position == nil then
        u.m_flScale = 1
        u.m_orientation.w = 1
    elseif ffi_istype(ctransform_unaligned, position) then
        u_copy(position, u)
    elseif ffi_istype(ctransform, position) then
        local p = position.m_vPositionWScale
        u.m_vPosition.x, u.m_vPosition.y, u.m_vPosition.z = p.x, p.y, p.z
        u.m_flScale = p.w
        local so, d = position.m_orientation, u.m_orientation
        d.x, d.y, d.z, d.w = so.x, so.y, so.z, so.w
    elseif is_vector(position) then
        if ffi_istype(angle, orientation) then
            orientation = quaternion_storage(orientation)
        elseif not is_quaternion(orientation) then
            error("CTransformUnaligned: orientation must be a Quaternion, QuaternionStorage or QAngle", 2)
        end
        u.m_vPosition.x, u.m_vPosition.y, u.m_vPosition.z = position.x, position.y, position.z
        u.m_flScale = scale or 1
        local d = u.m_orientation
        d.x, d.y, d.z, d.w = orientation.x, orientation.y, orientation.z, orientation.w
    else
        error("CTransformUnaligned: expected (position, orientation, scale?) or a transform", 2)
    end
    return u
end

local u_methods = {
    Copy = u_copy,
    IsValid = u_is_valid,
    AsTransform = u_as_transform,
}

local u_mt = {
    __new = u_construct,
    __index = u_methods,
    __tostring = u_tostring,
    __eq = u_equal_guarded,
}

local CTransformUnaligned = ffi_metatype(ctransform_unaligned, u_mt)

return {
    CTransform = CTransform,
    CTransformUnaligned = CTransformUnaligned,
}

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_rad = math.rad
local math_deg = math.deg
local math_sqrt = math.sqrt
local math_huge = math.huge
local string_format = string.format
local type = type
local setmetatable = setmetatable
local error = error

local vector = ffi_typeof "Vector"
local vector_aligned = ffi_typeof "VectorAligned"
local angle = ffi_typeof "QAngle"
local quaternion = ffi_typeof "Quaternion"
local quaternion_storage = ffi_typeof "QuaternionStorage"
local radian_euler = ffi_typeof "RadianEuler"
local degree_euler = ffi_typeof "DegreeEuler"
local rotation_vector = ffi_typeof "RotationVector"
local const_rotation_vector = ffi_typeof "const RotationVector"

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function is_quaternion(value)
    return ffi_istype(quaternion, value) or ffi_istype(quaternion_storage, value)
end

local function identity(x)
    return x
end

-- RadianEuler and DegreeEuler are axis-aligned: x about X (roll), y about Y (pitch), z about Z (yaw).
-- QAngle(p, y, r) <-> Euler(r, p, y). Both share one implementation; from_degrees/to_degrees pick the unit.
local function build(ct, name, from_degrees, to_degrees, other_ct, other_to_degrees)
    local function e_unpack(e)
        return e.x, e.y, e.z
    end

    local function e_copy(src, dst)
        dst.x, dst.y, dst.z = src.x, src.y, src.z
    end

    local function e_init(e, x, y, z)
        e.x, e.y, e.z = x or 0, y or 0, z or 0
    end

    local function e_is_valid(e)
        return is_finite(e.x) and is_finite(e.y) and is_finite(e.z)
    end

    local function e_invalidate(e)
        local nan = 0 / 0
        e.x, e.y, e.z = nan, nan, nan
    end

    local function e_to_qangle(e)
        return ffi_new(angle, to_degrees(e.y), to_degrees(e.z), to_degrees(e.x))
    end

    local function e_from_qangle(e, ang)
        e.x, e.y, e.z = from_degrees(ang.z), from_degrees(ang.x), from_degrees(ang.y)
    end

    local function e_to_quaternion(e)
        return quaternion(e_to_qangle(e))
    end

    local function e_rotate_vector(e, v)
        return e_to_qangle(e):RotateVector(v)
    end

    -- operator[](RotationAxis) applies the header's {1, 2, 0} map: Pitch -> y, Yaw -> z, Roll -> x
    local function e_pitch(e)
        return e.y
    end

    local function e_yaw(e)
        return e.z
    end

    local function e_roll(e)
        return e.x
    end

    local function e_equal(a, b)
        return a.x == b.x and a.y == b.y and a.z == b.z
    end

    -- LuaJIT invokes a cdata __eq for mixed operands too (e == nil, e == 5)
    local function e_equal_guarded(a, b)
        if not ffi_istype(ct, a) or not ffi_istype(ct, b) then
            return false
        end
        return e_equal(a, b)
    end

    local function e_tostring(e)
        return string_format("%s(%f, %f, %f)", name, e_unpack(e))
    end

    -- default construction zero-fills; the header NaN-fills as a debug aid
    local function e_construct(ct_, a, b, c)
        if a == nil then
            return ffi_new(ct_)
        elseif is_number(a) then
            return ffi_new(ct_, a, b or 0, c or 0)
        elseif ffi_istype(ct_, a) then
            return ffi_new(ct_, a)
        end

        local out = ffi_new(ct_)
        if ffi_istype(angle, a) then
            e_from_qangle(out, a)
        elseif is_quaternion(a) then
            e_from_qangle(out, a:ToQAngle())
        elseif ffi_istype(other_ct, a) then
            out.x = from_degrees(other_to_degrees(a.x))
            out.y = from_degrees(other_to_degrees(a.y))
            out.z = from_degrees(other_to_degrees(a.z))
        else
            error(name .. ": expected numbers, QAngle, Quaternion, QuaternionStorage, RadianEuler or DegreeEuler", 2)
        end
        return out
    end

    local methods = {
        Unpack = e_unpack,
        Copy = e_copy,
        Init = e_init,
        IsValid = e_is_valid,
        Invalidate = e_invalidate,
        ToQAngle = e_to_qangle,
        ToQuaternion = e_to_quaternion,
        RotateVector = e_rotate_vector,
        Pitch = e_pitch,
        Yaw = e_yaw,
        Roll = e_roll,
    }

    local mt = {
        __new = e_construct,
        __index = methods,
        __eq = e_equal_guarded,
        __tostring = e_tostring,
    }

    return ffi_metatype(ct, mt)
end

local RadianEuler = build(radian_euler, "RadianEuler", math_rad, math_deg, degree_euler, identity)
local DegreeEuler = build(degree_euler, "DegreeEuler", identity, identity, radian_euler, math_deg)

-- RotationVector: an exponential map, a unit axis scaled by the twist angle in degrees. C++ derives it
-- from Vector, so unknown keys fall through to the Vector method table; only the members whose result
-- type changes are overridden here.

local function rv_new(x, y, z)
    return ffi_new(rotation_vector, x, y, z)
end

local function rv_from_vector(rv, v)
    rv.x, rv.y, rv.z = v.x, v.y, v.z
end

local function rv_copy(src, dst)
    dst.x, dst.y, dst.z = src.x, src.y, src.z
end

local function rv_length(rv)
    return math_sqrt(rv.x * rv.x + rv.y * rv.y + rv.z * rv.z)
end

local function rv_scaled(rv, s)
    return rv_new(rv.x * s, rv.y * s, rv.z * s)
end

local function rv_normalized(rv)
    local length = rv_length(rv)
    if length == 0 then
        return rv_new(0, 0, 0)
    end
    return rv_scaled(rv, 1 / length)
end

local function rv_normalized_safe(rv, fallback)
    local length = rv_length(rv)
    if length == 0 then
        return rv_new(fallback.x, fallback.y, fallback.z)
    end
    return rv_scaled(rv, 1 / length)
end

local function rv_add(a, b)
    return rv_new(a.x + b.x, a.y + b.y, a.z + b.z)
end

local function rv_subtract(a, b)
    return rv_new(a.x - b.x, a.y - b.y, a.z - b.z)
end

local function rv_multiply(a, b)
    if is_number(b) then
        return rv_scaled(a, b)
    elseif is_number(a) then
        return rv_scaled(b, a)
    end
    return rv_new(a.x * b.x, a.y * b.y, a.z * b.z)
end

local function rv_divide(a, b)
    if is_number(b) then
        return rv_scaled(a, 1 / b)
    end
    return rv_new(a.x / b.x, a.y / b.y, a.z / b.z)
end

local function rv_negated(rv)
    return rv_new(-rv.x, -rv.y, -rv.z)
end

local function rv_equal_guarded(a, b)
    if not ffi_istype(rotation_vector, a) or not ffi_istype(rotation_vector, b) then
        return false
    end
    return a.x == b.x and a.y == b.y and a.z == b.z
end

local function rv_tostring(rv)
    return string_format("RotationVector(%f, %f, %f)", rv.x, rv.y, rv.z)
end

local function rv_construct(ct_, a, b, c)
    if a == nil then
        return ffi_new(ct_)
    elseif is_number(a) then
        return ffi_new(ct_, a, b or 0, c or 0)
    elseif ffi_istype(ct_, a) then
        return ffi_new(ct_, a)
    elseif ffi_istype(vector, a) or ffi_istype(vector_aligned, a) then
        return ffi_new(ct_, a.x, a.y, a.z)
    end
    error("RotationVector: expected numbers, a Vector or a RotationVector", 2)
end

local rv_methods = setmetatable({
    FromVector = rv_from_vector,
    Copy = rv_copy,
    Normalized = rv_normalized,
    NormalizedSafe = rv_normalized_safe,
    Scaled = rv_scaled,
}, { __index = vector })

local rv_mt = {
    __new = rv_construct,
    __index = rv_methods,
    __tostring = rv_tostring,
    __eq = rv_equal_guarded,
    __add = rv_add,
    __sub = rv_subtract,
    __mul = rv_multiply,
    __div = rv_divide,
    __unm = rv_negated,
    __len = rv_length,
}

local RotationVector = ffi_metatype(rotation_vector, rv_mt)

rv_methods.vZero = ffi_new(const_rotation_vector, 0, 0, 0)
rv_methods.vOne = ffi_new(const_rotation_vector, 1, 1, 1)
rv_methods.vXAxis = ffi_new(const_rotation_vector, 1, 0, 0)
rv_methods.vYAxis = ffi_new(const_rotation_vector, 0, 1, 0)
rv_methods.vZAxis = ffi_new(const_rotation_vector, 0, 0, 1)

return {
    RadianEuler = RadianEuler,
    DegreeEuler = DegreeEuler,
    RotationVector = RotationVector,
}

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_cast = ffi.cast
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_sqrt = math.sqrt
local math_abs = math.abs
local math_huge = math.huge
local string_format = string.format
local type = type
local error = error

local vector = ffi_typeof "Vector"
local vector4 = ffi_typeof "Vector4D"
local matrix3x4 = ffi_typeof "matrix3x4_t"
local matrix3x4a = ffi_typeof "matrix3x4a_t"
local matrix3x4_ptr = ffi_typeof "matrix3x4_t *"
local vmatrix = ffi_typeof "VMatrix"
local vplane = ffi_typeof "VPlane"
local inverse_rows = ffi_typeof "float[4][8]"
local inverse_row_map = ffi_typeof "int[4]"
local float_scratch = ffi_typeof "float[1]"
local multiply_scratch = ffi_typeof "float[4]"
local inverse_pivot_min = tonumber(ffi_new("float", 1e-6))

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function is_matrix3x4(value)
    return ffi_istype(matrix3x4, value) or ffi_istype(matrix3x4a, value)
end

local function is_vector(value)
    return ffi_istype(vector, value)
end

local function vector_new(x, y, z)
    return ffi_new(vector, x, y, z)
end

local function vm_new()
    return ffi_new(vmatrix)
end

local function vm_init_values(vm, m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33)
    local m = vm.m
    m[0][0], m[0][1], m[0][2], m[0][3] = m00, m01, m02, m03
    m[1][0], m[1][1], m[1][2], m[1][3] = m10, m11, m12, m13
    m[2][0], m[2][1], m[2][2], m[2][3] = m20, m21, m22, m23
    m[3][0], m[3][1], m[3][2], m[3][3] = m30, m31, m32, m33
end

local function vm_identity(vm)
    vm_init_values(vm, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1)
end

local function vm_init_flu(vm, forward, left, up, origin)
    vm_init_values(vm,
        forward.x, left.x, up.x, origin.x,
        forward.y, left.y, up.y, origin.y,
        forward.z, left.z, up.z, origin.z,
        0, 0, 0, 1)
end

-- Init(matrix3x4_t) / CopyFrom3x4: upper three rows copied, last row set to (0, 0, 0, 1)
local function vm_copy_from_3x4(vm, mat)
    local m, s = vm.m, mat.m_flMatVal
    for r = 0, 2 do
        m[r][0], m[r][1], m[r][2], m[r][3] = s[r][0], s[r][1], s[r][2], s[r][3]
    end
    m[3][0], m[3][1], m[3][2], m[3][3] = 0, 0, 0, 1
end

local function vm_init(vm, a, ...)
    if is_matrix3x4(a) then
        vm_copy_from_3x4(vm, a)
    else
        vm_init_values(vm, a, ...)
    end
end

local function vm_copy(src, dst)
    local m, s = dst.m, src.m
    for r = 0, 3 do
        m[r][0], m[r][1], m[r][2], m[r][3] = s[r][0], s[r][1], s[r][2], s[r][3]
    end
end

local function vm_setup_matrix_org_angles(vm, origin, ang)
    vm_copy_from_3x4(vm, matrix3x4(ang, origin))
end

local function vm_get_forward(vm)
    local m = vm.m
    return vector_new(m[0][0], m[1][0], m[2][0])
end

local function vm_get_left(vm)
    local m = vm.m
    return vector_new(m[0][1], m[1][1], m[2][1])
end

local function vm_get_up(vm)
    local m = vm.m
    return vector_new(m[0][2], m[1][2], m[2][2])
end

local function vm_get_translation(vm)
    local m = vm.m
    return vector_new(m[0][3], m[1][3], m[2][3])
end

local function vm_get_basis_vectors(vm)
    return vm_get_forward(vm), vm_get_left(vm), vm_get_up(vm)
end

local function vm_set_column(vm, col, v)
    local m = vm.m
    m[0][col], m[1][col], m[2][col] = v.x, v.y, v.z
end

local function vm_set_forward(vm, v)
    vm_set_column(vm, 0, v)
end

local function vm_set_left(vm, v)
    vm_set_column(vm, 1, v)
end

local function vm_set_up(vm, v)
    vm_set_column(vm, 2, v)
end

local function vm_set_basis_vectors(vm, forward, left, up)
    vm_set_column(vm, 0, forward)
    vm_set_column(vm, 1, left)
    vm_set_column(vm, 2, up)
end

local function vm_set_translation(vm, v)
    vm_set_column(vm, 3, v)
end

-- multiply by the upper 3 rows, translation included (Vector3DMultiplyPosition / operator*)
local function vm_vmul4x3(vm, v)
    local m = vm.m
    local x, y, z = v.x, v.y, v.z
    return vector_new(
        m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3],
        m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3],
        m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3])
end

-- translation applied in the input space
local function vm_pre_translate(vm, v)
    vm_set_translation(vm, vm_vmul4x3(vm, v))
end

-- translation applied in the output space
local function vm_post_translate(vm, v)
    local m = vm.m
    m[0][3] = m[0][3] + v.x
    m[1][3] = m[1][3] + v.y
    m[2][3] = m[2][3] + v.z
end

-- this * scaling matrix built from vScale
local function vm_scale(vm, scale)
    local m = vm.m
    local out = vm_new()
    vm_init_values(out,
        m[0][0] * scale.x, m[0][1] * scale.y, m[0][2] * scale.z, m[0][3],
        m[1][0] * scale.x, m[1][1] * scale.y, m[1][2] * scale.z, m[1][3],
        m[2][0] * scale.x, m[2][1] * scale.y, m[2][2] * scale.z, m[2][3],
        m[3][0] * scale.x, m[3][1] * scale.y, m[3][2] * scale.z, 1)
    return out
end

local function vm_scale_upper_3x3_matrix(vm, s)
    local m = vm.m
    for r = 0, 2 do
        m[r][0], m[r][1], m[r][2] = m[r][0] * s, m[r][1] * s, m[r][2] * s
    end
end

local function vm_normalize_basis_vectors(vm)
    local out = vm_new()
    vm_copy(vm, out)
    local m = out.m
    for c = 0, 2 do
        local length = math_sqrt(m[0][c] * m[0][c] + m[1][c] * m[1][c] + m[2][c] * m[2][c])
        if length ~= 0 then
            local inv = 1 / length
            m[0][c], m[1][c], m[2][c] = m[0][c] * inv, m[1][c] * inv, m[2][c] * inv
        end
    end
    return out
end

-- in-place view of the upper three rows, like the C++ reference cast; keep the source alive while using it
local function vm_as_3x4(vm)
    return ffi_cast(matrix3x4_ptr, vm)[0]
end

local function vm_set_3x4(vm)
    local out = ffi_new(matrix3x4)
    local m, d = vm.m, out.m_flMatVal
    for r = 0, 2 do
        d[r][0], d[r][1], d[r][2], d[r][3] = m[r][0], m[r][1], m[r][2], m[r][3]
    end
    return out
end

local function row_dot(m, a, b)
    return m[a][0] * m[b][0] + m[a][1] * m[b][1] + m[a][2] * m[b][2]
end

-- upper 3x3 rows are unit length and mutually orthogonal
local function vm_is_rotation_matrix(vm)
    local m = vm.m
    return
        math_abs(1 - row_dot(m, 0, 0)) < 0.01 and
        math_abs(1 - row_dot(m, 1, 1)) < 0.01 and
        math_abs(1 - row_dot(m, 2, 2)) < 0.01 and
        math_abs(row_dot(m, 0, 1)) < 0.01 and
        math_abs(row_dot(m, 0, 2)) < 0.01 and
        math_abs(row_dot(m, 1, 2)) < 0.01
end

local function vm_is_identity(vm)
    local m = vm.m
    for r = 0, 3 do
        for c = 0, 3 do
            if m[r][c] ~= (r == c and 1 or 0) then
                return false
            end
        end
    end
    return true
end

local function vm_is_valid(vm)
    local m = vm.m
    for r = 0, 3 do
        for c = 0, 3 do
            if not is_finite(m[r][c]) then
                return false
            end
        end
    end
    return true
end

local function vm_get_scale(vm)
    local m = vm.m
    return vector_new(
        math_sqrt(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]),
        math_sqrt(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]),
        math_sqrt(m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2]))
end

-- full 4x4 multiply with the perspective divide
local function vm_v3mul(vm, v)
    local m = vm.m
    local x, y, z = v.x, v.y, v.z
    local rw = 1 / (m[3][0] * x + m[3][1] * y + m[3][2] * z + m[3][3])
    return vector_new(
        (m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3]) * rw,
        (m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3]) * rw,
        (m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3]) * rw)
end

local function vm_v4mul(vm, v)
    local m = vm.m
    local x, y, z, w = v.x, v.y, v.z, v.w
    return ffi_new(vector4,
        m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3] * w,
        m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3] * w,
        m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3] * w,
        m[3][0] * x + m[3][1] * y + m[3][2] * z + m[3][3] * w)
end

local function vm_vmul3x3(vm, v)
    local m = vm.m
    local x, y, z = v.x, v.y, v.z
    return vector_new(
        m[0][0] * x + m[0][1] * y + m[0][2] * z,
        m[1][0] * x + m[1][1] * y + m[1][2] * z,
        m[2][0] * x + m[2][1] * y + m[2][2] * z)
end

local function vm_vmul3x3_transpose(vm, v)
    local m = vm.m
    local x, y, z = v.x, v.y, v.z
    return vector_new(
        m[0][0] * x + m[1][0] * y + m[2][0] * z,
        m[0][1] * x + m[1][1] * y + m[2][1] * z,
        m[0][2] * x + m[1][2] * y + m[2][2] * z)
end

local function vm_vmul4x3_transpose(vm, v)
    local m = vm.m
    local x, y, z = v.x - m[0][3], v.y - m[1][3], v.z - m[2][3]
    return vector_new(
        m[0][0] * x + m[1][0] * y + m[2][0] * z,
        m[0][1] * x + m[1][1] * y + m[2][1] * z,
        m[0][2] * x + m[1][2] * y + m[2][2] * z)
end

-- rotation and translation only: n' = R n, d' = d (n'.n') + n'.t
local function vm_transform_plane(vm, plane)
    local n = vm_vmul3x3(vm, plane.m_Normal)
    local m = vm.m
    local dist = plane.m_Dist * (n.x * n.x + n.y * n.y + n.z * n.z) + n.x * m[0][3] + n.y * m[1][3] + n.z * m[2][3]
    return ffi_new(vplane, n, dist)
end

-- out = this * other; native DPPS rounds products, then sums (p0 + p1) + (p2 + p3).
local function vm_matrix_mul(a, b)
    local out = vm_new()
    local o, p, q = out.m, a.m, b.m
    local products = ffi_new(multiply_scratch)
    for r = 0, 3 do
        local p0, p1, p2, p3 = p[r][0], p[r][1], p[r][2], p[r][3]
        for c = 0, 3 do
            products[0], products[1] = p0 * q[0][c], p1 * q[1][c]
            products[2], products[3] = p2 * q[2][c], p3 * q[3][c]
            products[0], products[2] = products[0] + products[1], products[2] + products[3]
            o[r][c] = products[0] + products[2]
        end
    end
    return out
end

local function vm_add(a, b)
    local out = vm_new()
    local o, p, q = out.m, a.m, b.m
    for r = 0, 3 do
        for c = 0, 3 do
            o[r][c] = p[r][c] + q[r][c]
        end
    end
    return out
end

local function vm_subtract(a, b)
    local out = vm_new()
    local o, p, q = out.m, a.m, b.m
    for r = 0, 3 do
        for c = 0, 3 do
            o[r][c] = p[r][c] - q[r][c]
        end
    end
    return out
end

local function vm_negated(vm)
    local out = vm_new()
    local o, p = out.m, vm.m
    for r = 0, 3 do
        for c = 0, 3 do
            o[r][c] = -p[r][c]
        end
    end
    return out
end

-- Native partial pivoting uses float32 scratch and a strict float32 1e-6 threshold.
-- Lua returns false, identity on failure instead of exposing a partial destination.
local function vm_inverse_general(vm)
    local src = vm.m
    local a = ffi_new(inverse_rows)
    local rows = ffi_new(inverse_row_map, 0, 1, 2, 3)
    local rounded = ffi_new(float_scratch)
    for r = 0, 3 do
        a[r][0], a[r][1], a[r][2], a[r][3] = src[r][0], src[r][1], src[r][2], src[r][3]
        a[r][4 + r] = 1
    end

    for col = 0, 3 do
        local pivot_row, pivot = nil, inverse_pivot_min
        for r = col, 3 do
            local candidate = math_abs(a[rows[r]][col])
            if candidate > pivot then
                pivot_row, pivot = r, candidate
            end
        end
        if pivot_row == nil then
            local identity = vm_new()
            vm_identity(identity)
            return false, identity
        end
        rows[col], rows[pivot_row] = rows[pivot_row], rows[col]

        local row = a[rows[col]]
        rounded[0] = 1 / row[col]
        local inv = rounded[0]
        for c = 0, 7 do
            row[c] = row[c] * inv
        end
        row[col] = 1
        for r = 0, 3 do
            if r ~= col then
                local other = a[rows[r]]
                local factor = -other[col]
                for c = 0, 7 do
                    rounded[0] = factor * row[c]
                    other[c] = other[c] + rounded[0]
                end
                other[col] = 0
            end
        end
    end

    local out = vm_new()
    local o = out.m
    for r = 0, 3 do
        local row = a[rows[r]]
        o[r][0], o[r][1], o[r][2], o[r][3] = row[4], row[5], row[6], row[7]
    end
    return true, out
end

-- fast inverse for a rotation + translation matrix
local function vm_inverse_tr(vm)
    local m = vm.m
    local out = vm_new()
    local o = out.m
    for r = 0, 2 do
        for c = 0, 2 do
            o[r][c] = m[c][r]
        end
    end
    local tx, ty, tz = m[0][3], m[1][3], m[2][3]
    o[0][3] = -(o[0][0] * tx + o[0][1] * ty + o[0][2] * tz)
    o[1][3] = -(o[1][0] * tx + o[1][1] * ty + o[1][2] * tz)
    o[2][3] = -(o[2][0] * tx + o[2][1] * ty + o[2][2] * tz)
    o[3][0], o[3][1], o[3][2], o[3][3] = 0, 0, 0, 1
    return out
end

local function vm_transpose(vm)
    local m = vm.m
    local out = vm_new()
    local o = out.m
    for r = 0, 3 do
        for c = 0, 3 do
            o[r][c] = m[c][r]
        end
    end
    return out
end

local function vm_transpose_3x3(vm)
    local out = vm_new()
    vm_copy(vm, out)
    local m, o = vm.m, out.m
    for r = 0, 2 do
        for c = 0, 2 do
            o[r][c] = m[c][r]
        end
    end
    return out
end

local function vm_equal(a, b)
    local p, q = a.m, b.m
    for r = 0, 3 do
        for c = 0, 3 do
            if p[r][c] ~= q[r][c] then
                return false
            end
        end
    end
    return true
end

-- LuaJIT invokes a cdata __eq for mixed operands too (vm == nil, vm == 5)
local function vm_equal_guarded(a, b)
    if not ffi_istype(vmatrix, a) or not ffi_istype(vmatrix, b) then
        return false
    end
    return vm_equal(a, b)
end

local function vm_multiply(a, b)
    if is_vector(b) then
        return vm_vmul4x3(a, b)
    elseif ffi_istype(vplane, b) then
        return vm_transform_plane(a, b)
    end
    return vm_matrix_mul(a, b)
end

local function vm_tostring(vm)
    local m = vm.m
    return string_format("VMatrix(%f, %f, %f, %f | %f, %f, %f, %f | %f, %f, %f, %f | %f, %f, %f, %f)",
        m[0][0], m[0][1], m[0][2], m[0][3],
        m[1][0], m[1][1], m[1][2], m[1][3],
        m[2][0], m[2][1], m[2][2], m[2][3],
        m[3][0], m[3][1], m[3][2], m[3][3])
end

-- the C++ static returns a const reference; an aggregate cannot be made read-only in LuaJIT, so this is a copy
local function vm_get_identity_matrix()
    local out = vm_new()
    vm_identity(out)
    return out
end

local function vm_construct(ct_, a, b, c, ...)
    local out = ffi_new(ct_)
    if a == nil then
        vm_identity(out)
    elseif is_number(a) then
        vm_init_values(out, a, b, c, ...)
    elseif is_vector(a) then
        vm_init_values(out,
            a.x, b.x, c.x, 0,
            a.y, b.y, c.y, 0,
            a.z, b.z, c.z, 0,
            0, 0, 0, 1)
    elseif is_matrix3x4(a) then
        vm_copy_from_3x4(out, a)
    elseif ffi_istype(ct_, a) then
        vm_copy(a, out)
    else
        error("VMatrix: expected nothing, 16 numbers, forward/left/up vectors, a matrix3x4_t or a VMatrix", 2)
    end
    return out
end

local vm_methods = {
    Init = vm_init,
    InitFLU = vm_init_flu,
    Identity = vm_identity,
    Copy = vm_copy,
    SetupMatrixOrgAngles = vm_setup_matrix_org_angles,
    GetLeft = vm_get_left,
    GetUp = vm_get_up,
    GetForward = vm_get_forward,
    GetTranslation = vm_get_translation,
    GetOrigin = vm_get_translation,
    GetBasisVectors = vm_get_basis_vectors,
    GetScale = vm_get_scale,
    SetLeft = vm_set_left,
    SetUp = vm_set_up,
    SetForward = vm_set_forward,
    SetBasisVectors = vm_set_basis_vectors,
    SetTranslation = vm_set_translation,
    PreTranslate = vm_pre_translate,
    PostTranslate = vm_post_translate,
    Scale = vm_scale,
    ScaleUpper3x3Matrix = vm_scale_upper_3x3_matrix,
    NormalizeBasisVectors = vm_normalize_basis_vectors,
    As3x4 = vm_as_3x4,
    CopyFrom3x4 = vm_copy_from_3x4,
    Set3x4 = vm_set_3x4,
    IsRotationMatrix = vm_is_rotation_matrix,
    IsIdentity = vm_is_identity,
    IsValid = vm_is_valid,
    V3Mul = vm_v3mul,
    V4Mul = vm_v4mul,
    ApplyRotation = vm_vmul3x3,
    VMul3x3 = vm_vmul3x3,
    VMul3x3Transpose = vm_vmul3x3_transpose,
    VMul4x3 = vm_vmul4x3,
    VMul4x3Transpose = vm_vmul4x3_transpose,
    MatrixMul = vm_matrix_mul,
    TransformPlane = vm_transform_plane,
    InverseGeneral = vm_inverse_general,
    InverseTR = vm_inverse_tr,
    Transpose = vm_transpose,
    Transpose3x3 = vm_transpose_3x3,
    GetIdentityMatrix = vm_get_identity_matrix,
}

local vm_mt = {
    __new = vm_construct,
    __index = vm_methods,
    __tostring = vm_tostring,
    __eq = vm_equal_guarded,
    __add = vm_add,
    __sub = vm_subtract,
    __mul = vm_multiply,
    __unm = vm_negated,
}

return { VMatrix = ffi_metatype(vmatrix, vm_mt) }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_cast = ffi.cast
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_sqrt = math.sqrt
local math_abs = math.abs
local math_max = math.max
local math_min = math.min
local math_huge = math.huge
local string_format = string.format
local type = type
local error = error

local vector = ffi_typeof "Vector"
local vector_aligned = ffi_typeof "VectorAligned"
local vector4 = ffi_typeof "Vector4D"
local vector_ptr = ffi_typeof "Vector *"
local vector2_ptr = ffi_typeof "Vector2D *"

local function is_number(value)
    return type(value) == "number"
end

local function is_finite(x)
    return x == x and x ~= math_huge and x ~= -math_huge
end

local function is_vector3(value)
    return ffi_istype(vector, value) or ffi_istype(vector_aligned, value)
end

local function lerp(a, b, t)
    return a + (b - a) * t
end

local function v4_new(x, y, z, w)
    return ffi_new(vector4, x, y, z, w)
end

local function v4_unpack(v)
    return v.x, v.y, v.z, v.w
end

local function v4_copy(src, dst)
    dst.x, dst.y, dst.z, dst.w = src.x, src.y, src.z, src.w
end

local function v4_init(v, a, b, c, d)
    if is_vector3(a) then
        v.x, v.y, v.z, v.w = a.x, a.y, a.z, b or 0
    else
        v.x, v.y, v.z, v.w = a or 0, b or 0, c or 0, d or 0
    end
end

local function v4_zero(v)
    v.x, v.y, v.z, v.w = 0, 0, 0, 0
end

local function v4_negate(v)
    v.x, v.y, v.z, v.w = -v.x, -v.y, -v.z, -v.w
end

-- self = a + b * scalar
local function v4_mul_add(v, a, b, scalar)
    v.x = a.x + b.x * scalar
    v.y = a.y + b.y * scalar
    v.z = a.z + b.z * scalar
    v.w = a.w + b.w * scalar
end

local function v4_dot(a, b)
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w
end

local function v4_lengthsqr(v)
    return v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w
end

local function v4_length(v)
    return math_sqrt(v4_lengthsqr(v))
end

local function v4_subtract(a, b)
    return v4_new(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w)
end

local function v4_dist_to(a, b)
    return v4_length(v4_subtract(a, b))
end

local function v4_dist_to_sqr(a, b)
    return v4_lengthsqr(v4_subtract(a, b))
end

local function v4_is_valid(v)
    return is_finite(v.x) and is_finite(v.y) and is_finite(v.z) and is_finite(v.w)
end

local function v4_is_zero(v, tolerance)
    tolerance = tolerance or 0.01
    return
        v.x > -tolerance and v.x < tolerance and
        v.y > -tolerance and v.y < tolerance and
        v.z > -tolerance and v.z < tolerance and
        v.w > -tolerance and v.w < tolerance
end

-- in-place views, like the C++ reference casts; keep the source alive while using them
local function v4_as_vector3d(v)
    return ffi_cast(vector_ptr, v)[0]
end

local function v4_as_vector2d(v)
    return ffi_cast(vector2_ptr, v)[0]
end

-- Vector4DNormalize: zero length zeroes the vector
local function v4_normalize_in_place(v)
    local length = v4_length(v)
    if length ~= 0 then
        local inv = 1 / length
        v.x, v.y, v.z, v.w = v.x * inv, v.y * inv, v.z * inv, v.w * inv
    else
        v4_zero(v)
    end
    return length
end

local function v4_normalized(v)
    local out = ffi_new(vector4, v)
    v4_normalize_in_place(out)
    return out
end

local function v4_lerp(a, b, t)
    return v4_new(lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t), lerp(a.w, b.w, t))
end

local function v4_min(a, b)
    return v4_new(math_min(a.x, b.x), math_min(a.y, b.y), math_min(a.z, b.z), math_min(a.w, b.w))
end

local function v4_max(a, b)
    return v4_new(math_max(a.x, b.x), math_max(a.y, b.y), math_max(a.z, b.z), math_max(a.w, b.w))
end

local function v4_abs(v)
    return v4_new(math_abs(v.x), math_abs(v.y), math_abs(v.z), math_abs(v.w))
end

local function v4_add(a, b)
    return v4_new(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w)
end

local function v4_scaled(v, s)
    return v4_new(v.x * s, v.y * s, v.z * s, v.w * s)
end

local function v4_multiply(a, b)
    if is_number(b) then
        return v4_scaled(a, b)
    elseif is_number(a) then
        return v4_scaled(b, a)
    end
    return v4_new(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w)
end

local function v4_divide(a, b)
    if is_number(b) then
        return v4_scaled(a, 1 / b)
    end
    return v4_new(a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w)
end

local function v4_negated(v)
    return v4_new(-v.x, -v.y, -v.z, -v.w)
end

local function v4_equal(a, b)
    return a.x == b.x and a.y == b.y and a.z == b.z and a.w == b.w
end

-- LuaJIT invokes a cdata __eq for mixed operands too (v == nil, v == 5)
local function v4_equal_guarded(a, b)
    if not ffi_istype(vector4, a) or not ffi_istype(vector4, b) then
        return false
    end
    return v4_equal(a, b)
end

local function v4_tostring(v)
    return string_format("Vector4D(%f, %f, %f, %f)", v4_unpack(v))
end

local function v4_construct(ct_, a, b, c, d)
    if a == nil then
        return ffi_new(ct_)
    elseif is_number(a) then
        return ffi_new(ct_, a, b or 0, c or 0, d or 0)
    elseif ffi_istype(ct_, a) then
        return ffi_new(ct_, a)
    elseif is_vector3(a) then
        return ffi_new(ct_, a.x, a.y, a.z, b or 0)
    end
    error("Vector4D: expected numbers, a Vector and w, or a Vector4D", 2)
end

local v4_methods = {
    Unpack = v4_unpack,
    Copy = v4_copy,
    Init = v4_init,
    Zero = v4_zero,
    Negate = v4_negate,
    MulAdd = v4_mul_add,
    Dot = v4_dot,
    Length = v4_length,
    LengthSqr = v4_lengthsqr,
    DistTo = v4_dist_to,
    DistToSqr = v4_dist_to_sqr,
    IsValid = v4_is_valid,
    IsZero = v4_is_zero,
    AsVector3D = v4_as_vector3d,
    AsVector2D = v4_as_vector2d,
    NormalizeInPlace = v4_normalize_in_place,
    Normalized = v4_normalized,
    Lerp = v4_lerp,
    Min = v4_min,
    Max = v4_max,
    Abs = v4_abs,
}

local v4_mt = {
    __new = v4_construct,
    __index = v4_methods,
    __tostring = v4_tostring,
    __eq = v4_equal_guarded,
    __add = v4_add,
    __sub = v4_subtract,
    __mul = v4_multiply,
    __div = v4_divide,
    __unm = v4_negated,
    __len = v4_length,
}

return { Vector4D = ffi_metatype(vector4, v4_mt) }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_sqrt = math.sqrt
local math_max = math.max
local math_min = math.min
local string_format = string.format
local type = type
local error = error

local FLT_MAX = 3.402823466e+38

local vector = ffi_typeof "Vector"
local vector_aligned = ffi_typeof "VectorAligned"
local aabb = ffi_typeof "AABB_t"

local function is_vector(value)
    return ffi_istype(vector, value) or ffi_istype(vector_aligned, value)
end

local function vector_new(x, y, z)
    return ffi_new(vector, x, y, z)
end

local function aabb_new(mins, maxs)
    return ffi_new(aabb, mins, maxs)
end

local function set_min(box, x, y, z)
    local m = box.m_vMinBounds
    m.x, m.y, m.z = x, y, z
end

local function set_max(box, x, y, z)
    local m = box.m_vMaxBounds
    m.x, m.y, m.z = x, y, z
end

local function aabb_copy(src, dst)
    local a, b = src.m_vMinBounds, dst.m_vMinBounds
    b.x, b.y, b.z = a.x, a.y, a.z
    a, b = src.m_vMaxBounds, dst.m_vMaxBounds
    b.x, b.y, b.z = a.x, a.y, a.z
end

local function aabb_init(box, mins, maxs)
    set_min(box, mins.x, mins.y, mins.z)
    set_max(box, maxs.x, maxs.y, maxs.z)
end

local function aabb_make_invalid(box)
    set_min(box, FLT_MAX, FLT_MAX, FLT_MAX)
    set_max(box, -FLT_MAX, -FLT_MAX, -FLT_MAX)
end

local function aabb_is_invalid(box)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    return mins.x > maxs.x or mins.y > maxs.y or mins.z > maxs.z
end

local function aabb_is_empty(box)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    return mins.x >= maxs.x or mins.y >= maxs.y or mins.z >= maxs.z
end

local function aabb_is_reasonable(box)
    return box.m_vMinBounds:IsReasonable() and box.m_vMaxBounds:IsReasonable()
end

local function aabb_get_center(box)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    return vector_new((maxs.x + mins.x) * 0.5, (maxs.y + mins.y) * 0.5, (maxs.z + mins.z) * 0.5)
end

local function aabb_get_size(box)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    return vector_new(maxs.x - mins.x, maxs.y - mins.y, maxs.z - mins.z)
end

local function aabb_get_bounding_radius(box)
    return (box.m_vMinBounds - aabb_get_center(box)):Length()
end

local function box_surface_area(mins, maxs)
    local dx, dy, dz = maxs.x - mins.x, maxs.y - mins.y, maxs.z - mins.z
    return 2 * (dx * dz + dx * dy + dy * dz)
end

local function compute_volume(mins, maxs)
    return (maxs.x - mins.x) * (maxs.y - mins.y) * (maxs.z - mins.z)
end

local function aabb_get_surface_area(box)
    return box_surface_area(box.m_vMinBounds, box.m_vMaxBounds)
end

local function aabb_get_volume(box)
    return compute_volume(box.m_vMinBounds, box.m_vMaxBounds)
end

-- bit 0 picks max x, bit 1 max y, bit 2 max z
local function aabb_corner(box, n)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    return vector_new(
        n % 2 >= 1 and maxs.x or mins.x,
        n % 4 >= 2 and maxs.y or mins.y,
        n % 8 >= 4 and maxs.z or mins.z)
end

local function aabb_length_of_smallest_dimension(box)
    return aabb_get_size(box):SmallestComponentValue()
end

local function aabb_length_of_largest_dimension(box)
    return aabb_get_size(box):LargestComponentValue()
end

local function aabb_add_point_to_bounds(box, p)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    mins.x, mins.y, mins.z = math_min(mins.x, p.x), math_min(mins.y, p.y), math_min(mins.z, p.z)
    maxs.x, maxs.y, maxs.z = math_max(maxs.x, p.x), math_max(maxs.y, p.y), math_max(maxs.z, p.z)
end

local function aabb_add_sphere_to_bounds(box, center, radius)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    mins.x, mins.y, mins.z = math_min(mins.x, center.x - radius), math_min(mins.y, center.y - radius), math_min(mins.z, center.z - radius)
    maxs.x, maxs.y, maxs.z = math_max(maxs.x, center.x + radius), math_max(maxs.y, center.y + radius), math_max(maxs.z, center.z + radius)
end

-- AddAABBToBounds(mins, maxs) or AddAABBToBounds(other)
local function aabb_add_aabb_to_bounds(box, a, b)
    local omin, omax
    if b == nil then
        omin, omax = a.m_vMinBounds, a.m_vMaxBounds
    else
        omin, omax = a, b
    end
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    mins.x, mins.y, mins.z = math_min(mins.x, omin.x), math_min(mins.y, omin.y), math_min(mins.z, omin.z)
    maxs.x, maxs.y, maxs.z = math_max(maxs.x, omax.x), math_max(maxs.y, omax.y), math_max(maxs.z, omax.z)
end

-- operator&=: shrink to the intersection
local function aabb_intersect_with(box, other)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    local omin, omax = other.m_vMinBounds, other.m_vMaxBounds
    mins.x, mins.y, mins.z = math_max(mins.x, omin.x), math_max(mins.y, omin.y), math_max(mins.z, omin.z)
    maxs.x, maxs.y, maxs.z = math_min(maxs.x, omax.x), math_min(maxs.y, omax.y), math_min(maxs.z, omax.z)
end

local function aabb_set_to_point(box, p)
    set_min(box, p.x, p.y, p.z)
    set_max(box, p.x, p.y, p.z)
end

local function aabb_ensure_min_size(box, min_size)
    local size = aabb_get_size(box)
    local hx = math_max(0, min_size.x - size.x) * 0.5
    local hy = math_max(0, min_size.y - size.y) * 0.5
    local hz = math_max(0, min_size.z - size.z) * 0.5
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    mins.x, mins.y, mins.z = mins.x - hx, mins.y - hy, mins.z - hz
    maxs.x, maxs.y, maxs.z = maxs.x + hx, maxs.y + hy, maxs.z + hz
end

local function aabb_move(box, delta)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    mins.x, mins.y, mins.z = mins.x + delta.x, mins.y + delta.y, mins.z + delta.z
    maxs.x, maxs.y, maxs.z = maxs.x + delta.x, maxs.y + delta.y, maxs.z + delta.z
end

-- Expand(radius) or Expand(Vector amount)
local function aabb_expand(box, amount)
    local ax, ay, az
    if type(amount) == "number" then
        ax, ay, az = amount, amount, amount
    else
        ax, ay, az = amount.x, amount.y, amount.z
    end
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    mins.x, mins.y, mins.z = mins.x - ax, mins.y - ay, mins.z - az
    maxs.x, maxs.y, maxs.z = maxs.x + ax, maxs.y + ay, maxs.z + az
end

local function calc_sqr_distance_to_aabb(mins, maxs, p)
    local dx = math_max(mins.x - p.x, 0) + math_max(p.x - maxs.x, 0)
    local dy = math_max(mins.y - p.y, 0) + math_max(p.y - maxs.y, 0)
    local dz = math_max(mins.z - p.z, 0) + math_max(p.z - maxs.z, 0)
    return dx * dx + dy * dy + dz * dz
end

local function calc_distance_to_aabb(mins, maxs, p)
    return math_sqrt(calc_sqr_distance_to_aabb(mins, maxs, p))
end

local function closest_point_on_aabb(mins, maxs, p)
    return vector_new(
        math_max(mins.x, math_min(p.x, maxs.x)),
        math_max(mins.y, math_min(p.y, maxs.y)),
        math_max(mins.z, math_min(p.z, maxs.z)))
end

local function aabb_get_min_dist_to_point(box, p)
    return calc_distance_to_aabb(box.m_vMinBounds, box.m_vMaxBounds, p)
end

local function aabb_get_min_axial_distance_to_point(box, p)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    local ix = math_max(0, p.x - maxs.x, mins.x - p.x)
    local iy = math_max(0, p.y - maxs.y, mins.y - p.y)
    local iz = math_max(0, p.z - maxs.z, mins.z - p.z)
    return math_max(ix, iy, iz)
end

local function aabb_distance_to(box, other)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    local omin, omax = other.m_vMinBounds, other.m_vMaxBounds
    local function axis(a0, a1, b0, b1)
        local d = a0 - b1
        if d < 0 then
            d = b0 - a1
        end
        return math_max(0, d)
    end
    local dx = axis(mins.x, maxs.x, omin.x, omax.x)
    local dy = axis(mins.y, maxs.y, omin.y, omax.y)
    local dz = axis(mins.z, maxs.z, omin.z, omax.z)
    return math_sqrt(dx * dx + dy * dy + dz * dz)
end

local function aabb_closest_point(box, p)
    return closest_point_on_aabb(box.m_vMinBounds, box.m_vMaxBounds, p)
end

local function aabb_overlaps(box, other)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    local omin, omax = other.m_vMinBounds, other.m_vMaxBounds
    if mins.x > omax.x or maxs.x < omin.x then return false end
    if mins.y > omax.y or maxs.y < omin.y then return false end
    if mins.z > omax.z or maxs.z < omin.z then return false end
    return true
end

local function aabb_contains_point(box, p)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    return p.x >= mins.x and p.y >= mins.y and p.z >= mins.z
        and p.x <= maxs.x and p.y <= maxs.y and p.z <= maxs.z
end

local function aabb_contains(box, other)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    local omin, omax = other.m_vMinBounds, other.m_vMaxBounds
    return omin.x >= mins.x and omin.y >= mins.y and omin.z >= mins.z
        and omax.x <= maxs.x and omax.y <= maxs.y and omax.z <= maxs.z
end

local function aabb_equal(a, b)
    return a.m_vMinBounds == b.m_vMinBounds and a.m_vMaxBounds == b.m_vMaxBounds
end

-- LuaJIT invokes a cdata __eq for mixed operands too (box == nil, box == 5)
local function aabb_equal_guarded(a, b)
    if not ffi_istype(aabb, a) or not ffi_istype(aabb, b) then
        return false
    end
    return aabb_equal(a, b)
end

-- operator+: union
local function aabb_add(a, b)
    local out = aabb_new(a.m_vMinBounds, a.m_vMaxBounds)
    aabb_add_aabb_to_bounds(out, b)
    return out
end

local function aabb_tostring(box)
    local mins, maxs = box.m_vMinBounds, box.m_vMaxBounds
    return string_format("AABB_t(%f, %f, %f | %f, %f, %f)", mins.x, mins.y, mins.z, maxs.x, maxs.y, maxs.z)
end

local function aabb_invalid()
    local out = ffi_new(aabb)
    aabb_make_invalid(out)
    return out
end

-- AABB_t() zero, AABB_t(mins, maxs), AABB_t(points) from a Lua array, AABB_t(other)
local function aabb_construct(ct_, a, b)
    if a == nil then
        return ffi_new(ct_)
    elseif ffi_istype(ct_, a) then
        return ffi_new(ct_, a)
    elseif is_vector(a) and is_vector(b) then
        local out = ffi_new(ct_)
        aabb_init(out, a, b)
        return out
    elseif type(a) == "table" then
        local out = ffi_new(ct_)
        aabb_make_invalid(out)
        for i = 1, #a do
            aabb_add_point_to_bounds(out, a[i])
        end
        return out
    end
    error("AABB_t: expected nothing, mins and maxs, an array of points, or an AABB_t", 2)
end

local aabb_methods = {
    Copy = aabb_copy,
    Init = aabb_init,
    MakeInvalid = aabb_make_invalid,
    IsInvalid = aabb_is_invalid,
    IsEmpty = aabb_is_empty,
    IsReasonable = aabb_is_reasonable,
    GetCenter = aabb_get_center,
    GetSize = aabb_get_size,
    GetBoundingRadius = aabb_get_bounding_radius,
    GetSurfaceArea = aabb_get_surface_area,
    GetVolume = aabb_get_volume,
    Corner = aabb_corner,
    LengthOfSmallestDimension = aabb_length_of_smallest_dimension,
    LengthOfLargestDimension = aabb_length_of_largest_dimension,
    AddPointToBounds = aabb_add_point_to_bounds,
    AddSphereToBounds = aabb_add_sphere_to_bounds,
    AddAABBToBounds = aabb_add_aabb_to_bounds,
    IntersectWith = aabb_intersect_with,
    SetToPoint = aabb_set_to_point,
    EnsureMinSize = aabb_ensure_min_size,
    Move = aabb_move,
    Expand = aabb_expand,
    GetMinDistToPoint = aabb_get_min_dist_to_point,
    GetMinAxialDistanceToPoint = aabb_get_min_axial_distance_to_point,
    DistanceTo = aabb_distance_to,
    ClosestPoint = aabb_closest_point,
    Overlaps = aabb_overlaps,
    ContainsPoint = aabb_contains_point,
    Contains = aabb_contains,
    Invalid = aabb_invalid,
}

local aabb_mt = {
    __new = aabb_construct,
    __index = aabb_methods,
    __tostring = aabb_tostring,
    __eq = aabb_equal_guarded,
    __add = aabb_add,
}

return { AABB_t = ffi_metatype(aabb, aabb_mt) }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local ffi_cast = ffi.cast
local math_abs = math.abs
local string_format = string.format
local type = type
local error = error

local VP_EPSILON = 0.01
local FLT_MAX = 3.402823466e+38

local vector = ffi_typeof "Vector"
local vector_aligned = ffi_typeof "VectorAligned"
local vector4 = ffi_typeof "Vector4D"
local vplane = ffi_typeof "VPlane"
local frustum = ffi_typeof "Frustum_t"
local uint32_ptr = ffi_typeof "uint32_t *"

local SideType = {
    SIDE_FRONT = 0,
    SIDE_BACK = 1,
    SIDE_ON = 2,
}

local function is_number(value)
    return type(value) == "number"
end

local function is_vector(value)
    return ffi_istype(vector, value) or ffi_istype(vector_aligned, value)
end

local function vector_new(x, y, z)
    return ffi_new(vector, x, y, z)
end

local function dot(a, b)
    return a.x * b.x + a.y * b.y + a.z * b.z
end

local function set_normal(plane, x, y, z)
    local n = plane.m_Normal
    n.x, n.y, n.z = x, y, z
end

local function plane_init(plane, normal, dist)
    set_normal(plane, normal.x, normal.y, normal.z)
    plane.m_Dist = dist
end

local function plane_init_from_point_and_normal(plane, pos, normal)
    set_normal(plane, normal.x, normal.y, normal.z)
    plane.m_Normal:NormalizeInPlace()
    plane.m_Dist = dot(pos, plane.m_Normal)
end

local function plane_init_from_clockwise_points(plane, a, b, c)
    plane_init_from_point_and_normal(plane, a, (c - a):Cross(b - a))
end

local function plane_copy(src, dst)
    plane_init(dst, src.m_Normal, src.m_Dist)
end

local function plane_dist_to(plane, p)
    return dot(p, plane.m_Normal) - plane.m_Dist
end

local function plane_is_zero(plane)
    return plane.m_Dist == 0 and plane.m_Normal:IsZero(1.0e-9)
end

local function plane_get_point_on_plane(plane)
    local n = plane.m_Normal
    local d = plane.m_Dist
    return vector_new(n.x * d, n.y * d, n.z * d)
end

local function plane_snap_point_to_plane(plane, p)
    local d = plane_dist_to(plane, p)
    local n = plane.m_Normal
    return vector_new(p.x - n.x * d, p.y - n.y * d, p.z - n.z * d)
end

local function plane_calculate_closest_point_on_plane(plane, p)
    local reference = plane_get_point_on_plane(plane)
    local to_point = p - reference
    return reference + (to_point - plane.m_Normal * dot(to_point, plane.m_Normal))
end

local function plane_get_point_side(plane, p, epsilon)
    epsilon = epsilon or VP_EPSILON
    local d = plane_dist_to(plane, p)
    if d >= epsilon then
        return SideType.SIDE_FRONT
    elseif d <= -epsilon then
        return SideType.SIDE_BACK
    end
    return SideType.SIDE_ON
end

local function plane_get_point_side_exact(plane, p)
    return plane_dist_to(plane, p) > 0 and SideType.SIDE_FRONT or SideType.SIDE_BACK
end

local function plane_point_in_front(plane, p)
    return plane_dist_to(plane, p) > 0
end

-- extreme point of the box along a direction
local function support(dx, dy, dz, mins, maxs)
    return vector_new(
        dx >= 0 and maxs.x or mins.x,
        dy >= 0 and maxs.y or mins.y,
        dz >= 0 and maxs.z or mins.z)
end

-- BoxOnPlaneSide(mins, maxs) or BoxOnPlaneSide(AABB_t)
local function plane_box_on_plane_side(plane, mins, maxs)
    if maxs == nil then
        mins, maxs = mins.m_vMinBounds, mins.m_vMaxBounds
    end
    local n = plane.m_Normal
    if plane_dist_to(plane, support(n.x, n.y, n.z, mins, maxs)) < 0 then
        return SideType.SIDE_BACK
    end
    if plane_dist_to(plane, support(-n.x, -n.y, -n.z, mins, maxs)) > 0 then
        return SideType.SIDE_FRONT
    end
    return SideType.SIDE_ON
end

-- reflect a point to the other side of the plane, in place
local function plane_reflect_point(plane, p)
    local n = plane.m_Normal
    local k = 2 * (dot(p, n) - plane.m_Dist)
    p.x, p.y, p.z = p.x - k * n.x, p.y - k * n.y, p.z - k * n.z
end

local function plane_reflect_direction(plane, dir)
    local n = plane.m_Normal
    local k = 2 * dot(dir, n)
    dir.x, dir.y, dir.z = dir.x - k * n.x, dir.y - k * n.y, dir.z - k * n.z
end

-- Ax + By + Cz + D = 0 as a Vector4D
local function plane_convert_to_plane_equation(plane)
    local n = plane.m_Normal
    return ffi_new(vector4, n.x, n.y, n.z, -plane.m_Dist)
end

local function plane_flip(plane)
    local n = plane.m_Normal
    return ffi_new(vplane, vector_new(-n.x, -n.y, -n.z), -plane.m_Dist)
end

-- ok, point
local function plane_intersect_line_segment(plane, start, stop)
    local d1, d2 = plane_dist_to(plane, start), plane_dist_to(plane, stop)
    if math_abs(d1 - d2) < 0.001 then
        if math_abs(d1) < 0.001 then
            return true, vector_new(start.x, start.y, start.z)
        end
        return false, nil
    end
    local t = -d1 / (d2 - d1)
    if t >= 0 and t <= 1 then
        return true, start + (stop - start) * t
    end
    return false, nil
end

-- ok, point1, point2: two points on the intersection line
local function plane_intersect_with_plane(plane, other)
    local n1, n2 = plane.m_Normal, other.m_Normal
    local inter = dot(n1, n2)
    if 1 - math_abs(inter) <= 0.00001 then
        return false, nil, nil
    end
    local determinant = dot(n1, n1) * dot(n2, n2) - inter * inter
    local coef1 = (dot(n2 * plane.m_Dist, n2) - dot(n1 * other.m_Dist, n2)) / determinant
    local coef2 = (dot(n1 * other.m_Dist, n1) - dot(n1 * plane.m_Dist, n2)) / determinant
    local p1 = n1 * coef1 + n2 * coef2
    local p2 = p1 + n1:Cross(n2)
    return true, p1, p2
end

local function plane_equal(a, b)
    return a.m_Normal == b.m_Normal and a.m_Dist == b.m_Dist
end

-- LuaJIT invokes a cdata __eq for mixed operands too (plane == nil, plane == 5)
local function plane_equal_guarded(a, b)
    if not ffi_istype(vplane, a) or not ffi_istype(vplane, b) then
        return false
    end
    return plane_equal(a, b)
end

local function plane_tostring(plane)
    local n = plane.m_Normal
    return string_format("VPlane(%f, %f, %f | %f)", n.x, n.y, n.z, plane.m_Dist)
end

-- VPlane(), VPlane(normal, dist), VPlane(normal, point), VPlane(a, b, c) clockwise, VPlane(other)
local function plane_construct(ct_, a, b, c)
    local out = ffi_new(ct_)
    if a == nil then
        return out
    elseif ffi_istype(ct_, a) then
        plane_copy(a, out)
    elseif is_vector(a) and is_number(b) then
        plane_init(out, a, b)
    elseif is_vector(a) and is_vector(b) and is_vector(c) then
        plane_init_from_clockwise_points(out, a, b, c)
    elseif is_vector(a) and is_vector(b) then
        plane_init_from_point_and_normal(out, b, a)
    else
        error("VPlane: expected nothing, normal and distance, normal and point, three clockwise points, or a VPlane", 2)
    end
    return out
end

local plane_methods = {
    Init = plane_init,
    InitFromPointAndNormal = plane_init_from_point_and_normal,
    InitFromClockwisePoints = plane_init_from_clockwise_points,
    Copy = plane_copy,
    DistTo = plane_dist_to,
    IntersectLineSegment = plane_intersect_line_segment,
    GetPointSide = plane_get_point_side,
    GetPointSideExact = plane_get_point_side_exact,
    BoxOnPlaneSide = plane_box_on_plane_side,
    PointInFront = plane_point_in_front,
    ReflectPoint = plane_reflect_point,
    ReflectDirection = plane_reflect_direction,
    ConvertToPlaneEquation = plane_convert_to_plane_equation,
    Flip = plane_flip,
    GetPointOnPlane = plane_get_point_on_plane,
    SnapPointToPlane = plane_snap_point_to_plane,
    CalculateClosestPointOnPlane = plane_calculate_closest_point_on_plane,
    IntersectWithPlane = plane_intersect_with_plane,
    IsZero = plane_is_zero,
}

local plane_mt = {
    __new = plane_construct,
    __index = plane_methods,
    __tostring = plane_tostring,
    __eq = plane_equal_guarded,
}

local VPlane = ffi_metatype(vplane, plane_mt)

-- Frustum_t: six planes packed four per fourplanes_t in SIMD lanes, normals pointing inward. Unused lanes
-- hold a zero normal with a -FLT_MAX distance so they never cull.

local ALL_BITS = 0xFFFFFFFF

local function lane_of(index)
    if index < 4 then
        return 0, index
    end
    return 1, index - 4
end

local function frustum_set_plane(fr, index, plane)
    local group, lane = lane_of(index)
    local p = fr.m_Planes[group]
    local n = plane.m_Normal
    p.nX[lane], p.nY[lane], p.nZ[lane], p.dist[lane] = n.x, n.y, n.z, plane.m_Dist
    p.nXAbs[lane], p.nYAbs[lane], p.nZAbs[lane] = math_abs(n.x), math_abs(n.y), math_abs(n.z)
    ffi_cast(uint32_ptr, p.xSign)[lane] = n.x < 0 and ALL_BITS or 0
    ffi_cast(uint32_ptr, p.ySign)[lane] = n.y < 0 and ALL_BITS or 0
    ffi_cast(uint32_ptr, p.zSign)[lane] = n.z < 0 and ALL_BITS or 0
end

local function frustum_get_plane(fr, index)
    local group, lane = lane_of(index)
    local p = fr.m_Planes[group]
    return ffi_new(vplane, vector_new(p.nX[lane], p.nY[lane], p.nZ[lane]), p.dist[lane])
end

local function frustum_clear(fr)
    for group = 0, 1 do
        local p = fr.m_Planes[group]
        for lane = 0, 3 do
            p.nX[lane], p.nY[lane], p.nZ[lane], p.dist[lane] = 0, 0, 0, -FLT_MAX
            p.nXAbs[lane], p.nYAbs[lane], p.nZAbs[lane] = 0, 0, 0
            p.xSign[lane], p.ySign[lane], p.zSign[lane] = 0, 0, 0
        end
    end
end

-- SetPlanes(list): a Lua array of up to 8 VPlane values
local function frustum_set_planes(fr, planes)
    frustum_clear(fr)
    for i = 1, #planes do
        frustum_set_plane(fr, i - 1, planes[i])
    end
end

local function frustum_get_planes(fr, count)
    local out = {}
    for i = 0, (count or 6) - 1 do
        out[i + 1] = frustum_get_plane(fr, i)
    end
    return out
end

-- true when the point is behind any plane
local function frustum_cull_point(fr, p)
    for group = 0, 1 do
        local pl = fr.m_Planes[group]
        for lane = 0, 3 do
            if pl.nX[lane] * p.x + pl.nY[lane] * p.y + pl.nZ[lane] * p.z < pl.dist[lane] then
                return true
            end
        end
    end
    return false
end

-- true when the box is entirely behind any plane; CullBox(mins, maxs) or CullBox(AABB_t)
local function frustum_cull_box(fr, mins, maxs)
    if maxs == nil then
        mins, maxs = mins.m_vMinBounds, mins.m_vMaxBounds
    end
    for group = 0, 1 do
        local pl = fr.m_Planes[group]
        for lane = 0, 3 do
            local nx, ny, nz = pl.nX[lane], pl.nY[lane], pl.nZ[lane]
            local px = nx >= 0 and maxs.x or mins.x
            local py = ny >= 0 and maxs.y or mins.y
            local pz = nz >= 0 and maxs.z or mins.z
            if nx * px + ny * py + nz * pz < pl.dist[lane] then
                return true
            end
        end
    end
    return false
end

local function frustum_tostring(fr)
    return string_format("Frustum_t(%s | %s | %s | %s | %s | %s)",
        tostring(frustum_get_plane(fr, 0)), tostring(frustum_get_plane(fr, 1)), tostring(frustum_get_plane(fr, 2)),
        tostring(frustum_get_plane(fr, 3)), tostring(frustum_get_plane(fr, 4)), tostring(frustum_get_plane(fr, 5)))
end

-- Frustum_t() with no planes, Frustum_t(list of VPlane), Frustum_t(other)
local function frustum_construct(ct_, a)
    local out = ffi_new(ct_)
    if a == nil then
        frustum_clear(out)
    elseif ffi_istype(ct_, a) then
        ffi.copy(out, a, ffi.sizeof(ct_))
    elseif type(a) == "table" then
        frustum_set_planes(out, a)
    else
        error("Frustum_t: expected nothing, an array of VPlane, or a Frustum_t", 2)
    end
    return out
end

local frustum_methods = {
    SetPlane = frustum_set_plane,
    GetPlane = frustum_get_plane,
    SetPlanes = frustum_set_planes,
    GetPlanes = frustum_get_planes,
    Clear = frustum_clear,
    CullPoint = frustum_cull_point,
    CullBox = frustum_cull_box,
}

local frustum_mt = {
    __new = frustum_construct,
    __index = frustum_methods,
    __tostring = frustum_tostring,
}

return {
    VPlane = VPlane,
    Frustum_t = ffi_metatype(frustum, frustum_mt),
    SideType = SideType,
}

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local ffi_metatype = ffi.metatype
local math_max = math.max
local math_min = math.min
local string_format = string.format
local type = type
local error = error

local rect = ffi_typeof "Rect_t"

local function rect_clear(r)
    r.x, r.y, r.width, r.height = 0, 0, 0, 0
end

local function rect_copy(src, dst)
    dst.x, dst.y, dst.width, dst.height = src.x, src.y, src.width, src.height
end

local function rect_unpack(r)
    return r.x, r.y, r.width, r.height
end

local function rect_size(r)
    return r.width * r.height
end

local function rect_is_empty(r)
    return r.width <= 0 or r.height <= 0
end

local function rect_maximum_x(r)
    return r.x + r.width - 1
end

local function rect_maximum_y(r)
    return r.y + r.height - 1
end

local function rect_intersects(r, other)
    if r.x + r.width <= other.x or other.x + other.width <= r.x then
        return false
    end
    if r.y + r.height <= other.y or other.y + other.height <= r.y then
        return false
    end
    return true
end

local function rect_contains(r, other)
    return other.x >= r.x and other.y >= r.y
        and rect_maximum_x(other) <= rect_maximum_x(r) and rect_maximum_y(other) <= rect_maximum_y(r)
end

local function rect_contains_point(r, px, py)
    return px >= r.x and py >= r.y and px <= rect_maximum_x(r) and py <= rect_maximum_y(r)
end

local function rect_set_from_max_mins(r, min_x, min_y, max_x, max_y)
    r.x, r.y = min_x, min_y
    r.width, r.height = 1 + max_x - min_x, 1 + max_y - min_y
end

-- operator&=: shrink to the intersection
local function rect_intersect_with(r, other)
    rect_set_from_max_mins(r, math_max(r.x, other.x), math_max(r.y, other.y),
        math_min(rect_maximum_x(r), rect_maximum_x(other)), math_min(rect_maximum_y(r), rect_maximum_y(other)))
end

local function rect_union(r, other)
    rect_set_from_max_mins(r, math_min(r.x, other.x), math_min(r.y, other.y),
        math_max(rect_maximum_x(r), rect_maximum_x(other)), math_max(rect_maximum_y(r), rect_maximum_y(other)))
end

local function rect_equal(a, b)
    return a.x == b.x and a.width == b.width and a.y == b.y and a.height == b.height
end

-- LuaJIT invokes a cdata __eq for mixed operands too (r == nil, r == 5)
local function rect_equal_guarded(a, b)
    if not ffi_istype(rect, a) or not ffi_istype(rect, b) then
        return false
    end
    return rect_equal(a, b)
end

local function rect_tostring(r)
    return string_format("Rect_t(%d, %d, %d, %d)", r.x, r.y, r.width, r.height)
end

local function rect_construct(ct_, a, b, c, d)
    if a == nil then
        return ffi_new(ct_)
    elseif type(a) == "number" then
        return ffi_new(ct_, a, b or 0, c or 0, d or 0)
    elseif ffi_istype(ct_, a) then
        return ffi_new(ct_, a)
    end
    error("Rect_t: expected nothing, x, y, width, height, or a Rect_t", 2)
end

local rect_methods = {
    Clear = rect_clear,
    Copy = rect_copy,
    Unpack = rect_unpack,
    Size = rect_size,
    IsEmpty = rect_is_empty,
    MaximumX = rect_maximum_x,
    MaximumY = rect_maximum_y,
    Intersects = rect_intersects,
    Contains = rect_contains,
    ContainsPoint = rect_contains_point,
    SetFromMaxMins = rect_set_from_max_mins,
    IntersectWith = rect_intersect_with,
    Union = rect_union,
}

local rect_mt = {
    __new = rect_construct,
    __index = rect_methods,
    __tostring = rect_tostring,
    __eq = rect_equal_guarded,
}

return { Rect_t = ffi_metatype(rect, rect_mt) }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
do
local exports = (function()
local ffi = require "ffi"

local ffi_new = ffi.new
local ffi_typeof = ffi.typeof
local ffi_istype = ffi.istype
local math_sqrt = math.sqrt
local math_abs = math.abs
local math_floor = math.floor
local math_fmod = math.fmod
local math_max = math.max
local math_min = math.min
local math_sin = math.sin
local math_cos = math.cos
local math_asin = math.asin
local math_acos = math.acos
local math_atan2 = math.atan2
local math_exp = math.exp
local math_log = math.log
local math_pow = math.pow
local math_rad = math.rad
local math_deg = math.deg
local math_frexp = math.frexp
local math_pi = math.pi
local type = type
local error = error

local FLT_MIN = 1.175494351e-38
local FLT_EPSILON = 1.192092896e-07

local vector = ffi_typeof "Vector"
local vector_aligned = ffi_typeof "VectorAligned"
local angle = ffi_typeof "QAngle"
local quaternion = ffi_typeof "Quaternion"
local quaternion_storage = ffi_typeof "QuaternionStorage"
local radian_euler = ffi_typeof "RadianEuler"
local rotation_vector = ffi_typeof "RotationVector"
local matrix3x4 = ffi_typeof "matrix3x4_t"
local matrix3x4a = ffi_typeof "matrix3x4a_t"
local vmatrix = ffi_typeof "VMatrix"
local ctransform = ffi_typeof "CTransform"
local transform_float4 = ffi_typeof "float[4]"
local transform_float = ffi_typeof "float"

local function is_number(value)
    return type(value) == "number"
end

local function is_quaternion(value)
    return ffi_istype(quaternion, value) or ffi_istype(quaternion_storage, value)
end

local function is_matrix(value)
    return ffi_istype(matrix3x4, value) or ffi_istype(matrix3x4a, value)
end

local function is_transform(value)
    return ffi_istype(ctransform, value)
end

local function clamp(x, min, max)
    return math_max(min, math_min(max, x))
end

local function sqr(x)
    return x * x
end

local function vector_new(x, y, z)
    return ffi_new(vector, x, y, z)
end

-- same-typed output for a Vector or VectorAligned input
local function vector_like(v, x, y, z)
    if ffi_istype(vector_aligned, v) then
        return ffi_new(vector_aligned, x, y, z, 0)
    end
    return ffi_new(vector, x, y, z)
end

-- same-typed output for a Quaternion or QuaternionStorage input
local function quaternion_like(q, x, y, z, w)
    if ffi_istype(quaternion_storage, q) then
        return ffi_new(quaternion_storage, x, y, z, w)
    end
    return ffi_new(quaternion, x, y, z, w)
end

local function copy_of(value)
    return ffi_new(ffi_typeof(value), value)
end

-- FloatsAreEqual: compares mantissas after aligning exponents, loosening near zero
local function floats_are_equal(f1, f2, tolerance)
    local frac1, exp1 = math_frexp(f1)
    local frac2, exp2 = math_frexp(f2)
    if exp1 < exp2 then
        exp1, exp2 = exp2, exp1
        frac1, frac2 = frac2, frac1
    end
    if exp1 <= -18 then
        return true
    end
    if exp1 <= -15 then
        tolerance = tolerance * (-15 - exp1 + 2)
    end
    if exp1 ~= exp2 then
        frac2 = frac2 / 2 ^ (exp1 - exp2)
    end
    return math_abs(frac1 - frac2) <= tolerance
end

local mathlib = {}

--- Angles

local function angle_normalize(degrees)
    return degrees - math_floor(degrees * (1 / 360) + 0.5) * 360
end

local function angle_normalize_positive(degrees)
    local normalized = angle_normalize(degrees)
    if normalized < 0 then
        normalized = normalized + 360
    end
    return normalized
end

mathlib.AngleNormalize = angle_normalize
mathlib.AngleNormalizePositive = angle_normalize_positive
mathlib.AngleMod = angle_normalize_positive

function mathlib.AngleDiff(dest, src)
    local delta = math_fmod(dest - src, 360)
    if dest > src then
        if delta >= 180 then
            delta = delta - 360
        end
    else
        if delta <= -180 then
            delta = delta + 360
        end
    end
    return delta
end

function mathlib.UTIL_VecToYaw(forward)
    if forward.y == 0 and forward.x == 0 then
        return 0
    end
    local yaw = math_deg(math_atan2(forward.y, forward.x))
    if yaw < 0 then
        yaw = yaw + 360
    end
    return yaw
end

-- unlike Vector.ToAngle, the engine form returns pitch and yaw in [0, 360)
function mathlib.QAngleFromForwardVector(forward, pseudo_up)
    if pseudo_up then
        local left = pseudo_up:Cross(forward)
        left:NormalizeInPlace()
        local xy_dist = math_sqrt(forward.x * forward.x + forward.y * forward.y)
        if xy_dist > 0.001 then
            local up_z = left.y * forward.x - left.x * forward.y
            return ffi_new(angle,
                math_deg(math_atan2(-forward.z, xy_dist)),
                math_deg(math_atan2(forward.y, forward.x)),
                math_deg(math_atan2(left.z, up_z)))
        end
        return ffi_new(angle,
            math_deg(math_atan2(-forward.z, xy_dist)),
            math_deg(math_atan2(-left.x, left.y)),
            0)
    end

    local yaw, pitch
    if forward.y == 0 and forward.x == 0 then
        yaw = 0
        pitch = forward.z > 0 and 270 or 90
    else
        yaw = math_deg(math_atan2(forward.y, forward.x))
        if yaw < 0 then
            yaw = yaw + 360
        end
        local tmp = math_sqrt(forward.x * forward.x + forward.y * forward.y)
        pitch = math_deg(math_atan2(-forward.z, tmp))
        if pitch < 0 then
            pitch = pitch + 360
        end
    end
    return ffi_new(angle, pitch, yaw, 0)
end

function mathlib.QAngleToVectorsFLU(ang)
    return ang:GetLeftVectors()
end

--- Vectors

function mathlib.VectorLerp(a, b, t)
    return a:Lerp(b, t)
end

mathlib.InterpolateVectors = mathlib.VectorLerp

function mathlib.VectorVectorsFLU(forward)
    return forward:GetLeftVectors()
end

-- rotate about the Z axis
function mathlib.VectorYawRotate(v, yaw)
    local r = math_rad(yaw)
    local s, c = math_sin(r), math_cos(r)
    return vector_like(v, v.x * c - v.y * s, v.x * s + v.y * c, v.z)
end

local function remap_val(val, a, b, c, d)
    if a == b then
        return val - b >= 0 and d or c
    end
    return c + (d - c) * (val - a) / (b - a)
end

-- a perpendicular that varies smoothly as the input approaches straight up (input must be unit length)
local function vector_perpendicular_to_vector(v)
    local left = v.y * v.y
    local out = vector_new(remap_val(left, 0, 1, v.z, 1), 0, -v.x)
    out:NormalizeInPlace()
    local dot = out:Dot(v)
    out = out - v * dot
    out:NormalizeInPlace()
    return out
end

mathlib.VectorPerpendicularToVector = vector_perpendicular_to_vector

-- orthogonalize and normalize up against forward
function mathlib.VectorOrthoNormalToVector(up, forward)
    local orthogonal = up - forward * up:Dot(forward)
    local length = orthogonal:Length()
    if length < FLT_EPSILON then
        return vector_perpendicular_to_vector(forward)
    end
    return orthogonal / length
end

local function calc_closest_point_to_line_t(p, a, b)
    local dir = b - a
    local div = dir:Dot(dir)
    if div < 0.00001 then
        return 0, dir
    end
    return (dir:Dot(p) - dir:Dot(a)) / div, dir
end

mathlib.CalcClosestPointToLineT = calc_closest_point_to_line_t

function mathlib.CalcClosestPointOnLineSegment(p, a, b)
    local t, dir = calc_closest_point_to_line_t(p, a, b)
    t = clamp(t, 0, 1)
    return a + dir * t, t
end

function mathlib.PointWithinViewAngle(src, target, look, cos_half_fov)
    local delta = target - src
    local cos_diff = look:Dot(delta)

    if cos_half_fov <= 0 then
        if cos_diff > 0 then
            return true
        end
        local len2 = delta:LengthSqr()
        return cos_diff * cos_diff <= len2 * cos_half_fov * cos_half_fov
    end

    if cos_diff < 0 then
        return false
    end
    local len2 = delta:LengthSqr()
    return cos_diff * cos_diff >= len2 * cos_half_fov * cos_half_fov
end

-- move value toward target by at most speed; numbers or vectors
function mathlib.Approach(target, value, speed)
    if is_number(target) then
        local delta = target - value
        if delta > speed then
            return value + speed
        elseif delta < -speed then
            return value - speed
        end
        return target
    end

    local diff = target - value
    local delta = diff:Length()
    if delta > speed then
        return value + diff * (speed / delta)
    end
    return copy_of(target)
end

--- Scalars

mathlib.RemapVal = remap_val

function mathlib.RemapValClamped(val, a, b, c, d)
    if a == b then
        return val - b >= 0 and d or c
    end
    local clamped = clamp((val - a) / (b - a), 0, 1)
    return c + (d - c) * clamped
end

local function truncate(x)
    if x >= 0 then
        return math_floor(x)
    end
    return -math_floor(-x)
end

function mathlib.RemapIntVal(val, a, b, c, d)
    if a == b then
        return val - b >= 0 and d or c
    end
    return c + truncate((d - c) * (val - a) / (b - a))
end

function mathlib.RemapIntValClamped(val, a, b, c, d)
    if a == b then
        return val - b >= 0 and d or c
    end
    if val <= a then
        return c
    end
    if val >= b then
        return d
    end
    return c + truncate((d - c) * ((val - a) / (b - a)))
end

local function simple_spline(t)
    return t * t * (3 - 2 * t)
end

mathlib.SimpleSpline = simple_spline

function mathlib.SimpleSplineRemapVal(val, a, b, c, d)
    if a == b then
        return val >= b and d or c
    end
    return c + (d - c) * simple_spline((val - a) / (b - a))
end

function mathlib.SimpleSplineRemapValClamped(val, a, b, c, d)
    if a == b then
        return val >= b and d or c
    end
    return c + (d - c) * simple_spline(clamp((val - a) / (b - a), 0, 1))
end

function mathlib.FLerp(f1, f2, i1, i2, x)
    return f1 + (f2 - f1) * (x - i1) / (i2 - i1)
end

-- engine argument order: the percent comes first; works for numbers and every vector type
function mathlib.Lerp(percent, a, b)
    return a + (b - a) * percent
end

function mathlib.Snap(value, step)
    if is_number(value) then
        return math_floor(value / step + 0.5) * step
    end
    return vector_like(value,
        math_floor(value.x / step + 0.5) * step,
        math_floor(value.y / step + 0.5) * step,
        math_floor(value.z / step + 0.5) * step)
end

function mathlib.Sign(x)
    return x >= 0 and 1 or -1
end

function mathlib.WrapInt(x, limit)
    if x >= limit then
        return x % limit
    end
    if x < 0 then
        return x + limit * math_floor((-x + limit - 1) / limit)
    end
    return x
end

function mathlib.Clamp(value, min, max)
    if is_number(value) then
        if value < min then
            return min
        elseif value > max then
            return max
        end
        return value
    end
    return vector_like(value,
        clamp(value.x, min.x, max.x),
        clamp(value.y, min.y, max.y),
        clamp(value.z, min.z, max.z))
end

--- Damping and easing

local function bias(x, amount)
    x = clamp(x, 0, 1)
    amount = clamp(amount, FLT_MIN, 1)
    return x / (((1 / amount) - 2) * (1 - x) + 1)
end

mathlib.Bias = bias

function mathlib.Gain(x, amount)
    if x < 0.5 then
        return 0.5 * bias(2 * x, 1 - amount)
    end
    return 1 - 0.5 * bias(2 - 2 * x, 1 - amount)
end

local function bias_perlin(x, amount)
    x = clamp(x, 0, 1)
    amount = clamp(amount, 0, 1)
    return math_pow(x, math_log(amount) * -1.4427)
end

mathlib.Bias_Perlin = bias_perlin

function mathlib.Gain_Perlin(x, amount)
    if x < 0.5 then
        return 0.5 * bias_perlin(2 * x, 1 - amount)
    end
    return 1 - 0.5 * bias_perlin(2 - 2 * x, 1 - amount)
end

function mathlib.SmoothCurve(x)
    return (1 - math_cos(x * math_pi)) * 0.5
end

--- Quaternions

local function q_dot(a, b)
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w
end

-- normalized (x, y, z, w) in q's ctype; zero length falls back to identity
local function q_normalized_like(q, x, y, z, w)
    local length = math_sqrt(x * x + y * y + z * z + w * w)
    if length == 0 then
        return quaternion_like(q, 0, 0, 0, 1)
    end
    local inv = 1 / length
    return quaternion_like(q, x * inv, y * inv, z * inv, w * inv)
end

-- q or -q, whichever is closer to p
local function quaternion_align(p, q)
    local a = sqr(p.x - q.x) + sqr(p.y - q.y) + sqr(p.z - q.z) + sqr(p.w - q.w)
    local b = sqr(p.x + q.x) + sqr(p.y + q.y) + sqr(p.z + q.z) + sqr(p.w + q.w)
    if a > b then
        return quaternion_like(q, -q.x, -q.y, -q.z, -q.w)
    end
    return copy_of(q)
end

mathlib.QuaternionAlign = quaternion_align

-- the engine's polynomial approximation of spherical interpolation
local function quaternion_slerp(p, q, t)
    local ca = q_dot(p, q)
    local d = math_abs(ca)
    local A = 1.0904 + d * (-3.2452 + d * (3.55645 - d * 1.43519))
    local B = 0.848013 + d * (-1.06021 + d * 0.215638)
    local k = A * sqr(t - 0.5) + B
    local ot = t + t * (t - 0.5) * (t - 1) * k
    local pt = 1 - ot
    local qt = ca > 0 and ot or -ot
    return q_normalized_like(p,
        p.x * pt + q.x * qt,
        p.y * pt + q.y * qt,
        p.z * pt + q.z * qt,
        p.w * pt + q.w * qt)
end

mathlib.QuaternionSlerp = quaternion_slerp

local function quaternion_blend_no_align(p, q, t)
    local sclp = 1 - t
    return q_normalized_like(p,
        p.x * sclp + q.x * t,
        p.y * sclp + q.y * t,
        p.z * sclp + q.z * t,
        p.w * sclp + q.w * t)
end

mathlib.QuaternionBlendNoAlign = quaternion_blend_no_align

local function quaternion_blend(p, q, t)
    return quaternion_blend_no_align(p, quaternion_align(p, q), t)
end

mathlib.QuaternionBlend = quaternion_blend

function mathlib.QuaternionMult(p, q)
    return p * q
end

function mathlib.QuaternionDiff(q_to, q_from)
    local inverse = q_from:Conjugate()
    return (q_to * quaternion_align(q_to, inverse)):Normalized()
end

function mathlib.QuaternionAngleDiff(p, q)
    local diff = p * quaternion_align(p, q:Conjugate())
    local axis_length = math_sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z)
    return math_deg(2 * math_asin(math_min(1, axis_length)))
end

function mathlib.QuaternionAxisAngle(q)
    return q:GetAxis(), q:GetAngleDegrees()
end

function mathlib.QuaternionIdentityBlend(p, t)
    local sclp = 1 - t
    local w = p.w * sclp
    if p.w < 0 then
        w = w - t
    else
        w = w + t
    end
    return q_normalized_like(p, p.x * sclp, p.y * sclp, p.z * sclp, w)
end

-- QuaternionLookAt: orthonormalise the reference up against forward, build FLU, convert
local function quaternion_look_at(forward, reference_up)
    local fwd = vector_new(forward.x, forward.y, forward.z):Normalized()
    local ratio = fwd:Dot(reference_up)
    local up = (vector_new(reference_up.x, reference_up.y, reference_up.z) - fwd * ratio):Normalized()
    local right = fwd:Cross(up):Normalized()
    return matrix3x4(fwd, -right, up, vector_new(0, 0, 0)):ToQuaternion()
end

mathlib.QuaternionLookAt = quaternion_look_at

function mathlib.QuaternionFromForwardVector(forward)
    if forward.y == 0 and forward.x == 0 then
        if forward.z > 0 then
            return quaternion_look_at(forward, vector_new(-1, 0, 0))
        end
        return quaternion_look_at(forward, vector_new(1, 0, 0))
    end
    return quaternion_look_at(forward, vector_new(0, 0, 1))
end

function mathlib.AngleQuaternion(ang)
    return quaternion(ang)
end

function mathlib.AxisAngleQuaternion(axis, degrees)
    return quaternion.FromAxisAngle(axis, degrees)
end

function mathlib.AxisAngleRadiansQuaternion(axis, radians)
    local q = quaternion()
    q:SetAxisAngle(axis, radians)
    return q
end

function mathlib.BasisToQuaternionFLU(forward, left, up)
    return matrix3x4(forward, left, up, vector_new(0, 0, 0)):ToQuaternion()
end

-- the rotation taking unit vector from onto unit vector to
local function build_rotate_between_vectors_quaternion(from, to)
    local hx, hy, hz = 0.5 * (from.x + to.x), 0.5 * (from.y + to.y), 0.5 * (from.z + to.z)
    local x, y, z, w
    if hx * hx + hy * hy + hz * hz > FLT_EPSILON then
        x = from.y * hz - from.z * hy
        y = from.z * hx - from.x * hz
        z = from.x * hy - from.y * hx
        w = from.x * hx + from.y * hy + from.z * hz
    elseif math_abs(from.x) > 0.5 then
        -- opposite vectors: a half turn about an axis perpendicular to from
        x, y, z, w = from.y, -from.x, 0, 0
    else
        x, y, z, w = 0, from.z, -from.y, 0
    end
    return q_normalized_like(quaternion, x, y, z, w)
end

mathlib.BuildRotateBetweenVectorsQuaternion = build_rotate_between_vectors_quaternion
mathlib.ShortestArc = build_rotate_between_vectors_quaternion

function mathlib.SplineQuaternions(a, b, t)
    local dot = q_dot(a, b)
    local adot = math_abs(dot)
    local tx = t
    local tm = tx - 0.5
    local bmul = ((((((((((3.5564499 - (adot * 1.43519)) * adot) - 3.2451999) * adot) + 1.0904) * (tm * tm)) +
        (((adot * 0.215638) - 1.06021) * adot)) + 0.84801298) * tm) * ((tx - 1) * tx)) + tx
    local amul = 1 - bmul
    if dot <= 0 then
        bmul = -bmul
    end
    return q_normalized_like(a,
        b.x * bmul + a.x * amul,
        b.y * bmul + a.y * amul,
        b.z * bmul + a.z * amul,
        b.w * bmul + a.w * amul)
end

function mathlib.InterpolateAngles(a, b, t)
    return mathlib.SplineQuaternions(quaternion(a), quaternion(b), t):ToQAngle()
end

-- quaternion logarithm and exponential (the QuaternionLn / QuaternionExp pair)
local function quaternion_ln(p)
    local r = math_sqrt(p.x * p.x + p.y * p.y + p.z * p.z)
    local t = r >= 1.0e-5 and math_atan2(r, p.w) / r or 0
    local n = q_dot(p, p)
    return quaternion_like(p, t * p.x, t * p.y, t * p.z, 0.5 * math_log(n))
end

local function quaternion_exp(p)
    local r = math_sqrt(p.x * p.x + p.y * p.y + p.z * p.z)
    local et = math_exp(p.w)
    local s = r >= 1.0e-5 and et * math_sin(r) / r or 0
    return quaternion_like(p, s * p.x, s * p.y, s * p.z, et * math_cos(r))
end

mathlib.QuaternionLn = quaternion_ln
mathlib.QuaternionExp = quaternion_exp

-- weighted average in log space; list is a Lua array of quaternions, weights an optional array of numbers
function mathlib.QuaternionAverageExponential(list, weights)
    local count = #list
    if count < 1 then
        error("QuaternionAverageExponential: expected at least one quaternion", 2)
    end
    if count == 1 then
        return copy_of(list[1])
    end

    local weight_sum = 0
    for i = 1, count do
        weight_sum = weight_sum + (weights and weights[i] or 1)
    end
    local oo_weight_sum = weight_sum > 0 and 1 / weight_sum or 1

    local sx, sy, sz, sw = 0, 0, 0, 0
    local first = list[1]
    for i = 1, count do
        local weight = oo_weight_sum * (weights and weights[i] or 1)
        local ln = quaternion_ln(quaternion_align(first, list[i]))
        sx, sy, sz, sw = sx + ln.x * weight, sy + ln.y * weight, sz + ln.z * weight, sw + ln.w * weight
    end
    return quaternion_exp(quaternion_like(first, sx, sy, sz, sw))
end

-- Exp/Log: the axis-angle exponential map in radians (Exp(v) rotates by 2|v| about v)
function mathlib.Exp(v)
    local theta = v:Length()
    if theta < 0.001 then
        local theta2_2 = theta * theta * 0.5
        local theta4_24 = theta2_2 * theta2_2 * (1 / 6)
        local k = 1 - theta2_2 * (1 / 3) + theta4_24 * 0.05
        return ffi_new(quaternion, k * v.x, k * v.y, k * v.z, 1 - theta2_2 + theta4_24)
    end
    local k = math_sin(theta) / theta
    return ffi_new(quaternion, k * v.x, k * v.y, k * v.z, math_cos(theta))
end

function mathlib.Log(q)
    local sin_theta = math_sqrt(q.x * q.x + q.y * q.y + q.z * q.z)
    local factor
    if sin_theta > 0.001 then
        local theta = math_asin(math_min(sin_theta, 1))
        factor = (q.w < 0 and math_pi - theta or theta) / sin_theta
    else
        local sin_theta2 = sin_theta * sin_theta
        factor = 1 + sin_theta2 * (1 / 6) + sin_theta2 * sin_theta2 * (3 / 40)
        if q.w < 0 then
            factor = -factor
        end
    end
    return vector_new(q.x * factor, q.y * factor, q.z * factor)
end

-- Grassia's exponential map: a rotation vector in radians to a unit quaternion.
-- The header scales the imaginary part by sin(a/2) without dividing by the angle (see math_utils.hpp);
-- this is the intended sin(a/2)/a, with its small-angle series 1/2 - a^2/48.
local GRASSIA_THRESHOLD = 0.018581361

local function grassia_components(v)
    local a = v:Length()
    local k
    if a < GRASSIA_THRESHOLD then
        k = 0.5 - a * a / 48
    else
        k = math_sin(0.5 * a) / a
    end
    return k * v.x, k * v.y, k * v.z, math_cos(0.5 * a)
end

function mathlib.Grassia(v)
    return ffi_new(quaternion_storage, grassia_components(v))
end

function mathlib.GrassiaExp(v)
    return ffi_new(quaternion, grassia_components(v))
end

-- angular velocity that takes qBegin to qEnd over dt, as a RotationVector in degrees per second
local function calc_angular_velocity(q_end, q_begin, dt)
    if ffi_istype(angle, q_end) then
        return calc_angular_velocity(quaternion(q_end), quaternion(q_begin), dt)
    end
    if dt == 0 then
        dt = 1
    end
    local q0 = q_begin
    if q_dot(q0, q_end) < 0 then
        q0 = quaternion_like(q0, -q0.x, -q0.y, -q0.z, -q0.w)
    end
    local omega = (q_end - q0) * q0:Conjugate() * (2 / dt)
    return ffi_new(rotation_vector, math_deg(omega.x), math_deg(omega.y), math_deg(omega.z))
end

mathlib.CalcAngularVelocity = calc_angular_velocity

function mathlib.CalcAngularVelocityForForwardDirectionRotation(v_end, v_start, dt, max_speed)
    if dt == 0 then
        dt = 1
    end
    local axis = v_start:Normalized():Cross(v_end:Normalized())
    local sin_angle = axis:NormalizeInPlace()
    local degrees = math_deg(math_asin(clamp(sin_angle, -1, 1)))
    local speed = degrees / dt
    if max_speed and max_speed > 0 and speed > max_speed then
        speed = max_speed
    end
    return ffi_new(rotation_vector, axis.x * speed, axis.y * speed, axis.z * speed)
end

-- critically damped spring toward target. A number velocity comes back as the second return; a cdata
-- velocity (Vector, Vector2D, QAngle, Vector4D, VectorAligned, or a RotationVector for quaternions)
-- is updated in place and only the value is returned.
function mathlib.SmoothDamp(current, target, velocity, smooth_time, dt)
    if is_number(current) then
        if smooth_time <= 0 then
            return target, velocity
        end
        if dt <= 0 then
            return current, velocity
        end
        local omega = 2 * math_pi / smooth_time
        velocity = (velocity - sqr(omega) * dt * (current - target)) / sqr(1 + omega * dt)
        return current + velocity * dt, velocity
    end

    if smooth_time <= 0 then
        return copy_of(target)
    end
    if dt <= 0 then
        return copy_of(current)
    end

    local omega = 2 * math_pi / smooth_time
    local k = sqr(omega) * dt
    local denom = sqr(1 + omega * dt)
    if is_quaternion(current) then
        if q_dot(current, target) < 0 then
            current = quaternion_like(current, -current.x, -current.y, -current.z, -current.w)
        end
        local delta = (target - current) * current:Conjugate() * 2

        local ox = (math_rad(velocity.x) + k * delta.x) / denom
        local oy = (math_rad(velocity.y) + k * delta.y) / denom
        local oz = (math_rad(velocity.z) + k * delta.z) / denom
        velocity.x, velocity.y, velocity.z = math_deg(ox), math_deg(oy), math_deg(oz)

        local step = ffi_new(quaternion, grassia_components(vector_new(ox * dt, oy * dt, oz * dt)))
        return (step * current):Normalized()
    end

    local next_velocity = (velocity - (current - target) * k) / denom
    next_velocity:Copy(velocity)
    return current + velocity * dt
end

--- Matrices and transforms

local function scale_matrix_columns(mat, scale)
    local m = mat.m_flMatVal
    for r = 0, 2 do
        m[r][0], m[r][1], m[r][2] = m[r][0] * scale.x, m[r][1] * scale.y, m[r][2] * scale.z
    end
end

local function apply_matrix_scale(mat, scale)
    if is_number(scale) then
        mat:ScaleUpper3x3Matrix(scale)
    elseif scale then
        scale_matrix_columns(mat, scale)
    end
    return mat
end

-- QAngle or RadianEuler, optional position and uniform (number) or per-axis (Vector) scale
local function angle_matrix(ang, position, scale)
    local mat = matrix3x4()
    if ffi_istype(radian_euler, ang) then
        mat:InitFromRadianEuler(ang, position)
    else
        mat:InitFromQAngles(ang, position)
    end
    return apply_matrix_scale(mat, scale)
end

mathlib.AngleMatrix = angle_matrix

function mathlib.AngleIMatrix(ang, position)
    return angle_matrix(ang, position):InverseTR()
end

function mathlib.QuaternionMatrix(q, position, scale)
    return apply_matrix_scale(matrix3x4(q, position), scale)
end

local function compute_matrix_scale(mat)
    local m = mat.m_flMatVal
    return vector_new(
        math_sqrt(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]),
        math_sqrt(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]),
        math_sqrt(m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2]))
end

mathlib.ComputeMatrixScale = compute_matrix_scale

function mathlib.ComputeMatrixMaxScale(mat)
    local m = mat.m_flMatVal
    local fx = m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]
    local fy = m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]
    local fz = m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2]
    return math_sqrt(math_max(fx, fy, fz))
end

-- returns the per-axis scale, then the matrix with unit basis vectors (C++ return value first, then the out-param)
local function matrix_normalize(mat)
    local scale = compute_matrix_scale(mat)
    local ix = scale.x ~= 0 and 1 / scale.x or 1
    local iy = scale.y ~= 0 and 1 / scale.y or 1
    local iz = scale.z ~= 0 and 1 / scale.z or 1
    local out = ffi_new(ffi_typeof(mat))
    local m, o = mat.m_flMatVal, out.m_flMatVal
    for r = 0, 2 do
        o[r][0], o[r][1], o[r][2], o[r][3] = m[r][0] * ix, m[r][1] * iy, m[r][2] * iz, m[r][3]
    end
    return scale, out
end

mathlib.MatrixNormalize = matrix_normalize

function mathlib.MatrixOrthogonalize(mat)
    local x = mat:GetColumn(0):Normalized()
    local y = mat:GetColumn(1)
    y = y - x * x:Dot(y)
    y:NormalizeInPlace()
    local z = x:Cross(y)
    local out = ffi_new(ffi_typeof(mat))
    out:SetColumn(x, 0)
    out:SetColumn(y, 1)
    out:SetColumn(z, 2)
    out:SetOrigin(mat:GetOrigin())
    return out
end

function mathlib.MatrixAngles(mat)
    local scale, norm = matrix_normalize(mat)
    return norm:ToQAngle(), norm:GetOrigin(), scale.x
end

function mathlib.MatrixQuaternion(mat)
    local scale, norm = matrix_normalize(mat)
    return norm:ToQuaternion(), norm:GetOrigin(), scale.x
end

function mathlib.MatrixPosition(mat)
    return mat:GetOrigin()
end

function mathlib.PositionMatrix(position)
    local mat = matrix3x4()
    mat:SetOrigin(position)
    return mat
end

-- Rodrigues rotation about a unit axis
local function matrix_build_rotation_about_axis(axis, degrees)
    local r = math_rad(degrees)
    local s, c = math_sin(r), math_cos(r)
    local x, y, z = axis.x, axis.y, axis.z
    local xs, ys, zs = x * x, y * y, z * z
    local t = 1 - c
    local mat = matrix3x4()
    local m = mat.m_flMatVal
    m[0][0] = xs + (1 - xs) * c
    m[1][0] = x * y * t + z * s
    m[2][0] = z * x * t - y * s
    m[0][1] = x * y * t - z * s
    m[1][1] = ys + (1 - ys) * c
    m[2][1] = y * z * t + x * s
    m[0][2] = z * x * t + y * s
    m[1][2] = y * z * t - x * s
    m[2][2] = zs + (1 - zs) * c
    m[0][3], m[1][3], m[2][3] = 0, 0, 0
    return mat
end

mathlib.MatrixBuildRotationAboutAxis = matrix_build_rotation_about_axis

-- matrix3x4_t or CTransform pairs; the right operand applies first
function mathlib.ConcatTransforms(a, b)
    return a * b
end

function mathlib.ConcatRotations(a, b)
    local out = a * b
    out:SetOrigin(vector_new(0, 0, 0))
    return out
end

function mathlib.MatrixInvertTR(mat)
    return mat:InverseTR()
end

-- inverse of a rotation + translation matrix with a uniform scale
local function matrix_invert(mat)
    local out = mat:InverseTR()
    local m = mat.m_flMatVal
    local scale_sqr = m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]
    if math_abs(scale_sqr - 1) < 1e-3 then
        return out
    end
    local inv = scale_sqr ~= 0 and 1 / scale_sqr or 1
    local o = out.m_flMatVal
    for r = 0, 2 do
        o[r][0], o[r][1], o[r][2], o[r][3] = o[r][0] * inv, o[r][1] * inv, o[r][2] * inv, o[r][3] * inv
    end
    return out
end

mathlib.MatrixInvert = matrix_invert

-- general inverse via cross products: ok, matrix (identity when singular)
function mathlib.MatrixInvertGeneral(mat)
    local ax, ay, az = mat:GetColumn(0), mat:GetColumn(1), mat:GetColumn(2)
    local det = ax:Dot(ay:Cross(az))
    local out = ffi_new(ffi_typeof(mat))
    if math_abs(det) < 1000 * FLT_MIN then
        out:SetToIdentity()
        return false, out
    end
    local oo_det = 1 / det
    out:SetRow(0, ay:Cross(az) * oo_det)
    out:SetRow(1, az:Cross(ax) * oo_det)
    out:SetRow(2, ax:Cross(ay) * oo_det)
    out:SetOrigin(out:RotateVector(-mat:GetOrigin()))
    return true, out
end

function mathlib.MatrixTranspose(mat)
    return mat:Transposed()
end

function mathlib.TransformAnglesToLocalSpace(ang, parent)
    if is_transform(parent) then
        return (parent:Inverse() * ctransform(vector_new(0, 0, 0), ang)):ToQAngle()
    end
    return (matrix_invert(parent) * matrix3x4(ang)):ToQAngle()
end

function mathlib.TransformAnglesToWorldSpace(ang, parent)
    if is_transform(parent) then
        return (parent * ctransform(vector_new(0, 0, 0), ang)):ToQAngle()
    end
    return (parent * matrix3x4(ang)):ToQAngle()
end

local function transform_interpolate(p, q, t, orientation)
    local out = ctransform()
    local o = out.m_orientation
    o.x, o.y, o.z, o.w = orientation.x, orientation.y, orientation.z, orientation.w
    local a, b, c = p.m_vPositionWScale, q.m_vPositionWScale, out.m_vPositionWScale
    c.x = a.x + (b.x - a.x) * t
    c.y = a.y + (b.y - a.y) * t
    c.z = a.z + (b.z - a.z) * t
    c.w = a.w + (b.w - a.w) * t
    return out
end

-- slerp the orientation, lerp position and scale
function mathlib.TransformSlerp(p, q, t)
    return transform_interpolate(p, q, t, quaternion_slerp(p.m_orientation, q.m_orientation, t))
end

local function transform_float32(value)
    return tonumber(ffi_new(transform_float, value))
end

local function transform_squared_length_float32(work)
    work[0], work[1], work[2], work[3] = work[0] * work[0], work[1] * work[1], work[2] * work[2], work[3] * work[3]
    work[0], work[2] = work[0] + work[1], work[2] + work[3]
    work[0] = work[0] + work[2]
    return work[0]
end

local function transform_lerp_component_float32(a, b, t)
    return transform_float32(a + transform_float32(transform_float32(b - a) * t))
end

-- Selected transform interpolation follows native float32 sign, blend and normalize stages.
function mathlib.TransformLerp(p, q, t)
    local a, b = p.m_orientation, q.m_orientation
    local work = ffi_new(transform_float4, a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w)
    local minus = transform_squared_length_float32(work)
    work[0], work[1], work[2], work[3] = a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w
    if minus > transform_squared_length_float32(work) then
        b = ffi_new(quaternion, -b.x, -b.y, -b.z, -b.w)
    end
    t = transform_float32(t)
    local complement = transform_float32(1 - t)
    local blended = ffi_new(quaternion,
        transform_float32(a.x * complement) + transform_float32(b.x * t),
        transform_float32(a.y * complement) + transform_float32(b.y * t),
        transform_float32(a.z * complement) + transform_float32(b.z * t),
        transform_float32(a.w * complement) + transform_float32(b.w * t))
    work[0], work[1], work[2], work[3] = blended.x, blended.y, blended.z, blended.w
    local length = transform_float32(math_sqrt(transform_squared_length_float32(work)))
    if length == 0 then
        blended.x, blended.y, blended.z, blended.w = 0, 0, 0, 1
    else
        blended.x, blended.y, blended.z, blended.w = blended.x / length, blended.y / length, blended.z / length, blended.w / length
    end
    local out = ctransform()
    out.m_orientation = blended
    local from, to, result = p.m_vPositionWScale, q.m_vPositionWScale, out.m_vPositionWScale
    result.x = transform_lerp_component_float32(from.x, to.x, t)
    result.y = transform_lerp_component_float32(from.y, to.y, t)
    result.z = transform_lerp_component_float32(from.z, to.z, t)
    result.w = transform_lerp_component_float32(from.w, to.w, t)
    return out
end

mathlib.Slerp = mathlib.TransformSlerp

function mathlib.TransformDeltaNoScale(from, to)
    local delta = ctransform()
    local inverse_from = from:GetOrientation():Inverse()
    delta:SetOrientation(to:GetOrientation() * inverse_from)
    delta:SetOrigin(inverse_from:RotateVector(to:GetOrigin() - from:GetOrigin()))
    delta:SetScale(1)
    return delta
end

local function quaternions_are_equal(a, b, tolerance)
    if floats_are_equal(a.x, b.x, tolerance) and floats_are_equal(a.y, b.y, tolerance)
        and floats_are_equal(a.z, b.z, tolerance) and floats_are_equal(a.w, b.w, tolerance) then
        return true
    end
    return floats_are_equal(a.x, -b.x, tolerance) and floats_are_equal(a.y, -b.y, tolerance)
        and floats_are_equal(a.z, -b.z, tolerance) and floats_are_equal(a.w, -b.w, tolerance)
end

function mathlib.TransformsAreEqual(a, b, position_tolerance, rotation_tolerance)
    return a:IsEqualTo(b, position_tolerance or 1e-2, rotation_tolerance or 1e-1)
end

function mathlib.AxisAngleTransform(axis, degrees)
    local out = ctransform()
    out:InitFromRotationAboutAxis(axis, degrees)
    return out
end

--- VMatrix setup

function mathlib.SetupMatrixIdentity()
    return vmatrix()
end

mathlib.MatrixSetIdentity = mathlib.SetupMatrixIdentity

-- full 4x4 inverse; distinct from the matrix3x4_t MatrixInvertGeneral helper
function mathlib.MatrixInverseGeneral(vm)
    return vm:InverseGeneral()
end

function mathlib.SetupMatrixScale(scale)
    local out = vmatrix()
    local m = out.m
    m[0][0], m[1][1], m[2][2] = scale.x, scale.y, scale.z
    return out
end

function mathlib.SetupMatrixTranslation(translation)
    local out = vmatrix()
    out:SetTranslation(translation)
    return out
end

local function setup_matrix_axis_rot(axis, degrees)
    return vmatrix(matrix_build_rotation_about_axis(axis, degrees))
end

mathlib.SetupMatrixAxisRot = setup_matrix_axis_rot

-- rotate one unit axis onto another
function mathlib.SetupMatrixAxisToAxisRot(from, to)
    local axis = from:Cross(to)
    local length = axis:NormalizeInPlace()
    if length == 0 then
        return vmatrix()
    end
    return setup_matrix_axis_rot(axis, math_deg(math_acos(clamp(from:Dot(to), -1, 1))))
end

function mathlib.SetupMatrixAngles(ang)
    return vmatrix(matrix3x4(ang))
end

function mathlib.SetupMatrixOrgAngles(origin, ang)
    return vmatrix(matrix3x4(ang, origin))
end

mathlib.MatrixFromAngles = mathlib.SetupMatrixAngles

function mathlib.MatrixToAngles(vm)
    return vm:Set3x4():ToQAngle()
end

-- perspective projection looking down +Z with X right and Y up; X, Y and Z map to [0, 1]
function mathlib.MatrixBuildPerspective(fov_x, fov_y, z_near, z_far)
    local width = 2 * z_near * math.tan(math_rad(fov_x) * 0.5)
    local height = 2 * z_near * math.tan(math_rad(fov_y) * 0.5)

    local proj = vmatrix()
    local m = proj.m
    for r = 0, 3 do
        m[r][0], m[r][1], m[r][2], m[r][3] = 0, 0, 0, 0
    end
    m[0][0] = 2 * z_near / width
    m[1][1] = 2 * z_near / height
    m[2][2] = -z_far / (z_near - z_far)
    m[3][2] = 1
    m[2][3] = z_near * z_far / (z_near - z_far)

    -- negate X and Y so that X points right and Y up
    local negate_xy = vmatrix()
    negate_xy.m[0][0] = -1
    negate_xy.m[1][1] = -1
    proj = negate_xy * proj

    -- map [-1, 1] to [0, 1]
    local add_w = vmatrix()
    add_w.m[0][3] = 1
    add_w.m[1][3] = 1
    proj = add_w * proj

    local scale_half = vmatrix()
    scale_half.m[0][0] = 0.5
    scale_half.m[1][1] = 0.5
    return scale_half * proj
end

--- Comparisons

local float_box = ffi_new("float[1]")
local uint32_view = ffi.cast("uint32_t *", float_box)

local function float_bits(x)
    float_box[0] = x
    return uint32_view[0]
end

-- AlmostEqual: units-in-the-last-place compare on the float32 representation
local function almost_equal_scalar(a, b, max_ulps)
    max_ulps = max_ulps or 10
    if a ~= a or b ~= b then
        return false
    end
    if a == math.huge or a == -math.huge or b == math.huge or b == -math.huge then
        return a == b
    end
    local ba, bb = float_bits(a), float_bits(b)
    local sign_a, sign_b = ba >= 0x80000000, bb >= 0x80000000
    if sign_a ~= sign_b then
        return a == b
    end
    return math_abs(ba - bb) <= max_ulps
end

function mathlib.AlmostEqual(a, b, max_ulps)
    if is_number(a) then
        return almost_equal_scalar(a, b, max_ulps)
    end
    return almost_equal_scalar(a.x, b.x, max_ulps) and almost_equal_scalar(a.y, b.y, max_ulps)
        and almost_equal_scalar(a.z, b.z, max_ulps)
end

mathlib.FloatsAreEqual = floats_are_equal

function mathlib.FloatsAreWithinTolerance(a, b, tolerance)
    return math_abs(a - b) <= tolerance
end

function mathlib.CloseEnough(a, b, epsilon)
    return math_abs(a - b) <= (epsilon or 0.001)
end

function mathlib.QuaternionsAreEqual(a, b, tolerance)
    return quaternions_are_equal(a, b, tolerance)
end

-- matrix3x4_t pairs compare every element; VMatrix pairs compare the upper 3x3, as the headers do
function mathlib.MatricesAreEqual(a, b, tolerance)
    tolerance = tolerance or 1e-5
    if ffi_istype(vmatrix, a) then
        for r = 0, 2 do
            for c = 0, 2 do
                if math_abs(a.m[r][c] - b.m[r][c]) > tolerance then
                    return false
                end
            end
        end
        return true
    end
    return a:IsEqualTo(b, tolerance)
end

function mathlib.RotationsAreEqual(a, b, tolerance)
    tolerance = tolerance or 1e-5
    local p, q = a.m_flMatVal, b.m_flMatVal
    for r = 0, 2 do
        for c = 0, 2 do
            if math_abs(p[r][c] - q[r][c]) > tolerance then
                return false
            end
        end
    end
    return true
end

local function relative_difference_sqr(a, b)
    return (a - b):LengthSqr() / math_max(1, a:LengthSqr(), b:LengthSqr())
end

mathlib.GetRelativeDifferenceSqr = relative_difference_sqr

-- vectors or matrix3x4_t pairs
function mathlib.GetRelativeDifference(a, b)
    if is_matrix(a) then
        return math_sqrt(math_max(
            relative_difference_sqr(a:GetColumn(0), b:GetColumn(0)),
            relative_difference_sqr(a:GetColumn(1), b:GetColumn(1)),
            relative_difference_sqr(a:GetColumn(2), b:GetColumn(2)),
            relative_difference_sqr(a:GetOrigin(), b:GetOrigin())))
    end
    return math_sqrt(relative_difference_sqr(a, b))
end

--- Basis builders

function mathlib.VectorVectorsFLUPreserveScale(forward)
    local length = forward:Length()
    local left, up = forward:GetLeftVectors()
    return left * length, up * length
end

-- normalized direction, then a left and up built from a world axis
function mathlib.BuildBasisFLU(dir)
    local d = dir:Normalized()
    local left = vector_new(1, 0, 0)
    if math_abs(d:Dot(left)) > 0.999 then
        left = vector_new(0, 1, 0)
    end
    local up = d:Cross(left)
    left = up:Cross(d)
    up:NormalizeInPlace()
    left:NormalizeInPlace()
    return d, left, up
end

-- two vectors orthonormal to a unit normal (Duff et al.)
function mathlib.MakeOrthonormalBasis(n)
    local sign = n.z >= 0 and 1 or -1
    local a = -1 / (sign + n.z)
    local b = n.x * n.y * a
    return vector_new(1 + sign * n.x * n.x * a, sign * b, -sign * n.x),
        vector_new(b, sign + n.y * n.y * a, -n.y)
end

-- rotation with forward as the X column, at the origin
function mathlib.VectorMatrix(forward)
    local left, up = forward:GetLeftVectors()
    return matrix3x4a(forward, left, up, vector_new(0, 0, 0))
end

function mathlib.QuaternionVectorsFLU(q)
    return q:GetForward(), q:GetLeft(), q:GetUp()
end

--- Quaternion extras

-- fractional power of a unit quaternion: rotate by t times its angle
local function quaternion_scale(p, t)
    local sinom = math_min(math_sqrt(p.x * p.x + p.y * p.y + p.z * p.z), 1)
    local sinsom = math_sin(math_asin(sinom) * t)
    local k = sinsom / (sinom + FLT_EPSILON)
    local r = 1 - sinsom * sinsom
    if r < 0 then
        r = 0
    end
    r = math_sqrt(r)
    if p.w < 0 then
        r = -r
    end
    return quaternion_like(p, p.x * k, p.y * k, p.z * k, r)
end

mathlib.QuaternionScale = quaternion_scale

local function quaternion_mult_aligned(p, q)
    return p * quaternion_align(p, q)
end

mathlib.QuaternionMultAligned = quaternion_mult_aligned

-- (p ^ s) * q, normalized
function mathlib.QuaternionSM(s, p, q)
    return quaternion_mult_aligned(quaternion_scale(p, s), q):Normalized()
end

-- p * (q ^ s), normalized
function mathlib.QuaternionMA(p, s, q)
    return quaternion_mult_aligned(p, quaternion_scale(q, s)):Normalized()
end

-- signed angle in radians from src to dst about axis (the intent of the header, which has a `// Defect:` note)
local function calc_angle_about_axis(src, dst, axis)
    local alt_src = src:Cross(axis):Normalized()
    local alt_dst = dst:Cross(axis):Normalized()
    local angle = math_acos(clamp(alt_src:Dot(alt_dst), -1, 1))
    if alt_src:Cross(alt_dst):Dot(axis) < 0 then
        angle = -angle
    end
    return angle
end

mathlib.CalcAngleAboutAxis = calc_angle_about_axis

mathlib.CalcRotationBetweenVectors = build_rotate_between_vectors_quaternion

function mathlib.CalcRotationAboutAxis(src, dst, axis)
    return mathlib.AxisAngleRadiansQuaternion(axis, calc_angle_about_axis(src, dst, axis))
end

-- normalize in place and return the previous length; a zero quaternion becomes identity and reports 1
function mathlib.QuaternionNormalize(q)
    local length = q:Normalize()
    if length == 0 then
        return 1
    end
    return length
end

--- VMatrix extras

-- rotation taking one unit direction onto another
function mathlib.MatrixBuildRotation(initial, final)
    return vmatrix(matrix3x4(build_rotate_between_vectors_quaternion(initial, final)))
end

function mathlib.MatrixBuildRotateZ(degrees)
    return setup_matrix_axis_rot(vector_new(0, 0, 1), degrees)
end

-- vm * translation, a new matrix
function mathlib.MatrixTranslate(vm, translation)
    return vm * mathlib.SetupMatrixTranslation(translation)
end

-- vm * rotation about axis, a new matrix
function mathlib.MatrixRotate(vm, axis, degrees)
    return vm * setup_matrix_axis_rot(axis, degrees)
end

-- inverse transpose; VMatrix or matrix3x4_t (returned as the same type)
function mathlib.MatrixInverseTranspose(m)
    if is_matrix(m) then
        local _, inverse = vmatrix(m):InverseGeneral()
        local out = ffi_new(ffi_typeof(m))
        inverse:Transpose():Set3x4():Copy(out)
        return out
    end
    local _, inverse = m:InverseGeneral()
    return inverse:Transpose()
end

function mathlib.MatrixGetRow(vm, row)
    local m = vm.m
    return vector_new(m[row][0], m[row][1], m[row][2])
end

function mathlib.MatrixSetRow(vm, row, v)
    local m = vm.m
    m[row][0], m[row][1], m[row][2] = v.x, v.y, v.z
end

function mathlib.MatrixGetColumn(vm, col)
    local m = vm.m
    return vector_new(m[0][col], m[1][col], m[2][col])
end

function mathlib.MatrixSetColumn(vm, col, v)
    local m = vm.m
    m[0][col], m[1][col], m[2][col] = v.x, v.y, v.z
end

-- direction through a projective matrix: rotate, then divide by the projected w without the translation
function mathlib.Vector3DMultiplyProjective(vm, v)
    local m = vm.m
    local x, y, z = v.x, v.y, v.z
    local w = m[3][0] * x + m[3][1] * y + m[3][2] * z
    return vector_new(
        (m[0][0] * x + m[0][1] * y + m[0][2] * z) / w,
        (m[1][0] * x + m[1][1] * y + m[1][2] * z) / w,
        (m[2][0] * x + m[2][1] * y + m[2][2] * z) / w)
end

function mathlib.Vector3DMultiplyPositionProjective(vm, v)
    return vm:V3Mul(v)
end

--- Scalar extras

function mathlib.ClampCycle(cycle, looping)
    if looping then
        cycle = cycle - truncate(cycle)
        if cycle < 0 then
            cycle = cycle + 1
        end
        return cycle
    end
    return clamp(cycle, 0, 0.999)
end

function mathlib.Dir(f)
    return f < 0 and -1 or 1
end

function mathlib.SameSign(a, b)
    return (a < 0) == (b < 0)
end

--- Planes and frusta

local vplane = ffi_typeof "VPlane"
local frustum = ffi_typeof "Frustum_t"
local aabb = ffi_typeof "AABB_t"

-- point shared by three planes: ok, point (false when two or more are parallel)
function mathlib.PlaneIntersection(p1, p2, p3)
    local n1, n2, n3 = p1.m_Normal, p2.m_Normal, p3.m_Normal
    local c23 = n2:Cross(n3)
    local det = n1:Dot(c23)
    if math_abs(det) < 1e-6 then
        return false, nil
    end
    local point = (c23 * p1.m_Dist + n3:Cross(n1) * p2.m_Dist + n1:Cross(n2) * p3.m_Dist) / det
    return true, point
end

-- reflect across a plane
function mathlib.SetupMatrixReflection(plane)
    local n = plane.m_Normal
    local origin = plane:GetPointOnPlane()
    local reflect = vmatrix(
        1 - 2 * n.x * n.x, -2 * n.x * n.y, -2 * n.x * n.z, 0,
        -2 * n.y * n.x, 1 - 2 * n.y * n.y, -2 * n.y * n.z, 0,
        -2 * n.z * n.x, -2 * n.z * n.y, 1 - 2 * n.z * n.z, 0,
        0, 0, 0, 1)
    local back = mathlib.SetupMatrixTranslation(-origin)
    local forward = mathlib.SetupMatrixTranslation(origin)
    return forward * reflect * back
end

-- project points from origin onto the plane (use V3Mul, the result has a w)
function mathlib.SetupMatrixProjection(origin, plane)
    local n = plane.m_Normal
    local d = plane.m_Dist
    local dot = n:Dot(origin) - d
    return vmatrix(
        dot - origin.x * n.x, -origin.x * n.y, -origin.x * n.z, origin.x * d,
        -origin.y * n.x, dot - origin.y * n.y, -origin.y * n.z, origin.y * d,
        -origin.z * n.x, -origin.z * n.y, dot - origin.z * n.z, origin.z * d,
        -n.x, -n.y, -n.z, dot + d)
end

-- transform a plane by a matrix3x4_t or VMatrix (rotation and translation only)
function mathlib.MatrixTransformPlane(m, plane)
    return m:TransformPlane(plane)
end

function mathlib.MatrixITransformPlane(m, plane)
    return m:TransformPlaneByInverse(plane)
end

-- the six frustum planes of a clip-to-world matrix, normals inward, as a Frustum_t:
-- right, left, top, bottom, near, far
function mathlib.FrustumPlanesFromMatrix(clip_to_world)
    local function corner(x, y, z)
        return clip_to_world:V3Mul(vector_new(x, y, z))
    end
    local c = {
        [0] = corner(-1, -1, 0), corner(1, -1, 0), corner(-1, 1, 0), corner(1, 1, 0),
        corner(-1, -1, 1), corner(1, -1, 1), corner(-1, 1, 1), corner(1, 1, 1),
    }
    local center = vector_new(0, 0, 0)
    for i = 0, 7 do
        center = center + c[i]
    end
    center = center / 8
    local function plane(a, b, d)
        local p = vplane(c[a], c[b], c[d])
        if p:DistTo(center) < 0 then
            p = p:Flip()
        end
        return p
    end
    return frustum({
        plane(1, 3, 5), -- right (+x)
        plane(0, 4, 2), -- left (-x)
        plane(2, 6, 3), -- top (+y)
        plane(0, 1, 4), -- bottom (-y)
        plane(0, 2, 1), -- near
        plane(4, 5, 6), -- far
    })
end

--- Bounds

function mathlib.BoxSurfaceArea(mins, maxs)
    local dx, dy, dz = maxs.x - mins.x, maxs.y - mins.y, maxs.z - mins.z
    return 2 * (dx * dz + dx * dy + dy * dz)
end

function mathlib.ComputeVolume(mins, maxs)
    return (maxs.x - mins.x) * (maxs.y - mins.y) * (maxs.z - mins.z)
end

local function calc_sqr_distance_to_aabb(mins, maxs, p)
    local dx = math_max(mins.x - p.x, 0) + math_max(p.x - maxs.x, 0)
    local dy = math_max(mins.y - p.y, 0) + math_max(p.y - maxs.y, 0)
    local dz = math_max(mins.z - p.z, 0) + math_max(p.z - maxs.z, 0)
    return dx * dx + dy * dy + dz * dz
end

local function calc_sqr_distance_to_aabb_2d(mins, maxs, p)
    local dx = math_max(mins.x - p.x, 0) + math_max(p.x - maxs.x, 0)
    local dy = math_max(mins.y - p.y, 0) + math_max(p.y - maxs.y, 0)
    return dx * dx + dy * dy
end

mathlib.CalcSqrDistanceToAABB = calc_sqr_distance_to_aabb
mathlib.CalcSqrDistanceToAABB2D = calc_sqr_distance_to_aabb_2d

function mathlib.CalcDistanceToAABB(mins, maxs, p)
    return math_sqrt(calc_sqr_distance_to_aabb(mins, maxs, p))
end

function mathlib.CalcDistanceToAABB2D(mins, maxs, p)
    return math_sqrt(calc_sqr_distance_to_aabb_2d(mins, maxs, p))
end

function mathlib.ClosestPointOnAABB(mins, maxs, p)
    return vector_new(
        math_max(mins.x, math_min(p.x, maxs.x)),
        math_max(mins.y, math_min(p.y, maxs.y)),
        math_max(mins.z, math_min(p.z, maxs.z)))
end

-- BoundsFromPointList(points) or BoundsFromPointList(xform, points); points is a Lua array of Vector
local function bounds_from_point_list(a, b)
    local xform, points
    if b == nil then
        points = a
    else
        xform, points = a, b
    end
    local bounds = aabb.Invalid()
    for i = 1, #points do
        local p = points[i]
        if xform then
            p = xform:TransformVector(p)
        end
        bounds:AddPointToBounds(p)
    end
    return bounds
end

mathlib.BoundsFromPointList = bounds_from_point_list
mathlib.GetAabb = bounds_from_point_list

-- TransformAABB(matrix or CTransform, AABB_t) -> AABB_t
function mathlib.TransformAABB(xform, bounds)
    return xform:TransformAABB(bounds)
end

--- Bezier

-- de Casteljau over a Lua array of control points of any vector type; order = #points - 1
local function bezier_evaluate(points, t)
    local n = #points
    if n == 1 then
        return copy_of(points[1])
    end
    local work = {}
    for i = 1, n do
        work[i] = points[i]
    end
    local u = 1 - t
    for level = 1, n - 1 do
        for i = 1, n - level do
            work[i] = work[i] * u + work[i + 1] * t
        end
    end
    return work[1]
end

mathlib.BezierEvaluate = bezier_evaluate

-- derivative: the order-1 curve through order * (p[i+1] - p[i])
function mathlib.BezierTangent(points, t)
    local order = #points - 1
    if order < 1 then
        error("BezierTangent: expected at least two control points", 2)
    end
    local derivative = {}
    for i = 1, order do
        derivative[i] = (points[i + 1] - points[i]) * order
    end
    return bezier_evaluate(derivative, t)
end


-- screen-space [-1, 1] bounds of a box through a projection matrix, as an AABB_t with z in the matrix's
-- depth range. The near plane is clip-space z = 0 (the D3D convention the engine uses): corners behind it
-- are dropped and the box edges are clipped to it, so nothing crosses the camera plane; a box entirely
-- behind the near plane yields AABB_t.Invalid().
local PROJECTED_EDGE_BITS = { 1, 2, 4 }

function mathlib.GetProjectedAABBBounds(proj_from_bounds, bounds)
    local m = proj_from_bounds.m
    local clip = {}
    for i = 0, 7 do
        local c = bounds:Corner(i)
        local x, y, z = c.x, c.y, c.z
        clip[i] = {
            m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3],
            m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3],
            m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3],
            m[3][0] * x + m[3][1] * y + m[3][2] * z + m[3][3],
        }
    end

    local out = aabb.Invalid()
    local function include(x, y, z, w)
        local inv = 1 / w
        out:AddPointToBounds(vector_new(x * inv, y * inv, z * inv))
    end

    for i = 0, 7 do
        local c = clip[i]
        if c[3] >= 0 then
            include(c[1], c[2], c[3], c[4])
        end
        -- the edges leaving this corner toward a higher-numbered corner (one per unset axis bit)
        for _, bit in ipairs(PROJECTED_EDGE_BITS) do
            local j = i + bit
            if (i % (bit * 2)) < bit then
                local d = clip[j]
                if (c[3] < 0) ~= (d[3] < 0) then
                    local t = -c[3] / (d[3] - c[3])
                    include(c[1] + (d[1] - c[1]) * t, c[2] + (d[2] - c[2]) * t, 0, c[4] + (d[4] - c[4]) * t)
                end
            end
        end
    end
    return out
end


return { mathlib = mathlib }

end)()
for name, value in pairs(exports) do _G[name] = value end
end
_G.fourplanes_t = private_ffi.typeof("fourplanes_t")
_G.__betav3_math_api_v1 = true
end
-- Add only queries whose return conventions can be represented exactly here.
-- Native constructors and lowercase methods stay unchanged for older scripts.
if ui then
    ui.GetAlpha = ui.GetAlpha or ui.alpha
    if Vector2D then
        for public, native in pairs({GetPosition='position', GetSize='size', GetCursorPosition='cursor'}) do
            local query = ui[native]
            if not ui[public] then
                ui[public] = function()
                    local v = query()
                    if v == nil then return nil end
                    return Vector2D(v.x, v.y)
                end
            end
        end
    end
end
if engine and Vector2D and QAngle then
    if not engine.GetScreenSize then
        local screen_size = engine.screen_size
        engine.GetScreenSize = function()
            local w, h = screen_size()
            if w == nil or h == nil then return nil end
            return Vector2D(w, h)
        end
    end
    if not engine.GetViewAngles then
        local view_angles = engine.view_angles
        engine.GetViewAngles = function()
            local a = view_angles()
            if a == nil then return nil end
            return QAngle(a.x, a.y, a.z)
        end
    end
end

