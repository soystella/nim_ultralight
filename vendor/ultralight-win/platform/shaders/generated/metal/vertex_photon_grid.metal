#include <metal_stdlib>
#include <simd/simd.h>

using namespace metal;

struct type_Uniforms
{
    float4 State;
    float4x4 Transform;
    int4 Integer4[2];
    float4 Scalar4[2];
    float4 Vector[8];
    int4 ClipData;
    float4x4 Clip[8];
};

struct main0_out
{
    float2 out_var_TEXCOORD0 [[user(locn0)]];
    float2 out_var_TEXCOORD1 [[user(locn1)]];
    float4 out_var_COLOR0 [[user(locn2)]];
    float4 out_var_TEXCOORD2 [[user(locn3)]];
    uint4 out_var_TEXCOORD3 [[user(locn4)]];
    float4 gl_Position [[position]];
};

struct main0_in
{
    float2 in_var_POSITION [[attribute(0)]];
    uint in_var_TEXCOORD0 [[attribute(1)]];
    uint in_var_TEXCOORD1 [[attribute(2)]];
};

vertex main0_out main0(main0_in in [[stage_in]], constant type_Uniforms& Uniforms [[buffer(0)]], texture2d<float> Texture2 [[texture(2)]])
{
    main0_out out = {};
    uint _58 = (in.in_var_TEXCOORD1 & 65535u) * 8u;
    float4 _66 = Texture2.read(uint2(int3(int(_58 & 4095u), int(_58 >> 12u), 0).xy), 0);
    uint _67 = _58 + 1u;
    float4 _75 = Texture2.read(uint2(int3(int(_67 & 4095u), int(_67 >> 12u), 0).xy), 0);
    uint _76 = _58 + 2u;
    float4 _84 = Texture2.read(uint2(int3(int(_76 & 4095u), int(_76 >> 12u), 0).xy), 0);
    uint _85 = _58 + 3u;
    float4 _93 = Texture2.read(uint2(int3(int(_85 & 4095u), int(_85 >> 12u), 0).xy), 0);
    uint _94 = _58 + 4u;
    uint _105 = uint(_84.x + 0.5);
    uint _108 = uint(_84.z + 0.5);
    uint _109 = in.in_var_TEXCOORD0 - _108;
    float _110 = _75.z;
    out.gl_Position = Uniforms.Transform * float4(in.in_var_POSITION, 0.0, 1.0);
    out.out_var_TEXCOORD0 = in.in_var_POSITION;
    out.out_var_TEXCOORD1 = (in.in_var_POSITION * _66.xy) + _66.zw;
    out.out_var_COLOR0 = Texture2.read(uint2(int3(int(_94 & 4095u), int(_94 >> 12u), 0).xy), 0);
    out.out_var_TEXCOORD2 = float4(_75.x + (float(_109 % _105) * _110), _75.y + (float(_109 / _105) * _110), _110, float(_93.y > 0.5));
    out.out_var_TEXCOORD3 = uint4(in.in_var_TEXCOORD0, _108, uint(_84.w + 0.5), uint(_93.x + 0.5));
    return out;
}

