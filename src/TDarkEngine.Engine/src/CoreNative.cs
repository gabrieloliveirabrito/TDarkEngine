using System.Runtime.InteropServices;
using TDarkEngine.Engine.Math;

namespace TDarkEngine.Engine;

[StructLayout(LayoutKind.Sequential)]
internal struct NativeTimerInfo
{
    public float Elapsed;
    public float Duration;
    public float Progress;
    public int Running;
    public int Finished;
    public ulong Cycles;
}

internal static class CoreNative
{
    private const string LibraryName = "TDarkEngine.Core";

    [DllImport(LibraryName, EntryPoint = "tdark_core_version", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern IntPtr Version();

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_add", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector2 Vector2Add(Vector2 left, Vector2 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_subtract", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector2 Vector2Subtract(Vector2 left, Vector2 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_multiply", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector2 Vector2Multiply(Vector2 left, Vector2 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_divide", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector2 Vector2Divide(Vector2 left, Vector2 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_scale", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector2 Vector2Scale(Vector2 value, float scalar);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_divide_scalar", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector2 Vector2DivideScalar(Vector2 value, float scalar);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_negate", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector2 Vector2Negate(Vector2 value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_normalize", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector2 Vector2Normalize(Vector2 value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_length", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float Vector2Length(Vector2 value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_dot", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float Vector2Dot(Vector2 left, Vector2 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector2_distance", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float Vector2Distance(Vector2 left, Vector2 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_add", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3Add(Vector3 left, Vector3 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_subtract", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3Subtract(Vector3 left, Vector3 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_multiply", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3Multiply(Vector3 left, Vector3 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_divide", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3Divide(Vector3 left, Vector3 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_scale", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3Scale(Vector3 value, float scalar);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_divide_scalar", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3DivideScalar(Vector3 value, float scalar);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_negate", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3Negate(Vector3 value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_normalize", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3Normalize(Vector3 value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_cross", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 Vector3Cross(Vector3 left, Vector3 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_length", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float Vector3Length(Vector3 value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_dot", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float Vector3Dot(Vector3 left, Vector3 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_vector3_distance", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float Vector3Distance(Vector3 left, Vector3 right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_from_axis_angle", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Quaternion QuaternionFromAxisAngle(Vector3 axis, float angleRadians);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_from_euler_degrees", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Quaternion QuaternionFromEulerDegrees(
        float xDegrees,
        float yDegrees,
        float zDegrees);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_to_euler_degrees", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 QuaternionToEulerDegrees(Quaternion value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_multiply", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Quaternion QuaternionMultiply(Quaternion left, Quaternion right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_rotate_vector", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Vector3 QuaternionRotateVector(Quaternion rotation, Vector3 vector);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_normalize", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Quaternion QuaternionNormalize(Quaternion value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_conjugate", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Quaternion QuaternionConjugate(Quaternion value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_inverse", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Quaternion QuaternionInverse(Quaternion value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_slerp", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern Quaternion QuaternionSlerp(Quaternion from, Quaternion to, float t);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_length", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float QuaternionLength(Quaternion value);

    [DllImport(LibraryName, EntryPoint = "tdark_core_quaternion_dot", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float QuaternionDot(Quaternion left, Quaternion right);

    [DllImport(LibraryName, EntryPoint = "tdark_core_is_backend_available", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int IsBackendAvailable(int backendType);

    [DllImport(LibraryName, EntryPoint = "tdark_core_get_backend_name", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern IntPtr GetBackendName(int backendType);

    [DllImport(LibraryName, EntryPoint = "tdark_core_get_default_backend_type", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int GetDefaultBackendType();

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_create", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern IntPtr RuntimeCreate(
        int backendType,
        [MarshalAs(UnmanagedType.LPUTF8Str)] string title,
        int width,
        int height);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_create_offscreen", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern IntPtr RuntimeCreateOffscreen(int backendType, int width, int height);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_destroy", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void RuntimeDestroy(IntPtr runtime);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_poll_events", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int RuntimePollEvents(IntPtr runtime);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_clear", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void RuntimeClear(IntPtr runtime, float r, float g, float b, float a);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_draw_primitive", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void RuntimeDrawPrimitive(
        IntPtr runtime,
        int primitiveType,
        ref PrimitiveParams parameters);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_draw_primitive_transformed", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void RuntimeDrawPrimitiveTransformed(
        IntPtr runtime,
        int primitiveType,
        ref PrimitiveParams parameters,
        [In] float[] modelMatrix);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_draw_text", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void RuntimeDrawText(
        IntPtr runtime,
        [MarshalAs(UnmanagedType.LPUTF8Str)] string text,
        float x,
        float y,
        float scale,
        float r,
        float g,
        float b);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_present", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void RuntimePresent(IntPtr runtime);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_render_offscreen", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int RuntimeRenderOffscreen(IntPtr runtime, int width, int height, [Out] byte[] outPixels);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_tick", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float RuntimeTick(IntPtr runtime);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_set_time_scale", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void RuntimeSetTimeScale(IntPtr runtime, float timeScale);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_set_paused", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void RuntimeSetPaused(IntPtr runtime, int paused);

    [DllImport(LibraryName, EntryPoint = "tdark_core_runtime_get_time", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern float RuntimeGetTime(IntPtr runtime);

    [DllImport(LibraryName, EntryPoint = "tdark_core_timer_create", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern ulong TimerCreate(IntPtr runtime, float durationSeconds, int looping);

    [DllImport(LibraryName, EntryPoint = "tdark_core_timer_destroy", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int TimerDestroy(IntPtr runtime, ulong timerId);

    [DllImport(LibraryName, EntryPoint = "tdark_core_timer_reset", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int TimerReset(IntPtr runtime, ulong timerId);

    [DllImport(LibraryName, EntryPoint = "tdark_core_timer_set_paused", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int TimerSetPaused(IntPtr runtime, ulong timerId, int paused);

    [DllImport(LibraryName, EntryPoint = "tdark_core_timer_set_looping", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int TimerSetLooping(IntPtr runtime, ulong timerId, int looping);

    [DllImport(LibraryName, EntryPoint = "tdark_core_timer_get_info", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int TimerGetInfo(IntPtr runtime, ulong timerId, out NativeTimerInfo info);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_create", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern IntPtr SceneCreate(IntPtr runtime);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_destroy", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void SceneDestroy(IntPtr runtime, IntPtr scene);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_create_object", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern ulong SceneCreateObject(IntPtr scene, ulong parentId);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_destroy_object", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneDestroyObject(IntPtr scene, ulong objectId);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_set_parent", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneSetParent(IntPtr scene, ulong objectId, ulong parentId);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_set_active", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneSetActive(IntPtr scene, ulong objectId, int active);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_set_transform", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneSetTransform(
        IntPtr scene,
        ulong objectId,
        float positionX,
        float positionY,
        float positionZ,
        float rotationX,
        float rotationY,
        float rotationZ,
        float rotationW,
        float scaleX,
        float scaleY,
        float scaleZ);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_set_renderable", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneSetRenderable(
        IntPtr scene,
        ulong objectId,
        int primitiveType,
        ref PrimitiveParams parameters);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_clear_renderable", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneClearRenderable(IntPtr scene, ulong objectId);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_set_script_ready", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneSetScriptReady(IntPtr scene, ulong objectId, int ready);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_get_world_matrix", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneGetWorldMatrix(
        IntPtr scene,
        ulong objectId,
        [Out] float[] outMatrix16);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_get_renderable_count", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern int SceneGetRenderableCount(IntPtr scene);

    [DllImport(LibraryName, EntryPoint = "tdark_core_scene_render", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void SceneRender(IntPtr runtime, IntPtr scene);

    internal delegate void LogCallback(int level, IntPtr message);

    [DllImport(LibraryName, EntryPoint = "tdark_core_set_log_callback", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void SetLogCallback(LogCallback callback);

    [DllImport(LibraryName, EntryPoint = "tdark_core_log", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    internal static extern void Log(int level, [MarshalAs(UnmanagedType.LPStr)] string message);
}

// appended log bridge
