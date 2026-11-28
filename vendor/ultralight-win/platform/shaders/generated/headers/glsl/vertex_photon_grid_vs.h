// Generated shader header for vertex_photon_grid_vs
// Generated from: vertex_photon_grid.glsl

#pragma once

static const char* vertex_photon_grid_vs_source = R"GLSL(#version 420

layout(binding = 0, std140) uniform type_Uniforms
{
    vec4 State;
    layout(row_major) mat4 Transform;
    ivec4 Integer4[2];
    vec4 Scalar4[2];
    vec4 Vector[8];
    ivec4 ClipData;
    layout(row_major) mat4 Clip[8];
} Uniforms;

layout(binding = 2) uniform sampler2D SPIRV_Cross_CombinedTexture2SPIRV_Cross_DummySampler;

layout(location = 0) in vec2 in_var_POSITION;
layout(location = 1) in uint in_var_TEXCOORD0;
layout(location = 2) in uint in_var_TEXCOORD1;
layout(location = 0) out vec2 out_var_TEXCOORD0;
layout(location = 1) out vec2 out_var_TEXCOORD1;
layout(location = 2) flat out vec4 out_var_COLOR0;
layout(location = 3) flat out vec4 out_var_TEXCOORD2;
layout(location = 4) flat out uvec4 out_var_TEXCOORD3;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    uint _58 = (in_var_TEXCOORD1 & 65535u) * 8u;
    vec4 _66 = texelFetch(SPIRV_Cross_CombinedTexture2SPIRV_Cross_DummySampler, ivec3(int(_58 & 4095u), int(_58 >> 12u), 0).xy, 0);
    uint _67 = _58 + 1u;
    vec4 _75 = texelFetch(SPIRV_Cross_CombinedTexture2SPIRV_Cross_DummySampler, ivec3(int(_67 & 4095u), int(_67 >> 12u), 0).xy, 0);
    uint _76 = _58 + 2u;
    vec4 _84 = texelFetch(SPIRV_Cross_CombinedTexture2SPIRV_Cross_DummySampler, ivec3(int(_76 & 4095u), int(_76 >> 12u), 0).xy, 0);
    uint _85 = _58 + 3u;
    vec4 _93 = texelFetch(SPIRV_Cross_CombinedTexture2SPIRV_Cross_DummySampler, ivec3(int(_85 & 4095u), int(_85 >> 12u), 0).xy, 0);
    uint _94 = _58 + 4u;
    uint _105 = uint(_84.x + 0.5);
    uint _108 = uint(_84.z + 0.5);
    uint _109 = in_var_TEXCOORD0 - _108;
    float _110 = _75.z;
    gl_Position = vec4(in_var_POSITION, 0.0, 1.0) * spvWorkaroundRowMajor(Uniforms.Transform);
    out_var_TEXCOORD0 = in_var_POSITION;
    out_var_TEXCOORD1 = (in_var_POSITION * _66.xy) + _66.zw;
    out_var_COLOR0 = texelFetch(SPIRV_Cross_CombinedTexture2SPIRV_Cross_DummySampler, ivec3(int(_94 & 4095u), int(_94 >> 12u), 0).xy, 0);
    out_var_TEXCOORD2 = vec4(_75.x + (float(_109 % _105) * _110), _75.y + (float(_109 / _105) * _110), _110, float(_93.y > 0.5));
    out_var_TEXCOORD3 = uvec4(in_var_TEXCOORD0, _108, uint(_84.w + 0.5), uint(_93.x + 0.5));
}

)GLSL";