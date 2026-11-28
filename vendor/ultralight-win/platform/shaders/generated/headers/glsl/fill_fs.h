// Generated shader header for fill_fs
// Generated from: fill.glsl

#pragma once

static const char* fill_fs_source = R"GLSL(#version 420
#if defined(GL_EXT_control_flow_attributes)
#extension GL_EXT_control_flow_attributes : require
#define SPIRV_CROSS_FLATTEN [[flatten]]
#define SPIRV_CROSS_BRANCH [[dont_flatten]]
#define SPIRV_CROSS_UNROLL [[unroll]]
#define SPIRV_CROSS_LOOP [[dont_unroll]]
#else
#define SPIRV_CROSS_FLATTEN
#define SPIRV_CROSS_BRANCH
#define SPIRV_CROSS_UNROLL
#define SPIRV_CROSS_LOOP
#endif

vec4 _170;
float _188;
vec4 _189;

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

layout(binding = 0) uniform sampler2D SPIRV_Cross_CombinedTexture0Sampler0;
layout(binding = 1) uniform sampler2D SPIRV_Cross_CombinedTexture1Sampler0;
layout(binding = 2) uniform sampler2D SPIRV_Cross_CombinedTexture2Sampler0;

layout(location = 0) in vec4 in_var_COLOR0;
layout(location = 1) in vec2 in_var_TEXCOORD0;
layout(location = 2) in vec2 in_var_TEXCOORD1;
layout(location = 3) in vec4 in_var_COLOR1;
layout(location = 4) in vec4 in_var_COLOR2;
layout(location = 5) in vec4 in_var_COLOR3;
layout(location = 6) in vec4 in_var_COLOR4;
layout(location = 7) in vec4 in_var_COLOR5;
layout(location = 8) in vec4 in_var_COLOR6;
layout(location = 9) in vec4 in_var_COLOR7;
layout(location = 0) out vec4 out_var_SV_Target;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    uint _216 = uint(in_var_COLOR1.x + 0.5);
    vec4 _5772;
    switch (_216)
    {
        case 0u:
        {
            _5772 = in_var_COLOR0;
            break;
        }
        case 1u:
        {
            vec4 _5771;
            do
            {
                vec2 _5561 = dFdx(in_var_TEXCOORD0);
                vec2 _5562 = dFdy(in_var_TEXCOORD0);
                uint _5566 = uint(in_var_COLOR1.z + 0.5);
                if (_5566 == 1u)
                {
                    _5771 = textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp((floor(in_var_TEXCOORD0 * in_var_COLOR2.xy) + vec2(0.5)) / in_var_COLOR2.xy, in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * in_var_COLOR0;
                    break;
                }
                if (_5566 == 2u)
                {
                    vec2 _5589 = vec2(1.0) / in_var_COLOR2.xy;
                    vec2 _5590 = in_var_TEXCOORD0 * in_var_COLOR2.xy;
                    vec2 _5592 = floor(_5590 - vec2(0.5));
                    vec2 _5593 = _5592 + vec2(0.5);
                    vec2 _5594 = _5590 - _5593;
                    vec2 _5595 = _5594 * 0.5;
                    vec2 _5599 = _5594 * (vec2(-0.5) + (_5594 * (vec2(1.0) - _5595)));
                    vec2 _5600 = _5594 * _5594;
                    vec2 _5601 = _5594 * 1.5;
                    vec2 _5608 = _5594 * (vec2(0.5) + (_5594 * (vec2(2.0) - _5601)));
                    vec2 _5610 = _5600 * (vec2(-0.5) + _5595);
                    vec2 _5611 = (vec2(1.0) + (_5600 * (vec2(-2.5) + _5601))) + _5608;
                    vec2 _5613 = (_5592 + vec2(-0.5)) * _5589;
                    vec2 _5616 = (_5593 + (_5608 / _5611)) * _5589;
                    vec2 _5618 = (_5592 + vec2(2.5)) * _5589;
                    float _5621 = _5616.x;
                    float _5627 = _5611.x;
                    float _5629 = _5627 * _5599.y;
                    float _5634 = _5616.y;
                    float _5640 = _5611.y;
                    float _5641 = _5599.x * _5640;
                    float _5649 = _5627 * _5640;
                    float _5660 = _5610.x * _5640;
                    float _5671 = _5627 * _5610.y;
                    vec4 _5680 = clamp((((((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_5621, _5613.y), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _5629) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_5613.x, _5634), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _5641)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_5616, in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _5649)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_5618.x, _5634), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _5660)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_5621, _5618.y), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _5671)) / vec4((((_5629 + _5641) + _5649) + _5660) + _5671), vec4(0.0), vec4(1.0));
                    vec3 _5681 = _5680.xyz;
                    vec3 _5683 = vec3(_5680.w);
                    bvec3 _6526 = isnan(_5681);
                    bvec3 _6527 = isnan(_5683);
                    vec3 _6528 = min(_5681, _5683);
                    vec3 _6529 = vec3(_6526.x ? _5683.x : _6528.x, _6526.y ? _5683.y : _6528.y, _6526.z ? _5683.z : _6528.z);
                    vec3 _5684 = vec3(_6527.x ? _5681.x : _6529.x, _6527.y ? _5681.y : _6529.y, _6527.z ? _5681.z : _6529.z);
                    _5771 = vec4(_5684.x, _5684.y, _5684.z, _5680.w) * in_var_COLOR0;
                    break;
                }
                vec2 _5765;
                if (in_var_COLOR2.x > 0.0)
                {
                    vec2 _5699 = ceil(vec2(length(_5561 * in_var_COLOR2.xy), length(_5562 * in_var_COLOR2.xy)) - vec2(0.015625));
                    float _5700 = _5699.x;
                    float _5701 = _5699.y;
                    if ((isnan(_5701) ? _5700 : (isnan(_5700) ? _5701 : max(_5700, _5701))) > 2.0)
                    {
                        float _5711;
                        if (_5700 > 2.0)
                        {
                            _5711 = isnan(8.0) ? _5700 : (isnan(_5700) ? 8.0 : min(_5700, 8.0));
                        }
                        else
                        {
                            _5711 = 1.0;
                        }
                        uint _5712 = uint(_5711);
                        float _5718;
                        if (_5701 > 2.0)
                        {
                            _5718 = isnan(8.0) ? _5701 : (isnan(_5701) ? 8.0 : min(_5701, 8.0));
                        }
                        else
                        {
                            _5718 = 1.0;
                        }
                        uint _5719 = uint(_5718);
                        vec4 _5723;
                        _5723 = vec4(0.0);
                        vec4 _5724;
                        SPIRV_CROSS_LOOP
                        for (uint _5726 = 0u; _5726 < _5719; _5723 = _5724, _5726++)
                        {
                            float _5735 = ((float(_5726) + 0.5) / float(_5719)) - 0.5;
                            _5724 = _5723;
                            SPIRV_CROSS_LOOP
                            for (uint _5739 = 0u; _5739 < _5712; )
                            {
                                _5724 += textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp((in_var_TEXCOORD0 + (_5561 * (((float(_5739) + 0.5) / float(_5712)) - 0.5))) + (_5562 * _5735), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0);
                                _5739++;
                                continue;
                            }
                        }
                        _5771 = (_5723 / vec4(float(_5712 * _5719))) * in_var_COLOR0;
                        break;
                    }
                    _5765 = clamp(in_var_TEXCOORD0, in_var_COLOR3.xy, in_var_COLOR3.zw);
                }
                else
                {
                    _5765 = in_var_TEXCOORD0;
                }
                _5771 = texture(SPIRV_Cross_CombinedTexture0Sampler0, _5765) * in_var_COLOR0;
                break;
            } while(false);
            _5772 = _5771;
            break;
        }
        case 2u:
        {
            vec4 _5558;
            do
            {
                vec2 _5391 = Uniforms.Vector[1].zw + Uniforms.Vector[1].xy;
                vec2 _5409 = fract((((Uniforms.Vector[2].xy * in_var_TEXCOORD1.x) + (Uniforms.Vector[2].zw * in_var_TEXCOORD1.y)) + Uniforms.Vector[3].xy) / _5391) * _5391;
                uint _5413 = uint(in_var_COLOR1.z + 0.5);
                vec2 _5419;
                if (_5413 == 1u)
                {
                    _5419 = floor(_5409) + vec2(0.5);
                }
                else
                {
                    _5419 = _5409;
                }
                bool _5429;
                if (!(_5419.x >= Uniforms.Vector[1].z))
                {
                    _5429 = _5419.y >= Uniforms.Vector[1].w;
                }
                else
                {
                    _5429 = true;
                }
                if (_5429)
                {
                    _5558 = vec4(0.0);
                    break;
                }
                vec2 _5435 = Uniforms.Vector[0].zw - Uniforms.Vector[0].xy;
                vec2 _5437 = ((_5419 / Uniforms.Vector[1].zw) * _5435) + Uniforms.Vector[0].xy;
                if (_5413 == 2u)
                {
                    bvec2 _6546 = isnan(_5435);
                    bvec2 _6547 = isnan(vec2(9.9999999747524270787835121154785e-07));
                    vec2 _6548 = max(_5435, vec2(9.9999999747524270787835121154785e-07));
                    vec2 _6549 = vec2(_6546.x ? vec2(9.9999999747524270787835121154785e-07).x : _6548.x, _6546.y ? vec2(9.9999999747524270787835121154785e-07).y : _6548.y);
                    vec2 _5442 = Uniforms.Vector[1].zw / vec2(_6547.x ? _5435.x : _6549.x, _6547.y ? _5435.y : _6549.y);
                    vec2 _5443 = vec2(0.5) / _5442;
                    vec2 _5444 = Uniforms.Vector[0].xy + _5443;
                    vec2 _5445 = Uniforms.Vector[0].zw - _5443;
                    vec2 _5446 = vec2(1.0) / _5442;
                    vec2 _5447 = _5437 * _5442;
                    vec2 _5449 = floor(_5447 - vec2(0.5));
                    vec2 _5450 = _5449 + vec2(0.5);
                    vec2 _5451 = _5447 - _5450;
                    vec2 _5452 = _5451 * 0.5;
                    vec2 _5456 = _5451 * (vec2(-0.5) + (_5451 * (vec2(1.0) - _5452)));
                    vec2 _5457 = _5451 * _5451;
                    vec2 _5458 = _5451 * 1.5;
                    vec2 _5465 = _5451 * (vec2(0.5) + (_5451 * (vec2(2.0) - _5458)));
                    vec2 _5467 = _5457 * (vec2(-0.5) + _5452);
                    vec2 _5468 = (vec2(1.0) + (_5457 * (vec2(-2.5) + _5458))) + _5465;
                    vec2 _5470 = (_5449 + vec2(-0.5)) * _5446;
                    vec2 _5473 = (_5450 + (_5465 / _5468)) * _5446;
                    vec2 _5475 = (_5449 + vec2(2.5)) * _5446;
                    float _5478 = _5473.x;
                    float _5484 = _5468.x;
                    float _5486 = _5484 * _5456.y;
                    float _5491 = _5473.y;
                    float _5497 = _5468.y;
                    float _5498 = _5456.x * _5497;
                    float _5506 = _5484 * _5497;
                    float _5517 = _5467.x * _5497;
                    float _5528 = _5484 * _5467.y;
                    vec4 _5537 = clamp((((((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_5478, _5470.y), _5444, _5445), 0.0) * _5486) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_5470.x, _5491), _5444, _5445), 0.0) * _5498)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_5473, _5444, _5445), 0.0) * _5506)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_5475.x, _5491), _5444, _5445), 0.0) * _5517)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_5478, _5475.y), _5444, _5445), 0.0) * _5528)) / vec4((((_5486 + _5498) + _5506) + _5517) + _5528), vec4(0.0), vec4(1.0));
                    vec3 _5538 = _5537.xyz;
                    vec3 _5540 = vec3(_5537.w);
                    bvec3 _6551 = isnan(_5538);
                    bvec3 _6552 = isnan(_5540);
                    vec3 _6553 = min(_5538, _5540);
                    vec3 _6554 = vec3(_6551.x ? _5540.x : _6553.x, _6551.y ? _5540.y : _6553.y, _6551.z ? _5540.z : _6553.z);
                    vec3 _5541 = vec3(_6552.x ? _5538.x : _6554.x, _6552.y ? _5538.y : _6554.y, _6552.z ? _5538.z : _6554.z);
                    _5558 = vec4(_5541.x, _5541.y, _5541.z, _5537.w) * in_var_COLOR0;
                    break;
                }
                vec2 _5552;
                if (Uniforms.Vector[3].z > 0.0)
                {
                    _5552 = clamp(_5437, Uniforms.Vector[0].xy + Uniforms.Vector[3].zw, Uniforms.Vector[0].zw - Uniforms.Vector[3].zw);
                }
                else
                {
                    _5552 = _5437;
                }
                _5558 = texture(SPIRV_Cross_CombinedTexture0Sampler0, _5552) * in_var_COLOR0;
                break;
            } while(false);
            _5772 = _5558;
            break;
        }
        case 3u:
        {
            vec4 _5382;
            do
            {
                uint _4987 = uint(in_var_COLOR1.y + 0.5);
                uint _4991 = uint(in_var_COLOR1.z + 0.5);
                float _5126;
                if (_4991 == 1u)
                {
                    float _5044 = isnan(9.9999999747524270787835121154785e-07) ? in_var_COLOR3.z : (isnan(in_var_COLOR3.z) ? 9.9999999747524270787835121154785e-07 : max(in_var_COLOR3.z, 9.9999999747524270787835121154785e-07));
                    vec2 _5045 = in_var_TEXCOORD1 - in_var_COLOR2.xy;
                    _5045.y = _5045.y * _5044;
                    vec2 _5049 = in_var_COLOR2.zw - in_var_COLOR2.xy;
                    _5049.y = _5049.y * _5044;
                    float _5053 = in_var_COLOR3.y - in_var_COLOR3.x;
                    float _5056 = dot(_5049, _5049) - (_5053 * _5053);
                    float _5059 = dot(_5045, _5049) + (in_var_COLOR3.x * _5053);
                    float _5062 = dot(_5045, _5045) - (in_var_COLOR3.x * in_var_COLOR3.x);
                    float _5104;
                    if (abs(_5056) < 9.9999999747524270787835121154785e-07)
                    {
                        float _5098;
                        if (abs(_5059) > 9.9999999747524270787835121154785e-07)
                        {
                            _5098 = _5062 / (2.0 * _5059);
                        }
                        else
                        {
                            _5098 = 0.0;
                        }
                        if ((in_var_COLOR3.x + (_5098 * _5053)) < 0.0)
                        {
                            _5382 = vec4(0.0);
                            break;
                        }
                        _5104 = _5098;
                    }
                    else
                    {
                        float _5070 = (_5059 * _5059) - (_5056 * _5062);
                        if (_5070 < 0.0)
                        {
                            _5382 = vec4(0.0);
                            break;
                        }
                        float _5074 = sqrt(_5070);
                        float _5076 = (_5059 + _5074) / _5056;
                        float _5078 = (_5059 - _5074) / _5056;
                        bool _5081 = (in_var_COLOR3.x + (_5076 * _5053)) >= 0.0;
                        if (_5081)
                        {
                        }
                        else
                        {
                            if (!((in_var_COLOR3.x + (_5078 * _5053)) >= 0.0))
                            {
                                _5382 = vec4(0.0);
                                break;
                            }
                        }
                        _5104 = _5081 ? _5076 : _5078;
                    }
                    uint _5108 = uint(in_var_COLOR1.w + 0.5);
                    float _5125;
                    do
                    {
                        if (_5108 == 2u)
                        {
                            _5125 = fract(_5104);
                            break;
                        }
                        if (_5108 == 1u)
                        {
                            _5125 = 1.0 - abs((fract(_5104 * 0.5) * 2.0) - 1.0);
                            break;
                        }
                        _5125 = clamp(_5104, 0.0, 1.0);
                        break;
                    } while(false);
                    _5126 = _5125;
                }
                else
                {
                    float _5037;
                    if (_4991 == 2u)
                    {
                        vec2 _5028 = in_var_TEXCOORD1 - in_var_COLOR2.xy;
                        _5037 = fract((atan(_5028.x, -_5028.y) - in_var_COLOR2.z) * 0.15915493667125701904296875);
                    }
                    else
                    {
                        vec2 _5002 = in_var_COLOR2.zw - in_var_COLOR2.xy;
                        float _5006 = dot(in_var_TEXCOORD1 - in_var_COLOR2.xy, _5002) / dot(_5002, _5002);
                        uint _5010 = uint(in_var_COLOR1.w + 0.5);
                        float _5027;
                        do
                        {
                            if (_5010 == 2u)
                            {
                                _5027 = fract(_5006);
                                break;
                            }
                            if (_5010 == 1u)
                            {
                                _5027 = 1.0 - abs((fract(_5006 * 0.5) * 2.0) - 1.0);
                                break;
                            }
                            _5027 = clamp(_5006, 0.0, 1.0);
                            break;
                        } while(false);
                        _5037 = _5027;
                    }
                    _5126 = _5037;
                }
                if (_4987 > 11u)
                {
                    uint _5130 = _4987 - 1u;
                    uint _5135;
                    _5135 = 0u;
                    uint _5136;
                    uint _5133;
                    SPIRV_CROSS_LOOP
                    for (uint _5132 = _5130, _5137 = 0u; _5137 < 10u; _5132 = _5133, _5135 = _5136, _5137++)
                    {
                        if (_5135 >= _5132)
                        {
                            break;
                        }
                        uint _5147 = ((_5135 + _5132) + 1u) >> 1u;
                        vec4 _5159 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2((float(_5147) + 0.5) / in_var_COLOR4.y, in_var_COLOR4.w), 0.0);
                        bool _5171 = (((floor((_5159.x * 255.0) + 0.5) * 256.0) + floor((_5159.y * 255.0) + 0.5)) * 1.525902189314365386962890625e-05) <= _5126;
                        if (_5171)
                        {
                            _5133 = _5132;
                        }
                        else
                        {
                            _5133 = _5147 - 1u;
                        }
                        _5136 = _5171 ? _5147 : _5135;
                    }
                    float _5184 = (float(_5135) + 0.5) / in_var_COLOR4.y;
                    vec4 _5189 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_5184, in_var_COLOR4.w), 0.0);
                    float _5200 = ((floor((_5189.x * 255.0) + 0.5) * 256.0) + floor((_5189.y * 255.0) + 0.5)) * 1.525902189314365386962890625e-05;
                    float _5205 = (float(min((_5135 + 1u), _5130)) + 0.5) / in_var_COLOR4.y;
                    vec4 _5208 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_5205, in_var_COLOR4.w), 0.0);
                    float _5220 = (((floor((_5208.x * 255.0) + 0.5) * 256.0) + floor((_5208.y * 255.0) + 0.5)) * 1.525902189314365386962890625e-05) - _5200;
                    float _5230;
                    if (_5220 > 9.9999999747524270787835121154785e-07)
                    {
                        _5230 = clamp((_5126 - _5200) / _5220, 0.0, 1.0);
                    }
                    else
                    {
                        _5230 = (_5126 < _5200) ? 0.0 : 1.0;
                    }
                    _5382 = mix(textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_5184, in_var_COLOR4.z), 0.0), textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_5205, in_var_COLOR4.z), 0.0), vec4(_5230)) * in_var_COLOR4.x;
                    break;
                }
                vec4 _5257 = mix(in_var_COLOR5, in_var_COLOR6, vec4(clamp((_5126 - in_var_COLOR4.x) / (in_var_COLOR4.y - in_var_COLOR4.x), 0.0, 1.0)));
                vec4 _5381;
                if (_4987 > 2u)
                {
                    vec4 _5268 = mix(_5257, in_var_COLOR7, vec4(clamp((_5126 - in_var_COLOR4.y) / (in_var_COLOR4.z - in_var_COLOR4.y), 0.0, 1.0)));
                    vec4 _5380;
                    if (_4987 > 3u)
                    {
                        vec4 _5281 = mix(_5268, Uniforms.Vector[0u], vec4(clamp((_5126 - in_var_COLOR4.z) / (Uniforms.Scalar4[0].x - in_var_COLOR4.z), 0.0, 1.0)));
                        vec4 _5379;
                        if (_4987 > 4u)
                        {
                            vec4 _5294 = mix(_5281, Uniforms.Vector[1u], vec4(clamp((_5126 - Uniforms.Scalar4[0].x) / (Uniforms.Scalar4[0].y - Uniforms.Scalar4[0].x), 0.0, 1.0)));
                            vec4 _5378;
                            if (_4987 > 5u)
                            {
                                vec4 _5307 = mix(_5294, Uniforms.Vector[2u], vec4(clamp((_5126 - Uniforms.Scalar4[0].y) / (Uniforms.Scalar4[0].z - Uniforms.Scalar4[0].y), 0.0, 1.0)));
                                vec4 _5377;
                                if (_4987 > 6u)
                                {
                                    vec4 _5320 = mix(_5307, Uniforms.Vector[3u], vec4(clamp((_5126 - Uniforms.Scalar4[0].z) / (Uniforms.Scalar4[0].w - Uniforms.Scalar4[0].z), 0.0, 1.0)));
                                    vec4 _5376;
                                    if (_4987 > 7u)
                                    {
                                        vec4 _5333 = mix(_5320, Uniforms.Vector[4u], vec4(clamp((_5126 - Uniforms.Scalar4[0].w) / (Uniforms.Scalar4[1].x - Uniforms.Scalar4[0].w), 0.0, 1.0)));
                                        vec4 _5375;
                                        if (_4987 > 8u)
                                        {
                                            vec4 _5346 = mix(_5333, Uniforms.Vector[5u], vec4(clamp((_5126 - Uniforms.Scalar4[1].x) / (Uniforms.Scalar4[1].y - Uniforms.Scalar4[1].x), 0.0, 1.0)));
                                            vec4 _5374;
                                            if (_4987 > 9u)
                                            {
                                                vec4 _5359 = mix(_5346, Uniforms.Vector[6u], vec4(clamp((_5126 - Uniforms.Scalar4[1].y) / (Uniforms.Scalar4[1].z - Uniforms.Scalar4[1].y), 0.0, 1.0)));
                                                vec4 _5373;
                                                if (_4987 > 10u)
                                                {
                                                    _5373 = mix(_5359, Uniforms.Vector[7u], vec4(clamp((_5126 - Uniforms.Scalar4[1].z) / (Uniforms.Scalar4[1].w - Uniforms.Scalar4[1].z), 0.0, 1.0)));
                                                }
                                                else
                                                {
                                                    _5373 = _5359;
                                                }
                                                _5374 = _5373;
                                            }
                                            else
                                            {
                                                _5374 = _5346;
                                            }
                                            _5375 = _5374;
                                        }
                                        else
                                        {
                                            _5375 = _5333;
                                        }
                                        _5376 = _5375;
                                    }
                                    else
                                    {
                                        _5376 = _5320;
                                    }
                                    _5377 = _5376;
                                }
                                else
                                {
                                    _5377 = _5307;
                                }
                                _5378 = _5377;
                            }
                            else
                            {
                                _5378 = _5294;
                            }
                            _5379 = _5378;
                        }
                        else
                        {
                            _5379 = _5281;
                        }
                        _5380 = _5379;
                    }
                    else
                    {
                        _5380 = _5268;
                    }
                    _5381 = _5380;
                }
                else
                {
                    _5381 = _5257;
                }
                _5382 = _5381;
                break;
            } while(false);
            _5772 = _5382;
            break;
        }
        case 7u:
        {
            vec4 _4981;
            do
            {
                vec2 _3614;
                vec2 _3611 = (in_var_TEXCOORD0 - vec2(0.5)) * in_var_COLOR1.zw;
                float _4232;
                do
                {
                    _3614 = in_var_COLOR1.zw * 0.5;
                    float _3616 = -_3614.x;
                    float _3619 = _3616 + in_var_COLOR2.x;
                    float _3621 = -_3614.y;
                    float _3624 = _3621 + in_var_COLOR3.x;
                    vec2 _3626 = _3611 - vec2(_3619, _3624);
                    bool _3633;
                    if ((in_var_COLOR2.x * in_var_COLOR3.x) > 0.0)
                    {
                        _3633 = _3611.x < _3619;
                    }
                    else
                    {
                        _3633 = false;
                    }
                    bool _3638;
                    if (_3633)
                    {
                        _3638 = _3611.y <= _3624;
                    }
                    else
                    {
                        _3638 = false;
                    }
                    if (_3638)
                    {
                        vec2 _3641 = vec2(in_var_COLOR2.x, in_var_COLOR3.x);
                        float _3769;
                        do
                        {
                            if (abs(in_var_COLOR2.x - in_var_COLOR3.x) < 0.100000001490116119384765625)
                            {
                                _3769 = length(_3626) - in_var_COLOR2.x;
                                break;
                            }
                            vec2 _3651 = abs(_3626);
                            vec2 _3659;
                            vec2 _3660;
                            if (_3651.x > _3651.y)
                            {
                                _3659 = _3651.yx;
                                _3660 = _3641.yx;
                            }
                            else
                            {
                                _3659 = _3651;
                                _3660 = _3641;
                            }
                            float _3665 = (_3660.y * _3660.y) - (_3660.x * _3660.x);
                            float _3668 = (_3660.x * _3659.x) / _3665;
                            float _3671 = (_3660.y * _3659.y) / _3665;
                            float _3672 = _3668 * _3668;
                            float _3673 = _3671 * _3671;
                            float _3675 = (_3672 + _3673) - 1.0;
                            float _3676 = _3675 * 0.3333333432674407958984375;
                            float _3678 = (_3676 * _3676) * _3676;
                            float _3679 = _3672 * _3673;
                            float _3681 = _3678 + (_3679 * 2.0);
                            float _3682 = _3678 + _3679;
                            float _3684 = _3668 + (_3668 * _3673);
                            float _3755;
                            if (_3682 < 0.0)
                            {
                                float _3729 = acos(_3681 / _3678) * 0.3333333432674407958984375;
                                float _3730 = cos(_3729);
                                float _3732 = sin(_3729) * 1.73205077648162841796875;
                                float _3733 = _3675 * (-0.3333333432674407958984375);
                                float _3738 = sqrt((_3733 * ((_3730 + _3732) + 2.0)) + _3672);
                                float _3743 = sqrt((_3733 * ((_3730 - _3732) + 2.0)) + _3672);
                                _3755 = (((_3743 + (float(int(sign(_3665))) * _3738)) + (abs(_3684) / (_3738 * _3743))) - _3668) * 0.5;
                            }
                            else
                            {
                                float _3692 = ((2.0 * _3668) * _3671) * sqrt(_3682);
                                float _3693 = _3681 + _3692;
                                float _3699 = float(int(sign(_3693))) * pow(abs(_3693), 0.3333333432674407958984375);
                                float _3700 = _3681 - _3692;
                                float _3706 = float(int(sign(_3700))) * pow(abs(_3700), 0.3333333432674407958984375);
                                float _3712 = (((-_3699) - _3706) - (_3675 * 1.33333337306976318359375)) + (2.0 * _3672);
                                float _3714 = (_3699 - _3706) * 1.73205077648162841796875;
                                float _3718 = sqrt((_3712 * _3712) + (_3714 * _3714));
                                _3755 = (((_3714 / sqrt(_3718 - _3712)) + ((2.0 * _3684) / _3718)) - _3668) * 0.5;
                            }
                            float _3760 = _3660.y * sqrt(1.0 - (_3755 * _3755));
                            _3769 = length(vec2(_3660.x * _3755, _3760) - _3659) * float(int(sign(_3659.y - _3760)));
                            break;
                        } while(false);
                        _4232 = _3769;
                        break;
                    }
                    float _3772 = _3614.x - in_var_COLOR2.y;
                    float _3775 = _3621 + in_var_COLOR3.y;
                    vec2 _3777 = _3611 - vec2(_3772, _3775);
                    bool _3784;
                    if ((in_var_COLOR2.y * in_var_COLOR3.y) > 0.0)
                    {
                        _3784 = _3611.x >= _3772;
                    }
                    else
                    {
                        _3784 = false;
                    }
                    bool _3789;
                    if (_3784)
                    {
                        _3789 = _3611.y <= _3775;
                    }
                    else
                    {
                        _3789 = false;
                    }
                    if (_3789)
                    {
                        vec2 _3792 = vec2(in_var_COLOR2.y, in_var_COLOR3.y);
                        float _3920;
                        do
                        {
                            if (abs(in_var_COLOR2.y - in_var_COLOR3.y) < 0.100000001490116119384765625)
                            {
                                _3920 = length(_3777) - in_var_COLOR2.y;
                                break;
                            }
                            vec2 _3802 = abs(_3777);
                            vec2 _3810;
                            vec2 _3811;
                            if (_3802.x > _3802.y)
                            {
                                _3810 = _3802.yx;
                                _3811 = _3792.yx;
                            }
                            else
                            {
                                _3810 = _3802;
                                _3811 = _3792;
                            }
                            float _3816 = (_3811.y * _3811.y) - (_3811.x * _3811.x);
                            float _3819 = (_3811.x * _3810.x) / _3816;
                            float _3822 = (_3811.y * _3810.y) / _3816;
                            float _3823 = _3819 * _3819;
                            float _3824 = _3822 * _3822;
                            float _3826 = (_3823 + _3824) - 1.0;
                            float _3827 = _3826 * 0.3333333432674407958984375;
                            float _3829 = (_3827 * _3827) * _3827;
                            float _3830 = _3823 * _3824;
                            float _3832 = _3829 + (_3830 * 2.0);
                            float _3833 = _3829 + _3830;
                            float _3835 = _3819 + (_3819 * _3824);
                            float _3906;
                            if (_3833 < 0.0)
                            {
                                float _3880 = acos(_3832 / _3829) * 0.3333333432674407958984375;
                                float _3881 = cos(_3880);
                                float _3883 = sin(_3880) * 1.73205077648162841796875;
                                float _3884 = _3826 * (-0.3333333432674407958984375);
                                float _3889 = sqrt((_3884 * ((_3881 + _3883) + 2.0)) + _3823);
                                float _3894 = sqrt((_3884 * ((_3881 - _3883) + 2.0)) + _3823);
                                _3906 = (((_3894 + (float(int(sign(_3816))) * _3889)) + (abs(_3835) / (_3889 * _3894))) - _3819) * 0.5;
                            }
                            else
                            {
                                float _3843 = ((2.0 * _3819) * _3822) * sqrt(_3833);
                                float _3844 = _3832 + _3843;
                                float _3850 = float(int(sign(_3844))) * pow(abs(_3844), 0.3333333432674407958984375);
                                float _3851 = _3832 - _3843;
                                float _3857 = float(int(sign(_3851))) * pow(abs(_3851), 0.3333333432674407958984375);
                                float _3863 = (((-_3850) - _3857) - (_3826 * 1.33333337306976318359375)) + (2.0 * _3823);
                                float _3865 = (_3850 - _3857) * 1.73205077648162841796875;
                                float _3869 = sqrt((_3863 * _3863) + (_3865 * _3865));
                                _3906 = (((_3865 / sqrt(_3869 - _3863)) + ((2.0 * _3835) / _3869)) - _3819) * 0.5;
                            }
                            float _3911 = _3811.y * sqrt(1.0 - (_3906 * _3906));
                            _3920 = length(vec2(_3811.x * _3906, _3911) - _3810) * float(int(sign(_3810.y - _3911)));
                            break;
                        } while(false);
                        _4232 = _3920;
                        break;
                    }
                    float _3923 = _3614.x - in_var_COLOR2.z;
                    float _3926 = _3614.y - in_var_COLOR3.z;
                    vec2 _3928 = _3611 - vec2(_3923, _3926);
                    bool _3935;
                    if ((in_var_COLOR2.z * in_var_COLOR3.z) > 0.0)
                    {
                        _3935 = _3611.x >= _3923;
                    }
                    else
                    {
                        _3935 = false;
                    }
                    bool _3940;
                    if (_3935)
                    {
                        _3940 = _3611.y >= _3926;
                    }
                    else
                    {
                        _3940 = false;
                    }
                    if (_3940)
                    {
                        vec2 _3943 = vec2(in_var_COLOR2.z, in_var_COLOR3.z);
                        float _4071;
                        do
                        {
                            if (abs(in_var_COLOR2.z - in_var_COLOR3.z) < 0.100000001490116119384765625)
                            {
                                _4071 = length(_3928) - in_var_COLOR2.z;
                                break;
                            }
                            vec2 _3953 = abs(_3928);
                            vec2 _3961;
                            vec2 _3962;
                            if (_3953.x > _3953.y)
                            {
                                _3961 = _3953.yx;
                                _3962 = _3943.yx;
                            }
                            else
                            {
                                _3961 = _3953;
                                _3962 = _3943;
                            }
                            float _3967 = (_3962.y * _3962.y) - (_3962.x * _3962.x);
                            float _3970 = (_3962.x * _3961.x) / _3967;
                            float _3973 = (_3962.y * _3961.y) / _3967;
                            float _3974 = _3970 * _3970;
                            float _3975 = _3973 * _3973;
                            float _3977 = (_3974 + _3975) - 1.0;
                            float _3978 = _3977 * 0.3333333432674407958984375;
                            float _3980 = (_3978 * _3978) * _3978;
                            float _3981 = _3974 * _3975;
                            float _3983 = _3980 + (_3981 * 2.0);
                            float _3984 = _3980 + _3981;
                            float _3986 = _3970 + (_3970 * _3975);
                            float _4057;
                            if (_3984 < 0.0)
                            {
                                float _4031 = acos(_3983 / _3980) * 0.3333333432674407958984375;
                                float _4032 = cos(_4031);
                                float _4034 = sin(_4031) * 1.73205077648162841796875;
                                float _4035 = _3977 * (-0.3333333432674407958984375);
                                float _4040 = sqrt((_4035 * ((_4032 + _4034) + 2.0)) + _3974);
                                float _4045 = sqrt((_4035 * ((_4032 - _4034) + 2.0)) + _3974);
                                _4057 = (((_4045 + (float(int(sign(_3967))) * _4040)) + (abs(_3986) / (_4040 * _4045))) - _3970) * 0.5;
                            }
                            else
                            {
                                float _3994 = ((2.0 * _3970) * _3973) * sqrt(_3984);
                                float _3995 = _3983 + _3994;
                                float _4001 = float(int(sign(_3995))) * pow(abs(_3995), 0.3333333432674407958984375);
                                float _4002 = _3983 - _3994;
                                float _4008 = float(int(sign(_4002))) * pow(abs(_4002), 0.3333333432674407958984375);
                                float _4014 = (((-_4001) - _4008) - (_3977 * 1.33333337306976318359375)) + (2.0 * _3974);
                                float _4016 = (_4001 - _4008) * 1.73205077648162841796875;
                                float _4020 = sqrt((_4014 * _4014) + (_4016 * _4016));
                                _4057 = (((_4016 / sqrt(_4020 - _4014)) + ((2.0 * _3986) / _4020)) - _3970) * 0.5;
                            }
                            float _4062 = _3962.y * sqrt(1.0 - (_4057 * _4057));
                            _4071 = length(vec2(_3962.x * _4057, _4062) - _3961) * float(int(sign(_3961.y - _4062)));
                            break;
                        } while(false);
                        _4232 = _4071;
                        break;
                    }
                    float _4074 = _3616 + in_var_COLOR2.w;
                    float _4077 = _3614.y - in_var_COLOR3.w;
                    vec2 _4079 = _3611 - vec2(_4074, _4077);
                    bool _4086;
                    if ((in_var_COLOR2.w * in_var_COLOR3.w) > 0.0)
                    {
                        _4086 = _3611.x < _4074;
                    }
                    else
                    {
                        _4086 = false;
                    }
                    bool _4091;
                    if (_4086)
                    {
                        _4091 = _3611.y > _4077;
                    }
                    else
                    {
                        _4091 = false;
                    }
                    if (_4091)
                    {
                        vec2 _4094 = vec2(in_var_COLOR2.w, in_var_COLOR3.w);
                        float _4222;
                        do
                        {
                            if (abs(in_var_COLOR2.w - in_var_COLOR3.w) < 0.100000001490116119384765625)
                            {
                                _4222 = length(_4079) - in_var_COLOR2.w;
                                break;
                            }
                            vec2 _4104 = abs(_4079);
                            vec2 _4112;
                            vec2 _4113;
                            if (_4104.x > _4104.y)
                            {
                                _4112 = _4104.yx;
                                _4113 = _4094.yx;
                            }
                            else
                            {
                                _4112 = _4104;
                                _4113 = _4094;
                            }
                            float _4118 = (_4113.y * _4113.y) - (_4113.x * _4113.x);
                            float _4121 = (_4113.x * _4112.x) / _4118;
                            float _4124 = (_4113.y * _4112.y) / _4118;
                            float _4125 = _4121 * _4121;
                            float _4126 = _4124 * _4124;
                            float _4128 = (_4125 + _4126) - 1.0;
                            float _4129 = _4128 * 0.3333333432674407958984375;
                            float _4131 = (_4129 * _4129) * _4129;
                            float _4132 = _4125 * _4126;
                            float _4134 = _4131 + (_4132 * 2.0);
                            float _4135 = _4131 + _4132;
                            float _4137 = _4121 + (_4121 * _4126);
                            float _4208;
                            if (_4135 < 0.0)
                            {
                                float _4182 = acos(_4134 / _4131) * 0.3333333432674407958984375;
                                float _4183 = cos(_4182);
                                float _4185 = sin(_4182) * 1.73205077648162841796875;
                                float _4186 = _4128 * (-0.3333333432674407958984375);
                                float _4191 = sqrt((_4186 * ((_4183 + _4185) + 2.0)) + _4125);
                                float _4196 = sqrt((_4186 * ((_4183 - _4185) + 2.0)) + _4125);
                                _4208 = (((_4196 + (float(int(sign(_4118))) * _4191)) + (abs(_4137) / (_4191 * _4196))) - _4121) * 0.5;
                            }
                            else
                            {
                                float _4145 = ((2.0 * _4121) * _4124) * sqrt(_4135);
                                float _4146 = _4134 + _4145;
                                float _4152 = float(int(sign(_4146))) * pow(abs(_4146), 0.3333333432674407958984375);
                                float _4153 = _4134 - _4145;
                                float _4159 = float(int(sign(_4153))) * pow(abs(_4153), 0.3333333432674407958984375);
                                float _4165 = (((-_4152) - _4159) - (_4128 * 1.33333337306976318359375)) + (2.0 * _4125);
                                float _4167 = (_4152 - _4159) * 1.73205077648162841796875;
                                float _4171 = sqrt((_4165 * _4165) + (_4167 * _4167));
                                _4208 = (((_4167 / sqrt(_4171 - _4165)) + ((2.0 * _4137) / _4171)) - _4121) * 0.5;
                            }
                            float _4213 = _4113.y * sqrt(1.0 - (_4208 * _4208));
                            _4222 = length(vec2(_4113.x * _4208, _4213) - _4112) * float(int(sign(_4112.y - _4213)));
                            break;
                        } while(false);
                        _4232 = _4222;
                        break;
                    }
                    vec2 _4224 = abs(_3611) - _3614;
                    float _4225 = _4224.x;
                    float _4226 = _4224.y;
                    float _4227 = isnan(_4226) ? _4225 : (isnan(_4225) ? _4226 : max(_4225, _4226));
                    bvec2 _6571 = isnan(_4224);
                    bvec2 _6572 = isnan(vec2(0.0));
                    vec2 _6573 = max(_4224, vec2(0.0));
                    vec2 _6574 = vec2(_6571.x ? vec2(0.0).x : _6573.x, _6571.y ? vec2(0.0).y : _6573.y);
                    _4232 = (isnan(0.0) ? _4227 : (isnan(_4227) ? 0.0 : min(_4227, 0.0))) + length(vec2(_6572.x ? _4224.x : _6574.x, _6572.y ? _4224.y : _6574.y));
                    break;
                } while(false);
                bool _4236 = !any(greaterThan(in_var_COLOR2 * in_var_COLOR3, vec4(0.0)));
                if (in_var_COLOR1.y > 0.5)
                {
                    bool _4250;
                    if (_4236)
                    {
                        _4250 = !any(greaterThan(in_var_COLOR6 * in_var_COLOR7, vec4(0.0)));
                    }
                    else
                    {
                        _4250 = false;
                    }
                    if (_4250)
                    {
                        vec2 _4253 = dFdx(_3611);
                        vec2 _4254 = dFdy(_3611);
                        vec2 _4257 = (_4253 * _4253) + (_4254 * _4254);
                        bvec2 _6576 = isnan(_4257);
                        bvec2 _6577 = isnan(vec2(9.9999996826552253889678874634872e-21));
                        vec2 _6578 = max(_4257, vec2(9.9999996826552253889678874634872e-21));
                        vec2 _6579 = vec2(_6576.x ? vec2(9.9999996826552253889678874634872e-21).x : _6578.x, _6576.y ? vec2(9.9999996826552253889678874634872e-21).y : _6578.y);
                        vec2 _4259 = inversesqrt(vec2(_6577.x ? _4257.x : _6579.x, _6577.y ? _4257.y : _6579.y));
                        vec2 _4260 = _3611 * _4259;
                        vec2 _4261 = _3614 * _4259;
                        vec2 _4262 = _4260 + vec2(0.5);
                        bvec2 _6581 = isnan(_4262);
                        bvec2 _6582 = isnan(_4261);
                        vec2 _6583 = min(_4262, _4261);
                        vec2 _6584 = vec2(_6581.x ? _4261.x : _6583.x, _6581.y ? _4261.y : _6583.y);
                        vec2 _4264 = _4260 - vec2(0.5);
                        vec2 _4265 = -_4261;
                        bvec2 _6586 = isnan(_4264);
                        bvec2 _6587 = isnan(_4265);
                        vec2 _6588 = max(_4264, _4265);
                        vec2 _6589 = vec2(_6586.x ? _4265.x : _6588.x, _6586.y ? _4265.y : _6588.y);
                        vec2 _4268 = clamp(vec2(_6582.x ? _4262.x : _6584.x, _6582.y ? _4262.y : _6584.y) - vec2(_6587.x ? _4264.x : _6589.x, _6587.y ? _4264.y : _6589.y), vec2(0.0), vec2(1.0));
                        vec2 _4273 = (_3611 - in_var_COLOR4.xy) * _4259;
                        vec2 _4275 = (in_var_COLOR4.zw * 0.5) * _4259;
                        vec2 _4276 = _4273 + vec2(0.5);
                        bvec2 _6591 = isnan(_4276);
                        bvec2 _6592 = isnan(_4275);
                        vec2 _6593 = min(_4276, _4275);
                        vec2 _6594 = vec2(_6591.x ? _4275.x : _6593.x, _6591.y ? _4275.y : _6593.y);
                        vec2 _4278 = _4273 - vec2(0.5);
                        vec2 _4279 = -_4275;
                        bvec2 _6596 = isnan(_4278);
                        bvec2 _6597 = isnan(_4279);
                        vec2 _6598 = max(_4278, _4279);
                        vec2 _6599 = vec2(_6596.x ? _4279.x : _6598.x, _6596.y ? _4279.y : _6598.y);
                        vec2 _4282 = clamp(vec2(_6592.x ? _4276.x : _6594.x, _6592.y ? _4276.y : _6594.y) - vec2(_6597.x ? _4278.x : _6599.x, _6597.y ? _4278.y : _6599.y), vec2(0.0), vec2(1.0));
                        _4981 = in_var_COLOR0 * clamp((_4268.x * _4268.y) - (_4282.x * _4282.y), 0.0, 1.0);
                        break;
                    }
                    vec2 _4289 = _3611 - in_var_COLOR4.xy;
                    float _4910;
                    do
                    {
                        vec2 _4292 = in_var_COLOR4.zw * 0.5;
                        float _4293 = _4292.x;
                        float _4294 = -_4293;
                        float _4297 = _4294 + in_var_COLOR6.x;
                        float _4298 = _4292.y;
                        float _4299 = -_4298;
                        float _4302 = _4299 + in_var_COLOR7.x;
                        vec2 _4304 = _4289 - vec2(_4297, _4302);
                        bool _4311;
                        if ((in_var_COLOR6.x * in_var_COLOR7.x) > 0.0)
                        {
                            _4311 = _4289.x < _4297;
                        }
                        else
                        {
                            _4311 = false;
                        }
                        bool _4316;
                        if (_4311)
                        {
                            _4316 = _4289.y <= _4302;
                        }
                        else
                        {
                            _4316 = false;
                        }
                        if (_4316)
                        {
                            vec2 _4319 = vec2(in_var_COLOR6.x, in_var_COLOR7.x);
                            float _4447;
                            do
                            {
                                if (abs(in_var_COLOR6.x - in_var_COLOR7.x) < 0.100000001490116119384765625)
                                {
                                    _4447 = length(_4304) - in_var_COLOR6.x;
                                    break;
                                }
                                vec2 _4329 = abs(_4304);
                                vec2 _4337;
                                vec2 _4338;
                                if (_4329.x > _4329.y)
                                {
                                    _4337 = _4329.yx;
                                    _4338 = _4319.yx;
                                }
                                else
                                {
                                    _4337 = _4329;
                                    _4338 = _4319;
                                }
                                float _4343 = (_4338.y * _4338.y) - (_4338.x * _4338.x);
                                float _4346 = (_4338.x * _4337.x) / _4343;
                                float _4349 = (_4338.y * _4337.y) / _4343;
                                float _4350 = _4346 * _4346;
                                float _4351 = _4349 * _4349;
                                float _4353 = (_4350 + _4351) - 1.0;
                                float _4354 = _4353 * 0.3333333432674407958984375;
                                float _4356 = (_4354 * _4354) * _4354;
                                float _4357 = _4350 * _4351;
                                float _4359 = _4356 + (_4357 * 2.0);
                                float _4360 = _4356 + _4357;
                                float _4362 = _4346 + (_4346 * _4351);
                                float _4433;
                                if (_4360 < 0.0)
                                {
                                    float _4407 = acos(_4359 / _4356) * 0.3333333432674407958984375;
                                    float _4408 = cos(_4407);
                                    float _4410 = sin(_4407) * 1.73205077648162841796875;
                                    float _4411 = _4353 * (-0.3333333432674407958984375);
                                    float _4416 = sqrt((_4411 * ((_4408 + _4410) + 2.0)) + _4350);
                                    float _4421 = sqrt((_4411 * ((_4408 - _4410) + 2.0)) + _4350);
                                    _4433 = (((_4421 + (float(int(sign(_4343))) * _4416)) + (abs(_4362) / (_4416 * _4421))) - _4346) * 0.5;
                                }
                                else
                                {
                                    float _4370 = ((2.0 * _4346) * _4349) * sqrt(_4360);
                                    float _4371 = _4359 + _4370;
                                    float _4377 = float(int(sign(_4371))) * pow(abs(_4371), 0.3333333432674407958984375);
                                    float _4378 = _4359 - _4370;
                                    float _4384 = float(int(sign(_4378))) * pow(abs(_4378), 0.3333333432674407958984375);
                                    float _4390 = (((-_4377) - _4384) - (_4353 * 1.33333337306976318359375)) + (2.0 * _4350);
                                    float _4392 = (_4377 - _4384) * 1.73205077648162841796875;
                                    float _4396 = sqrt((_4390 * _4390) + (_4392 * _4392));
                                    _4433 = (((_4392 / sqrt(_4396 - _4390)) + ((2.0 * _4362) / _4396)) - _4346) * 0.5;
                                }
                                float _4438 = _4338.y * sqrt(1.0 - (_4433 * _4433));
                                _4447 = length(vec2(_4338.x * _4433, _4438) - _4337) * float(int(sign(_4337.y - _4438)));
                                break;
                            } while(false);
                            _4910 = _4447;
                            break;
                        }
                        float _4450 = _4293 - in_var_COLOR6.y;
                        float _4453 = _4299 + in_var_COLOR7.y;
                        vec2 _4455 = _4289 - vec2(_4450, _4453);
                        bool _4462;
                        if ((in_var_COLOR6.y * in_var_COLOR7.y) > 0.0)
                        {
                            _4462 = _4289.x >= _4450;
                        }
                        else
                        {
                            _4462 = false;
                        }
                        bool _4467;
                        if (_4462)
                        {
                            _4467 = _4289.y <= _4453;
                        }
                        else
                        {
                            _4467 = false;
                        }
                        if (_4467)
                        {
                            vec2 _4470 = vec2(in_var_COLOR6.y, in_var_COLOR7.y);
                            float _4598;
                            do
                            {
                                if (abs(in_var_COLOR6.y - in_var_COLOR7.y) < 0.100000001490116119384765625)
                                {
                                    _4598 = length(_4455) - in_var_COLOR6.y;
                                    break;
                                }
                                vec2 _4480 = abs(_4455);
                                vec2 _4488;
                                vec2 _4489;
                                if (_4480.x > _4480.y)
                                {
                                    _4488 = _4480.yx;
                                    _4489 = _4470.yx;
                                }
                                else
                                {
                                    _4488 = _4480;
                                    _4489 = _4470;
                                }
                                float _4494 = (_4489.y * _4489.y) - (_4489.x * _4489.x);
                                float _4497 = (_4489.x * _4488.x) / _4494;
                                float _4500 = (_4489.y * _4488.y) / _4494;
                                float _4501 = _4497 * _4497;
                                float _4502 = _4500 * _4500;
                                float _4504 = (_4501 + _4502) - 1.0;
                                float _4505 = _4504 * 0.3333333432674407958984375;
                                float _4507 = (_4505 * _4505) * _4505;
                                float _4508 = _4501 * _4502;
                                float _4510 = _4507 + (_4508 * 2.0);
                                float _4511 = _4507 + _4508;
                                float _4513 = _4497 + (_4497 * _4502);
                                float _4584;
                                if (_4511 < 0.0)
                                {
                                    float _4558 = acos(_4510 / _4507) * 0.3333333432674407958984375;
                                    float _4559 = cos(_4558);
                                    float _4561 = sin(_4558) * 1.73205077648162841796875;
                                    float _4562 = _4504 * (-0.3333333432674407958984375);
                                    float _4567 = sqrt((_4562 * ((_4559 + _4561) + 2.0)) + _4501);
                                    float _4572 = sqrt((_4562 * ((_4559 - _4561) + 2.0)) + _4501);
                                    _4584 = (((_4572 + (float(int(sign(_4494))) * _4567)) + (abs(_4513) / (_4567 * _4572))) - _4497) * 0.5;
                                }
                                else
                                {
                                    float _4521 = ((2.0 * _4497) * _4500) * sqrt(_4511);
                                    float _4522 = _4510 + _4521;
                                    float _4528 = float(int(sign(_4522))) * pow(abs(_4522), 0.3333333432674407958984375);
                                    float _4529 = _4510 - _4521;
                                    float _4535 = float(int(sign(_4529))) * pow(abs(_4529), 0.3333333432674407958984375);
                                    float _4541 = (((-_4528) - _4535) - (_4504 * 1.33333337306976318359375)) + (2.0 * _4501);
                                    float _4543 = (_4528 - _4535) * 1.73205077648162841796875;
                                    float _4547 = sqrt((_4541 * _4541) + (_4543 * _4543));
                                    _4584 = (((_4543 / sqrt(_4547 - _4541)) + ((2.0 * _4513) / _4547)) - _4497) * 0.5;
                                }
                                float _4589 = _4489.y * sqrt(1.0 - (_4584 * _4584));
                                _4598 = length(vec2(_4489.x * _4584, _4589) - _4488) * float(int(sign(_4488.y - _4589)));
                                break;
                            } while(false);
                            _4910 = _4598;
                            break;
                        }
                        float _4601 = _4293 - in_var_COLOR6.z;
                        float _4604 = _4298 - in_var_COLOR7.z;
                        vec2 _4606 = _4289 - vec2(_4601, _4604);
                        bool _4613;
                        if ((in_var_COLOR6.z * in_var_COLOR7.z) > 0.0)
                        {
                            _4613 = _4289.x >= _4601;
                        }
                        else
                        {
                            _4613 = false;
                        }
                        bool _4618;
                        if (_4613)
                        {
                            _4618 = _4289.y >= _4604;
                        }
                        else
                        {
                            _4618 = false;
                        }
                        if (_4618)
                        {
                            vec2 _4621 = vec2(in_var_COLOR6.z, in_var_COLOR7.z);
                            float _4749;
                            do
                            {
                                if (abs(in_var_COLOR6.z - in_var_COLOR7.z) < 0.100000001490116119384765625)
                                {
                                    _4749 = length(_4606) - in_var_COLOR6.z;
                                    break;
                                }
                                vec2 _4631 = abs(_4606);
                                vec2 _4639;
                                vec2 _4640;
                                if (_4631.x > _4631.y)
                                {
                                    _4639 = _4631.yx;
                                    _4640 = _4621.yx;
                                }
                                else
                                {
                                    _4639 = _4631;
                                    _4640 = _4621;
                                }
                                float _4645 = (_4640.y * _4640.y) - (_4640.x * _4640.x);
                                float _4648 = (_4640.x * _4639.x) / _4645;
                                float _4651 = (_4640.y * _4639.y) / _4645;
                                float _4652 = _4648 * _4648;
                                float _4653 = _4651 * _4651;
                                float _4655 = (_4652 + _4653) - 1.0;
                                float _4656 = _4655 * 0.3333333432674407958984375;
                                float _4658 = (_4656 * _4656) * _4656;
                                float _4659 = _4652 * _4653;
                                float _4661 = _4658 + (_4659 * 2.0);
                                float _4662 = _4658 + _4659;
                                float _4664 = _4648 + (_4648 * _4653);
                                float _4735;
                                if (_4662 < 0.0)
                                {
                                    float _4709 = acos(_4661 / _4658) * 0.3333333432674407958984375;
                                    float _4710 = cos(_4709);
                                    float _4712 = sin(_4709) * 1.73205077648162841796875;
                                    float _4713 = _4655 * (-0.3333333432674407958984375);
                                    float _4718 = sqrt((_4713 * ((_4710 + _4712) + 2.0)) + _4652);
                                    float _4723 = sqrt((_4713 * ((_4710 - _4712) + 2.0)) + _4652);
                                    _4735 = (((_4723 + (float(int(sign(_4645))) * _4718)) + (abs(_4664) / (_4718 * _4723))) - _4648) * 0.5;
                                }
                                else
                                {
                                    float _4672 = ((2.0 * _4648) * _4651) * sqrt(_4662);
                                    float _4673 = _4661 + _4672;
                                    float _4679 = float(int(sign(_4673))) * pow(abs(_4673), 0.3333333432674407958984375);
                                    float _4680 = _4661 - _4672;
                                    float _4686 = float(int(sign(_4680))) * pow(abs(_4680), 0.3333333432674407958984375);
                                    float _4692 = (((-_4679) - _4686) - (_4655 * 1.33333337306976318359375)) + (2.0 * _4652);
                                    float _4694 = (_4679 - _4686) * 1.73205077648162841796875;
                                    float _4698 = sqrt((_4692 * _4692) + (_4694 * _4694));
                                    _4735 = (((_4694 / sqrt(_4698 - _4692)) + ((2.0 * _4664) / _4698)) - _4648) * 0.5;
                                }
                                float _4740 = _4640.y * sqrt(1.0 - (_4735 * _4735));
                                _4749 = length(vec2(_4640.x * _4735, _4740) - _4639) * float(int(sign(_4639.y - _4740)));
                                break;
                            } while(false);
                            _4910 = _4749;
                            break;
                        }
                        float _4752 = _4294 + in_var_COLOR6.w;
                        float _4755 = _4298 - in_var_COLOR7.w;
                        vec2 _4757 = _4289 - vec2(_4752, _4755);
                        bool _4764;
                        if ((in_var_COLOR6.w * in_var_COLOR7.w) > 0.0)
                        {
                            _4764 = _4289.x < _4752;
                        }
                        else
                        {
                            _4764 = false;
                        }
                        bool _4769;
                        if (_4764)
                        {
                            _4769 = _4289.y > _4755;
                        }
                        else
                        {
                            _4769 = false;
                        }
                        if (_4769)
                        {
                            vec2 _4772 = vec2(in_var_COLOR6.w, in_var_COLOR7.w);
                            float _4900;
                            do
                            {
                                if (abs(in_var_COLOR6.w - in_var_COLOR7.w) < 0.100000001490116119384765625)
                                {
                                    _4900 = length(_4757) - in_var_COLOR6.w;
                                    break;
                                }
                                vec2 _4782 = abs(_4757);
                                vec2 _4790;
                                vec2 _4791;
                                if (_4782.x > _4782.y)
                                {
                                    _4790 = _4782.yx;
                                    _4791 = _4772.yx;
                                }
                                else
                                {
                                    _4790 = _4782;
                                    _4791 = _4772;
                                }
                                float _4796 = (_4791.y * _4791.y) - (_4791.x * _4791.x);
                                float _4799 = (_4791.x * _4790.x) / _4796;
                                float _4802 = (_4791.y * _4790.y) / _4796;
                                float _4803 = _4799 * _4799;
                                float _4804 = _4802 * _4802;
                                float _4806 = (_4803 + _4804) - 1.0;
                                float _4807 = _4806 * 0.3333333432674407958984375;
                                float _4809 = (_4807 * _4807) * _4807;
                                float _4810 = _4803 * _4804;
                                float _4812 = _4809 + (_4810 * 2.0);
                                float _4813 = _4809 + _4810;
                                float _4815 = _4799 + (_4799 * _4804);
                                float _4886;
                                if (_4813 < 0.0)
                                {
                                    float _4860 = acos(_4812 / _4809) * 0.3333333432674407958984375;
                                    float _4861 = cos(_4860);
                                    float _4863 = sin(_4860) * 1.73205077648162841796875;
                                    float _4864 = _4806 * (-0.3333333432674407958984375);
                                    float _4869 = sqrt((_4864 * ((_4861 + _4863) + 2.0)) + _4803);
                                    float _4874 = sqrt((_4864 * ((_4861 - _4863) + 2.0)) + _4803);
                                    _4886 = (((_4874 + (float(int(sign(_4796))) * _4869)) + (abs(_4815) / (_4869 * _4874))) - _4799) * 0.5;
                                }
                                else
                                {
                                    float _4823 = ((2.0 * _4799) * _4802) * sqrt(_4813);
                                    float _4824 = _4812 + _4823;
                                    float _4830 = float(int(sign(_4824))) * pow(abs(_4824), 0.3333333432674407958984375);
                                    float _4831 = _4812 - _4823;
                                    float _4837 = float(int(sign(_4831))) * pow(abs(_4831), 0.3333333432674407958984375);
                                    float _4843 = (((-_4830) - _4837) - (_4806 * 1.33333337306976318359375)) + (2.0 * _4803);
                                    float _4845 = (_4830 - _4837) * 1.73205077648162841796875;
                                    float _4849 = sqrt((_4843 * _4843) + (_4845 * _4845));
                                    _4886 = (((_4845 / sqrt(_4849 - _4843)) + ((2.0 * _4815) / _4849)) - _4799) * 0.5;
                                }
                                float _4891 = _4791.y * sqrt(1.0 - (_4886 * _4886));
                                _4900 = length(vec2(_4791.x * _4886, _4891) - _4790) * float(int(sign(_4790.y - _4891)));
                                break;
                            } while(false);
                            _4910 = _4900;
                            break;
                        }
                        vec2 _4902 = abs(_4289) - _4292;
                        float _4903 = _4902.x;
                        float _4904 = _4902.y;
                        float _4905 = isnan(_4904) ? _4903 : (isnan(_4903) ? _4904 : max(_4903, _4904));
                        bvec2 _6611 = isnan(_4902);
                        bvec2 _6612 = isnan(vec2(0.0));
                        vec2 _6613 = max(_4902, vec2(0.0));
                        vec2 _6614 = vec2(_6611.x ? vec2(0.0).x : _6613.x, _6611.y ? vec2(0.0).y : _6613.y);
                        _4910 = (isnan(0.0) ? _4905 : (isnan(_4905) ? 0.0 : min(_4905, 0.0))) + length(vec2(_6612.x ? _4902.x : _6614.x, _6612.y ? _4902.y : _6614.y));
                        break;
                    } while(false);
                    float _4914 = clamp(0.5 - (_4232 / fwidth(_4232)), 0.0, 1.0);
                    float _4915 = -_4910;
                    float _4919 = clamp(0.5 - (_4915 / fwidth(_4915)), 0.0, 1.0);
                    _4981 = in_var_COLOR0 * (isnan(_4919) ? _4914 : (isnan(_4914) ? _4919 : min(_4914, _4919)));
                    break;
                }
                float _4948;
                if (_4236)
                {
                    vec2 _4929 = dFdx(_3611);
                    vec2 _4930 = dFdy(_3611);
                    vec2 _4933 = (_4929 * _4929) + (_4930 * _4930);
                    bvec2 _6621 = isnan(_4933);
                    bvec2 _6622 = isnan(vec2(9.9999996826552253889678874634872e-21));
                    vec2 _6623 = max(_4933, vec2(9.9999996826552253889678874634872e-21));
                    vec2 _6624 = vec2(_6621.x ? vec2(9.9999996826552253889678874634872e-21).x : _6623.x, _6621.y ? vec2(9.9999996826552253889678874634872e-21).y : _6623.y);
                    vec2 _4935 = inversesqrt(vec2(_6622.x ? _4933.x : _6624.x, _6622.y ? _4933.y : _6624.y));
                    vec2 _4936 = _3611 * _4935;
                    vec2 _4937 = _3614 * _4935;
                    vec2 _4938 = _4936 + vec2(0.5);
                    bvec2 _6626 = isnan(_4938);
                    bvec2 _6627 = isnan(_4937);
                    vec2 _6628 = min(_4938, _4937);
                    vec2 _6629 = vec2(_6626.x ? _4937.x : _6628.x, _6626.y ? _4937.y : _6628.y);
                    vec2 _4940 = _4936 - vec2(0.5);
                    vec2 _4941 = -_4937;
                    bvec2 _6631 = isnan(_4940);
                    bvec2 _6632 = isnan(_4941);
                    vec2 _6633 = max(_4940, _4941);
                    vec2 _6634 = vec2(_6631.x ? _4941.x : _6633.x, _6631.y ? _4941.y : _6633.y);
                    vec2 _4944 = clamp(vec2(_6627.x ? _4938.x : _6629.x, _6627.y ? _4938.y : _6629.y) - vec2(_6632.x ? _4940.x : _6634.x, _6632.y ? _4940.y : _6634.y), vec2(0.0), vec2(1.0));
                    _4948 = _4944.x * _4944.y;
                }
                else
                {
                    _4948 = clamp(0.5 - (_4232 / fwidth(_4232)), 0.0, 1.0);
                }
                vec4 _4949 = in_var_COLOR0 * _4948;
                vec4 _4980;
                if (in_var_COLOR4.x > 0.0)
                {
                    float _4955 = in_var_COLOR4.x * 0.5;
                    float _4956 = _4232 - _4955;
                    float _4960 = clamp(0.5 - (_4956 / fwidth(_4956)), 0.0, 1.0);
                    float _4962 = (-_4232) - _4955;
                    float _4966 = clamp(0.5 - (_4962 / fwidth(_4962)), 0.0, 1.0);
                    vec4 _4968 = in_var_COLOR5 * (isnan(_4966) ? _4960 : (isnan(_4960) ? _4966 : min(_4960, _4966)));
                    float _4971 = _4968.w;
                    float _4972 = 1.0 - _4971;
                    vec3 _4974 = _4968.xyz + (_4949.xyz * _4972);
                    vec4 _4975 = vec4(_4974.x, _4974.y, _4974.z, _189.w);
                    _4975.w = _4971 + (_4949.w * _4972);
                    _4980 = _4975;
                }
                else
                {
                    _4980 = _4949;
                }
                _4981 = _4980;
                break;
            } while(false);
            _5772 = _4981;
            break;
        }
        case 8u:
        {
            bool _1633 = in_var_COLOR1.y > 0.5;
            vec2 _1637 = in_var_TEXCOORD1 - in_var_COLOR2.xy;
            float _1638 = _1637.x;
            float _1639 = fwidth(_1638);
            float _1640 = _1637.y;
            float _1641 = fwidth(_1640);
            float _1642 = _1639 + _1641;
            float _2950;
            if (in_var_COLOR1.z <= 0.0)
            {
                float _2946;
                do
                {
                    vec2 _2336 = in_var_COLOR2.zw * 0.5;
                    float _2337 = _2336.x;
                    float _2338 = -_2337;
                    float _2341 = _2338 + in_var_COLOR3.x;
                    float _2342 = _2336.y;
                    float _2343 = -_2342;
                    float _2346 = _2343 + in_var_COLOR4.x;
                    vec2 _2348 = _1637 - vec2(_2341, _2346);
                    bool _2354;
                    if ((in_var_COLOR3.x * in_var_COLOR4.x) > 0.0)
                    {
                        _2354 = _1638 < _2341;
                    }
                    else
                    {
                        _2354 = false;
                    }
                    bool _2358;
                    if (_2354)
                    {
                        _2358 = _1640 <= _2346;
                    }
                    else
                    {
                        _2358 = false;
                    }
                    if (_2358)
                    {
                        vec2 _2361 = vec2(in_var_COLOR3.x, in_var_COLOR4.x);
                        float _2489;
                        do
                        {
                            if (abs(in_var_COLOR3.x - in_var_COLOR4.x) < 0.100000001490116119384765625)
                            {
                                _2489 = length(_2348) - in_var_COLOR3.x;
                                break;
                            }
                            vec2 _2371 = abs(_2348);
                            vec2 _2379;
                            vec2 _2380;
                            if (_2371.x > _2371.y)
                            {
                                _2379 = _2371.yx;
                                _2380 = _2361.yx;
                            }
                            else
                            {
                                _2379 = _2371;
                                _2380 = _2361;
                            }
                            float _2385 = (_2380.y * _2380.y) - (_2380.x * _2380.x);
                            float _2388 = (_2380.x * _2379.x) / _2385;
                            float _2391 = (_2380.y * _2379.y) / _2385;
                            float _2392 = _2388 * _2388;
                            float _2393 = _2391 * _2391;
                            float _2395 = (_2392 + _2393) - 1.0;
                            float _2396 = _2395 * 0.3333333432674407958984375;
                            float _2398 = (_2396 * _2396) * _2396;
                            float _2399 = _2392 * _2393;
                            float _2401 = _2398 + (_2399 * 2.0);
                            float _2402 = _2398 + _2399;
                            float _2404 = _2388 + (_2388 * _2393);
                            float _2475;
                            if (_2402 < 0.0)
                            {
                                float _2449 = acos(_2401 / _2398) * 0.3333333432674407958984375;
                                float _2450 = cos(_2449);
                                float _2452 = sin(_2449) * 1.73205077648162841796875;
                                float _2453 = _2395 * (-0.3333333432674407958984375);
                                float _2458 = sqrt((_2453 * ((_2450 + _2452) + 2.0)) + _2392);
                                float _2463 = sqrt((_2453 * ((_2450 - _2452) + 2.0)) + _2392);
                                _2475 = (((_2463 + (float(int(sign(_2385))) * _2458)) + (abs(_2404) / (_2458 * _2463))) - _2388) * 0.5;
                            }
                            else
                            {
                                float _2412 = ((2.0 * _2388) * _2391) * sqrt(_2402);
                                float _2413 = _2401 + _2412;
                                float _2419 = float(int(sign(_2413))) * pow(abs(_2413), 0.3333333432674407958984375);
                                float _2420 = _2401 - _2412;
                                float _2426 = float(int(sign(_2420))) * pow(abs(_2420), 0.3333333432674407958984375);
                                float _2432 = (((-_2419) - _2426) - (_2395 * 1.33333337306976318359375)) + (2.0 * _2392);
                                float _2434 = (_2419 - _2426) * 1.73205077648162841796875;
                                float _2438 = sqrt((_2432 * _2432) + (_2434 * _2434));
                                _2475 = (((_2434 / sqrt(_2438 - _2432)) + ((2.0 * _2404) / _2438)) - _2388) * 0.5;
                            }
                            float _2480 = _2380.y * sqrt(1.0 - (_2475 * _2475));
                            _2489 = length(vec2(_2380.x * _2475, _2480) - _2379) * float(int(sign(_2379.y - _2480)));
                            break;
                        } while(false);
                        _2946 = _2489;
                        break;
                    }
                    float _2492 = _2337 - in_var_COLOR3.y;
                    float _2495 = _2343 + in_var_COLOR4.y;
                    vec2 _2497 = _1637 - vec2(_2492, _2495);
                    bool _2503;
                    if ((in_var_COLOR3.y * in_var_COLOR4.y) > 0.0)
                    {
                        _2503 = _1638 >= _2492;
                    }
                    else
                    {
                        _2503 = false;
                    }
                    bool _2507;
                    if (_2503)
                    {
                        _2507 = _1640 <= _2495;
                    }
                    else
                    {
                        _2507 = false;
                    }
                    if (_2507)
                    {
                        vec2 _2510 = vec2(in_var_COLOR3.y, in_var_COLOR4.y);
                        float _2638;
                        do
                        {
                            if (abs(in_var_COLOR3.y - in_var_COLOR4.y) < 0.100000001490116119384765625)
                            {
                                _2638 = length(_2497) - in_var_COLOR3.y;
                                break;
                            }
                            vec2 _2520 = abs(_2497);
                            vec2 _2528;
                            vec2 _2529;
                            if (_2520.x > _2520.y)
                            {
                                _2528 = _2520.yx;
                                _2529 = _2510.yx;
                            }
                            else
                            {
                                _2528 = _2520;
                                _2529 = _2510;
                            }
                            float _2534 = (_2529.y * _2529.y) - (_2529.x * _2529.x);
                            float _2537 = (_2529.x * _2528.x) / _2534;
                            float _2540 = (_2529.y * _2528.y) / _2534;
                            float _2541 = _2537 * _2537;
                            float _2542 = _2540 * _2540;
                            float _2544 = (_2541 + _2542) - 1.0;
                            float _2545 = _2544 * 0.3333333432674407958984375;
                            float _2547 = (_2545 * _2545) * _2545;
                            float _2548 = _2541 * _2542;
                            float _2550 = _2547 + (_2548 * 2.0);
                            float _2551 = _2547 + _2548;
                            float _2553 = _2537 + (_2537 * _2542);
                            float _2624;
                            if (_2551 < 0.0)
                            {
                                float _2598 = acos(_2550 / _2547) * 0.3333333432674407958984375;
                                float _2599 = cos(_2598);
                                float _2601 = sin(_2598) * 1.73205077648162841796875;
                                float _2602 = _2544 * (-0.3333333432674407958984375);
                                float _2607 = sqrt((_2602 * ((_2599 + _2601) + 2.0)) + _2541);
                                float _2612 = sqrt((_2602 * ((_2599 - _2601) + 2.0)) + _2541);
                                _2624 = (((_2612 + (float(int(sign(_2534))) * _2607)) + (abs(_2553) / (_2607 * _2612))) - _2537) * 0.5;
                            }
                            else
                            {
                                float _2561 = ((2.0 * _2537) * _2540) * sqrt(_2551);
                                float _2562 = _2550 + _2561;
                                float _2568 = float(int(sign(_2562))) * pow(abs(_2562), 0.3333333432674407958984375);
                                float _2569 = _2550 - _2561;
                                float _2575 = float(int(sign(_2569))) * pow(abs(_2569), 0.3333333432674407958984375);
                                float _2581 = (((-_2568) - _2575) - (_2544 * 1.33333337306976318359375)) + (2.0 * _2541);
                                float _2583 = (_2568 - _2575) * 1.73205077648162841796875;
                                float _2587 = sqrt((_2581 * _2581) + (_2583 * _2583));
                                _2624 = (((_2583 / sqrt(_2587 - _2581)) + ((2.0 * _2553) / _2587)) - _2537) * 0.5;
                            }
                            float _2629 = _2529.y * sqrt(1.0 - (_2624 * _2624));
                            _2638 = length(vec2(_2529.x * _2624, _2629) - _2528) * float(int(sign(_2528.y - _2629)));
                            break;
                        } while(false);
                        _2946 = _2638;
                        break;
                    }
                    float _2641 = _2337 - in_var_COLOR3.z;
                    float _2644 = _2342 - in_var_COLOR4.z;
                    vec2 _2646 = _1637 - vec2(_2641, _2644);
                    bool _2652;
                    if ((in_var_COLOR3.z * in_var_COLOR4.z) > 0.0)
                    {
                        _2652 = _1638 >= _2641;
                    }
                    else
                    {
                        _2652 = false;
                    }
                    bool _2656;
                    if (_2652)
                    {
                        _2656 = _1640 >= _2644;
                    }
                    else
                    {
                        _2656 = false;
                    }
                    if (_2656)
                    {
                        vec2 _2659 = vec2(in_var_COLOR3.z, in_var_COLOR4.z);
                        float _2787;
                        do
                        {
                            if (abs(in_var_COLOR3.z - in_var_COLOR4.z) < 0.100000001490116119384765625)
                            {
                                _2787 = length(_2646) - in_var_COLOR3.z;
                                break;
                            }
                            vec2 _2669 = abs(_2646);
                            vec2 _2677;
                            vec2 _2678;
                            if (_2669.x > _2669.y)
                            {
                                _2677 = _2669.yx;
                                _2678 = _2659.yx;
                            }
                            else
                            {
                                _2677 = _2669;
                                _2678 = _2659;
                            }
                            float _2683 = (_2678.y * _2678.y) - (_2678.x * _2678.x);
                            float _2686 = (_2678.x * _2677.x) / _2683;
                            float _2689 = (_2678.y * _2677.y) / _2683;
                            float _2690 = _2686 * _2686;
                            float _2691 = _2689 * _2689;
                            float _2693 = (_2690 + _2691) - 1.0;
                            float _2694 = _2693 * 0.3333333432674407958984375;
                            float _2696 = (_2694 * _2694) * _2694;
                            float _2697 = _2690 * _2691;
                            float _2699 = _2696 + (_2697 * 2.0);
                            float _2700 = _2696 + _2697;
                            float _2702 = _2686 + (_2686 * _2691);
                            float _2773;
                            if (_2700 < 0.0)
                            {
                                float _2747 = acos(_2699 / _2696) * 0.3333333432674407958984375;
                                float _2748 = cos(_2747);
                                float _2750 = sin(_2747) * 1.73205077648162841796875;
                                float _2751 = _2693 * (-0.3333333432674407958984375);
                                float _2756 = sqrt((_2751 * ((_2748 + _2750) + 2.0)) + _2690);
                                float _2761 = sqrt((_2751 * ((_2748 - _2750) + 2.0)) + _2690);
                                _2773 = (((_2761 + (float(int(sign(_2683))) * _2756)) + (abs(_2702) / (_2756 * _2761))) - _2686) * 0.5;
                            }
                            else
                            {
                                float _2710 = ((2.0 * _2686) * _2689) * sqrt(_2700);
                                float _2711 = _2699 + _2710;
                                float _2717 = float(int(sign(_2711))) * pow(abs(_2711), 0.3333333432674407958984375);
                                float _2718 = _2699 - _2710;
                                float _2724 = float(int(sign(_2718))) * pow(abs(_2718), 0.3333333432674407958984375);
                                float _2730 = (((-_2717) - _2724) - (_2693 * 1.33333337306976318359375)) + (2.0 * _2690);
                                float _2732 = (_2717 - _2724) * 1.73205077648162841796875;
                                float _2736 = sqrt((_2730 * _2730) + (_2732 * _2732));
                                _2773 = (((_2732 / sqrt(_2736 - _2730)) + ((2.0 * _2702) / _2736)) - _2686) * 0.5;
                            }
                            float _2778 = _2678.y * sqrt(1.0 - (_2773 * _2773));
                            _2787 = length(vec2(_2678.x * _2773, _2778) - _2677) * float(int(sign(_2677.y - _2778)));
                            break;
                        } while(false);
                        _2946 = _2787;
                        break;
                    }
                    float _2790 = _2338 + in_var_COLOR3.w;
                    float _2793 = _2342 - in_var_COLOR4.w;
                    vec2 _2795 = _1637 - vec2(_2790, _2793);
                    bool _2801;
                    if ((in_var_COLOR3.w * in_var_COLOR4.w) > 0.0)
                    {
                        _2801 = _1638 < _2790;
                    }
                    else
                    {
                        _2801 = false;
                    }
                    bool _2805;
                    if (_2801)
                    {
                        _2805 = _1640 > _2793;
                    }
                    else
                    {
                        _2805 = false;
                    }
                    if (_2805)
                    {
                        vec2 _2808 = vec2(in_var_COLOR3.w, in_var_COLOR4.w);
                        float _2936;
                        do
                        {
                            if (abs(in_var_COLOR3.w - in_var_COLOR4.w) < 0.100000001490116119384765625)
                            {
                                _2936 = length(_2795) - in_var_COLOR3.w;
                                break;
                            }
                            vec2 _2818 = abs(_2795);
                            vec2 _2826;
                            vec2 _2827;
                            if (_2818.x > _2818.y)
                            {
                                _2826 = _2818.yx;
                                _2827 = _2808.yx;
                            }
                            else
                            {
                                _2826 = _2818;
                                _2827 = _2808;
                            }
                            float _2832 = (_2827.y * _2827.y) - (_2827.x * _2827.x);
                            float _2835 = (_2827.x * _2826.x) / _2832;
                            float _2838 = (_2827.y * _2826.y) / _2832;
                            float _2839 = _2835 * _2835;
                            float _2840 = _2838 * _2838;
                            float _2842 = (_2839 + _2840) - 1.0;
                            float _2843 = _2842 * 0.3333333432674407958984375;
                            float _2845 = (_2843 * _2843) * _2843;
                            float _2846 = _2839 * _2840;
                            float _2848 = _2845 + (_2846 * 2.0);
                            float _2849 = _2845 + _2846;
                            float _2851 = _2835 + (_2835 * _2840);
                            float _2922;
                            if (_2849 < 0.0)
                            {
                                float _2896 = acos(_2848 / _2845) * 0.3333333432674407958984375;
                                float _2897 = cos(_2896);
                                float _2899 = sin(_2896) * 1.73205077648162841796875;
                                float _2900 = _2842 * (-0.3333333432674407958984375);
                                float _2905 = sqrt((_2900 * ((_2897 + _2899) + 2.0)) + _2839);
                                float _2910 = sqrt((_2900 * ((_2897 - _2899) + 2.0)) + _2839);
                                _2922 = (((_2910 + (float(int(sign(_2832))) * _2905)) + (abs(_2851) / (_2905 * _2910))) - _2835) * 0.5;
                            }
                            else
                            {
                                float _2859 = ((2.0 * _2835) * _2838) * sqrt(_2849);
                                float _2860 = _2848 + _2859;
                                float _2866 = float(int(sign(_2860))) * pow(abs(_2860), 0.3333333432674407958984375);
                                float _2867 = _2848 - _2859;
                                float _2873 = float(int(sign(_2867))) * pow(abs(_2867), 0.3333333432674407958984375);
                                float _2879 = (((-_2866) - _2873) - (_2842 * 1.33333337306976318359375)) + (2.0 * _2839);
                                float _2881 = (_2866 - _2873) * 1.73205077648162841796875;
                                float _2885 = sqrt((_2879 * _2879) + (_2881 * _2881));
                                _2922 = (((_2881 / sqrt(_2885 - _2879)) + ((2.0 * _2851) / _2885)) - _2835) * 0.5;
                            }
                            float _2927 = _2827.y * sqrt(1.0 - (_2922 * _2922));
                            _2936 = length(vec2(_2827.x * _2922, _2927) - _2826) * float(int(sign(_2826.y - _2927)));
                            break;
                        } while(false);
                        _2946 = _2936;
                        break;
                    }
                    vec2 _2938 = abs(_1637) - _2336;
                    float _2939 = _2938.x;
                    float _2940 = _2938.y;
                    float _2941 = isnan(_2940) ? _2939 : (isnan(_2939) ? _2940 : max(_2939, _2940));
                    bvec2 _6651 = isnan(_2938);
                    bvec2 _6652 = isnan(vec2(0.0));
                    vec2 _6653 = max(_2938, vec2(0.0));
                    vec2 _6654 = vec2(_6651.x ? vec2(0.0).x : _6653.x, _6651.y ? vec2(0.0).y : _6653.y);
                    _2946 = (isnan(0.0) ? _2941 : (isnan(_2941) ? 0.0 : min(_2941, 0.0))) + length(vec2(_6652.x ? _2938.x : _6654.x, _6652.y ? _2938.y : _6654.y));
                    break;
                } while(false);
                _2950 = clamp(0.5 - (_2946 / (_1642 * 0.5)), 0.0, 1.0);
            }
            else
            {
                float _1648 = _1642 * 0.20000000298023223876953125;
                float _1652 = sqrt((in_var_COLOR1.z * in_var_COLOR1.z) + (_1648 * _1648));
                float _2332;
                do
                {
                    vec2 _1656 = in_var_COLOR2.zw * 0.5;
                    if ((dot(in_var_COLOR3, in_var_COLOR3) + dot(in_var_COLOR4, in_var_COLOR4)) == 0.0)
                    {
                        float _1663 = _1656.x;
                        float _1665 = _1652 * 1.41421353816986083984375;
                        float _1666 = (_1638 + _1663) / _1665;
                        float _1669 = float(int(sign(_1666)));
                        float _1670 = abs(_1666);
                        float _1677 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1670) * _1670)) * _1670)) * _1670);
                        float _1678 = _1677 * _1677;
                        float _1685 = (_1638 - _1663) / _1665;
                        float _1688 = float(int(sign(_1685)));
                        float _1689 = abs(_1685);
                        float _1696 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1689) * _1689)) * _1689)) * _1689);
                        float _1697 = _1696 * _1696;
                        float _1704 = _1656.y;
                        float _1706 = (_1640 + _1704) / _1665;
                        float _1709 = float(int(sign(_1706)));
                        float _1710 = abs(_1706);
                        float _1717 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1710) * _1710)) * _1710)) * _1710);
                        float _1718 = _1717 * _1717;
                        float _1725 = (_1640 - _1704) / _1665;
                        float _1728 = float(int(sign(_1725)));
                        float _1729 = abs(_1725);
                        float _1736 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1729) * _1729)) * _1729)) * _1729);
                        float _1737 = _1736 * _1736;
                        _2332 = ((0.5 + (0.5 * (_1669 - (_1669 / (_1678 * _1678))))) - (0.5 + (0.5 * (_1688 - (_1688 / (_1697 * _1697)))))) * ((0.5 + (0.5 * (_1709 - (_1709 / (_1718 * _1718))))) - (0.5 + (0.5 * (_1728 - (_1728 / (_1737 * _1737))))));
                        break;
                    }
                    float _1745 = _1656.y;
                    float _1746 = _1640 - _1745;
                    float _1747 = _1640 + _1745;
                    float _1749 = clamp((-3.0) * _1652, _1746, _1747);
                    float _1751 = clamp(3.0 * _1652, _1746, _1747);
                    float _1752 = _1751 - _1749;
                    float _1754 = _1652 * 1.41421353816986083984375;
                    float _1755 = _1749 / _1754;
                    float _1758 = float(int(sign(_1755)));
                    float _1759 = abs(_1755);
                    float _1766 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1759) * _1759)) * _1759)) * _1759);
                    float _1767 = _1766 * _1766;
                    float _1774 = (_1749 + (_1752 * 0.25)) / _1754;
                    float _1777 = float(int(sign(_1774)));
                    float _1778 = abs(_1774);
                    float _1785 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1778) * _1778)) * _1778)) * _1778);
                    float _1786 = _1785 * _1785;
                    float _1791 = 0.5 + (0.5 * (_1777 - (_1777 / (_1786 * _1786))));
                    float _1794 = _1640 - (_1749 + (_1752 * 0.125));
                    float _1795 = _1656.x;
                    float _1796 = -_1795;
                    float _1797 = -_1745;
                    float _1799 = _1797 + in_var_COLOR4.x;
                    float _1800 = _1799 - _1794;
                    bool _1801 = in_var_COLOR4.x > 0.0;
                    bool _1805;
                    if (_1801)
                    {
                        _1805 = _1800 > 0.0;
                    }
                    else
                    {
                        _1805 = false;
                    }
                    float _1818;
                    if (_1805)
                    {
                        float _1812 = 1.0 - ((_1800 * _1800) / (in_var_COLOR4.x * in_var_COLOR4.x));
                        _1818 = _1796 + (in_var_COLOR3.x * (1.0 - sqrt(isnan(0.0) ? _1812 : (isnan(_1812) ? 0.0 : max(_1812, 0.0)))));
                    }
                    else
                    {
                        _1818 = _1796;
                    }
                    float _1820 = _1745 - in_var_COLOR4.w;
                    float _1821 = _1794 - _1820;
                    bool _1822 = in_var_COLOR4.w > 0.0;
                    bool _1826;
                    if (_1822)
                    {
                        _1826 = _1821 > 0.0;
                    }
                    else
                    {
                        _1826 = false;
                    }
                    float _1839;
                    if (_1826)
                    {
                        float _1833 = 1.0 - ((_1821 * _1821) / (in_var_COLOR4.w * in_var_COLOR4.w));
                        _1839 = _1818 + (in_var_COLOR3.w * (1.0 - sqrt(isnan(0.0) ? _1833 : (isnan(_1833) ? 0.0 : max(_1833, 0.0)))));
                    }
                    else
                    {
                        _1839 = _1818;
                    }
                    float _1841 = _1797 + in_var_COLOR4.y;
                    float _1842 = _1841 - _1794;
                    bool _1843 = in_var_COLOR4.y > 0.0;
                    bool _1847;
                    if (_1843)
                    {
                        _1847 = _1842 > 0.0;
                    }
                    else
                    {
                        _1847 = false;
                    }
                    float _1860;
                    if (_1847)
                    {
                        float _1854 = 1.0 - ((_1842 * _1842) / (in_var_COLOR4.y * in_var_COLOR4.y));
                        _1860 = _1795 - (in_var_COLOR3.y * (1.0 - sqrt(isnan(0.0) ? _1854 : (isnan(_1854) ? 0.0 : max(_1854, 0.0)))));
                    }
                    else
                    {
                        _1860 = _1795;
                    }
                    float _1862 = _1745 - in_var_COLOR4.z;
                    float _1863 = _1794 - _1862;
                    bool _1864 = in_var_COLOR4.z > 0.0;
                    bool _1868;
                    if (_1864)
                    {
                        _1868 = _1863 > 0.0;
                    }
                    else
                    {
                        _1868 = false;
                    }
                    float _1881;
                    if (_1868)
                    {
                        float _1875 = 1.0 - ((_1863 * _1863) / (in_var_COLOR4.z * in_var_COLOR4.z));
                        _1881 = _1860 - (in_var_COLOR3.z * (1.0 - sqrt(isnan(0.0) ? _1875 : (isnan(_1875) ? 0.0 : max(_1875, 0.0)))));
                    }
                    else
                    {
                        _1881 = _1860;
                    }
                    float _1883 = (_1638 - _1839) / _1754;
                    float _1886 = float(int(sign(_1883)));
                    float _1887 = abs(_1883);
                    float _1894 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1887) * _1887)) * _1887)) * _1887);
                    float _1895 = _1894 * _1894;
                    float _1902 = (_1638 - _1881) / _1754;
                    float _1905 = float(int(sign(_1902)));
                    float _1906 = abs(_1902);
                    float _1913 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1906) * _1906)) * _1906)) * _1906);
                    float _1914 = _1913 * _1913;
                    float _1925 = (_1749 + (_1752 * 0.5)) / _1754;
                    float _1928 = float(int(sign(_1925)));
                    float _1929 = abs(_1925);
                    float _1936 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _1929) * _1929)) * _1929)) * _1929);
                    float _1937 = _1936 * _1936;
                    float _1942 = 0.5 + (0.5 * (_1928 - (_1928 / (_1937 * _1937))));
                    float _1945 = _1640 - (_1749 + (_1752 * 0.375));
                    float _1946 = _1799 - _1945;
                    bool _1950;
                    if (_1801)
                    {
                        _1950 = _1946 > 0.0;
                    }
                    else
                    {
                        _1950 = false;
                    }
                    float _1963;
                    if (_1950)
                    {
                        float _1957 = 1.0 - ((_1946 * _1946) / (in_var_COLOR4.x * in_var_COLOR4.x));
                        _1963 = _1796 + (in_var_COLOR3.x * (1.0 - sqrt(isnan(0.0) ? _1957 : (isnan(_1957) ? 0.0 : max(_1957, 0.0)))));
                    }
                    else
                    {
                        _1963 = _1796;
                    }
                    float _1964 = _1945 - _1820;
                    bool _1968;
                    if (_1822)
                    {
                        _1968 = _1964 > 0.0;
                    }
                    else
                    {
                        _1968 = false;
                    }
                    float _1981;
                    if (_1968)
                    {
                        float _1975 = 1.0 - ((_1964 * _1964) / (in_var_COLOR4.w * in_var_COLOR4.w));
                        _1981 = _1963 + (in_var_COLOR3.w * (1.0 - sqrt(isnan(0.0) ? _1975 : (isnan(_1975) ? 0.0 : max(_1975, 0.0)))));
                    }
                    else
                    {
                        _1981 = _1963;
                    }
                    float _1982 = _1841 - _1945;
                    bool _1986;
                    if (_1843)
                    {
                        _1986 = _1982 > 0.0;
                    }
                    else
                    {
                        _1986 = false;
                    }
                    float _1999;
                    if (_1986)
                    {
                        float _1993 = 1.0 - ((_1982 * _1982) / (in_var_COLOR4.y * in_var_COLOR4.y));
                        _1999 = _1795 - (in_var_COLOR3.y * (1.0 - sqrt(isnan(0.0) ? _1993 : (isnan(_1993) ? 0.0 : max(_1993, 0.0)))));
                    }
                    else
                    {
                        _1999 = _1795;
                    }
                    float _2000 = _1945 - _1862;
                    bool _2004;
                    if (_1864)
                    {
                        _2004 = _2000 > 0.0;
                    }
                    else
                    {
                        _2004 = false;
                    }
                    float _2017;
                    if (_2004)
                    {
                        float _2011 = 1.0 - ((_2000 * _2000) / (in_var_COLOR4.z * in_var_COLOR4.z));
                        _2017 = _1999 - (in_var_COLOR3.z * (1.0 - sqrt(isnan(0.0) ? _2011 : (isnan(_2011) ? 0.0 : max(_2011, 0.0)))));
                    }
                    else
                    {
                        _2017 = _1999;
                    }
                    float _2019 = (_1638 - _1981) / _1754;
                    float _2022 = float(int(sign(_2019)));
                    float _2023 = abs(_2019);
                    float _2030 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _2023) * _2023)) * _2023)) * _2023);
                    float _2031 = _2030 * _2030;
                    float _2038 = (_1638 - _2017) / _1754;
                    float _2041 = float(int(sign(_2038)));
                    float _2042 = abs(_2038);
                    float _2049 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _2042) * _2042)) * _2042)) * _2042);
                    float _2050 = _2049 * _2049;
                    float _2062 = (_1749 + (_1752 * 0.75)) / _1754;
                    float _2065 = float(int(sign(_2062)));
                    float _2066 = abs(_2062);
                    float _2073 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _2066) * _2066)) * _2066)) * _2066);
                    float _2074 = _2073 * _2073;
                    float _2079 = 0.5 + (0.5 * (_2065 - (_2065 / (_2074 * _2074))));
                    float _2082 = _1640 - (_1749 + (_1752 * 0.625));
                    float _2083 = _1799 - _2082;
                    bool _2087;
                    if (_1801)
                    {
                        _2087 = _2083 > 0.0;
                    }
                    else
                    {
                        _2087 = false;
                    }
                    float _2100;
                    if (_2087)
                    {
                        float _2094 = 1.0 - ((_2083 * _2083) / (in_var_COLOR4.x * in_var_COLOR4.x));
                        _2100 = _1796 + (in_var_COLOR3.x * (1.0 - sqrt(isnan(0.0) ? _2094 : (isnan(_2094) ? 0.0 : max(_2094, 0.0)))));
                    }
                    else
                    {
                        _2100 = _1796;
                    }
                    float _2101 = _2082 - _1820;
                    bool _2105;
                    if (_1822)
                    {
                        _2105 = _2101 > 0.0;
                    }
                    else
                    {
                        _2105 = false;
                    }
                    float _2118;
                    if (_2105)
                    {
                        float _2112 = 1.0 - ((_2101 * _2101) / (in_var_COLOR4.w * in_var_COLOR4.w));
                        _2118 = _2100 + (in_var_COLOR3.w * (1.0 - sqrt(isnan(0.0) ? _2112 : (isnan(_2112) ? 0.0 : max(_2112, 0.0)))));
                    }
                    else
                    {
                        _2118 = _2100;
                    }
                    float _2119 = _1841 - _2082;
                    bool _2123;
                    if (_1843)
                    {
                        _2123 = _2119 > 0.0;
                    }
                    else
                    {
                        _2123 = false;
                    }
                    float _2136;
                    if (_2123)
                    {
                        float _2130 = 1.0 - ((_2119 * _2119) / (in_var_COLOR4.y * in_var_COLOR4.y));
                        _2136 = _1795 - (in_var_COLOR3.y * (1.0 - sqrt(isnan(0.0) ? _2130 : (isnan(_2130) ? 0.0 : max(_2130, 0.0)))));
                    }
                    else
                    {
                        _2136 = _1795;
                    }
                    float _2137 = _2082 - _1862;
                    bool _2141;
                    if (_1864)
                    {
                        _2141 = _2137 > 0.0;
                    }
                    else
                    {
                        _2141 = false;
                    }
                    float _2154;
                    if (_2141)
                    {
                        float _2148 = 1.0 - ((_2137 * _2137) / (in_var_COLOR4.z * in_var_COLOR4.z));
                        _2154 = _2136 - (in_var_COLOR3.z * (1.0 - sqrt(isnan(0.0) ? _2148 : (isnan(_2148) ? 0.0 : max(_2148, 0.0)))));
                    }
                    else
                    {
                        _2154 = _2136;
                    }
                    float _2156 = (_1638 - _2118) / _1754;
                    float _2159 = float(int(sign(_2156)));
                    float _2160 = abs(_2156);
                    float _2167 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _2160) * _2160)) * _2160)) * _2160);
                    float _2168 = _2167 * _2167;
                    float _2175 = (_1638 - _2154) / _1754;
                    float _2178 = float(int(sign(_2175)));
                    float _2179 = abs(_2175);
                    float _2186 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _2179) * _2179)) * _2179)) * _2179);
                    float _2187 = _2186 * _2186;
                    float _2197 = _1751 / _1754;
                    float _2200 = float(int(sign(_2197)));
                    float _2201 = abs(_2197);
                    float _2208 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _2201) * _2201)) * _2201)) * _2201);
                    float _2209 = _2208 * _2208;
                    float _2217 = _1640 - (_1749 + (_1752 * 0.875));
                    float _2218 = _1799 - _2217;
                    bool _2222;
                    if (_1801)
                    {
                        _2222 = _2218 > 0.0;
                    }
                    else
                    {
                        _2222 = false;
                    }
                    float _2235;
                    if (_2222)
                    {
                        float _2229 = 1.0 - ((_2218 * _2218) / (in_var_COLOR4.x * in_var_COLOR4.x));
                        _2235 = _1796 + (in_var_COLOR3.x * (1.0 - sqrt(isnan(0.0) ? _2229 : (isnan(_2229) ? 0.0 : max(_2229, 0.0)))));
                    }
                    else
                    {
                        _2235 = _1796;
                    }
                    float _2236 = _2217 - _1820;
                    bool _2240;
                    if (_1822)
                    {
                        _2240 = _2236 > 0.0;
                    }
                    else
                    {
                        _2240 = false;
                    }
                    float _2253;
                    if (_2240)
                    {
                        float _2247 = 1.0 - ((_2236 * _2236) / (in_var_COLOR4.w * in_var_COLOR4.w));
                        _2253 = _2235 + (in_var_COLOR3.w * (1.0 - sqrt(isnan(0.0) ? _2247 : (isnan(_2247) ? 0.0 : max(_2247, 0.0)))));
                    }
                    else
                    {
                        _2253 = _2235;
                    }
                    float _2254 = _1841 - _2217;
                    bool _2258;
                    if (_1843)
                    {
                        _2258 = _2254 > 0.0;
                    }
                    else
                    {
                        _2258 = false;
                    }
                    float _2271;
                    if (_2258)
                    {
                        float _2265 = 1.0 - ((_2254 * _2254) / (in_var_COLOR4.y * in_var_COLOR4.y));
                        _2271 = _1795 - (in_var_COLOR3.y * (1.0 - sqrt(isnan(0.0) ? _2265 : (isnan(_2265) ? 0.0 : max(_2265, 0.0)))));
                    }
                    else
                    {
                        _2271 = _1795;
                    }
                    float _2272 = _2217 - _1862;
                    bool _2276;
                    if (_1864)
                    {
                        _2276 = _2272 > 0.0;
                    }
                    else
                    {
                        _2276 = false;
                    }
                    float _2289;
                    if (_2276)
                    {
                        float _2283 = 1.0 - ((_2272 * _2272) / (in_var_COLOR4.z * in_var_COLOR4.z));
                        _2289 = _2271 - (in_var_COLOR3.z * (1.0 - sqrt(isnan(0.0) ? _2283 : (isnan(_2283) ? 0.0 : max(_2283, 0.0)))));
                    }
                    else
                    {
                        _2289 = _2271;
                    }
                    float _2291 = (_1638 - _2253) / _1754;
                    float _2294 = float(int(sign(_2291)));
                    float _2295 = abs(_2291);
                    float _2302 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _2295) * _2295)) * _2295)) * _2295);
                    float _2303 = _2302 * _2302;
                    float _2310 = (_1638 - _2289) / _1754;
                    float _2313 = float(int(sign(_2310)));
                    float _2314 = abs(_2310);
                    float _2321 = 1.0 + ((0.2783930003643035888671875 + ((0.23038899898529052734375 + ((0.07810799777507781982421875 * _2314) * _2314)) * _2314)) * _2314);
                    float _2322 = _2321 * _2321;
                    _2332 = (((((0.5 + (0.5 * (_1886 - (_1886 / (_1895 * _1895))))) - (0.5 + (0.5 * (_1905 - (_1905 / (_1914 * _1914)))))) * (_1791 - (0.5 + (0.5 * (_1758 - (_1758 / (_1767 * _1767))))))) + (((0.5 + (0.5 * (_2022 - (_2022 / (_2031 * _2031))))) - (0.5 + (0.5 * (_2041 - (_2041 / (_2050 * _2050)))))) * (_1942 - _1791))) + (((0.5 + (0.5 * (_2159 - (_2159 / (_2168 * _2168))))) - (0.5 + (0.5 * (_2178 - (_2178 / (_2187 * _2187)))))) * (_2079 - _1942))) + (((0.5 + (0.5 * (_2294 - (_2294 / (_2303 * _2303))))) - (0.5 + (0.5 * (_2313 - (_2313 / (_2322 * _2322)))))) * ((0.5 + (0.5 * (_2200 - (_2200 / (_2209 * _2209))))) - _2079));
                    break;
                } while(false);
                _2950 = _2332;
            }
            float _2954;
            if (_1633)
            {
                _2954 = 1.0 - _2950;
            }
            else
            {
                _2954 = _2950;
            }
            bool _2964;
            if (!(in_var_COLOR5.z > 0.0))
            {
                _2964 = in_var_COLOR5.w > 0.0;
            }
            else
            {
                _2964 = true;
            }
            float _3605;
            if (_2964)
            {
                vec2 _2968 = in_var_TEXCOORD1 - in_var_COLOR5.xy;
                float _3590;
                do
                {
                    vec2 _2972 = in_var_COLOR5.zw * 0.5;
                    float _2973 = _2972.x;
                    float _2974 = -_2973;
                    float _2977 = _2974 + in_var_COLOR6.x;
                    float _2978 = _2972.y;
                    float _2979 = -_2978;
                    float _2982 = _2979 + in_var_COLOR7.x;
                    vec2 _2984 = _2968 - vec2(_2977, _2982);
                    bool _2991;
                    if ((in_var_COLOR6.x * in_var_COLOR7.x) > 0.0)
                    {
                        _2991 = _2968.x < _2977;
                    }
                    else
                    {
                        _2991 = false;
                    }
                    bool _2996;
                    if (_2991)
                    {
                        _2996 = _2968.y <= _2982;
                    }
                    else
                    {
                        _2996 = false;
                    }
                    if (_2996)
                    {
                        vec2 _2999 = vec2(in_var_COLOR6.x, in_var_COLOR7.x);
                        float _3127;
                        do
                        {
                            if (abs(in_var_COLOR6.x - in_var_COLOR7.x) < 0.100000001490116119384765625)
                            {
                                _3127 = length(_2984) - in_var_COLOR6.x;
                                break;
                            }
                            vec2 _3009 = abs(_2984);
                            vec2 _3017;
                            vec2 _3018;
                            if (_3009.x > _3009.y)
                            {
                                _3017 = _3009.yx;
                                _3018 = _2999.yx;
                            }
                            else
                            {
                                _3017 = _3009;
                                _3018 = _2999;
                            }
                            float _3023 = (_3018.y * _3018.y) - (_3018.x * _3018.x);
                            float _3026 = (_3018.x * _3017.x) / _3023;
                            float _3029 = (_3018.y * _3017.y) / _3023;
                            float _3030 = _3026 * _3026;
                            float _3031 = _3029 * _3029;
                            float _3033 = (_3030 + _3031) - 1.0;
                            float _3034 = _3033 * 0.3333333432674407958984375;
                            float _3036 = (_3034 * _3034) * _3034;
                            float _3037 = _3030 * _3031;
                            float _3039 = _3036 + (_3037 * 2.0);
                            float _3040 = _3036 + _3037;
                            float _3042 = _3026 + (_3026 * _3031);
                            float _3113;
                            if (_3040 < 0.0)
                            {
                                float _3087 = acos(_3039 / _3036) * 0.3333333432674407958984375;
                                float _3088 = cos(_3087);
                                float _3090 = sin(_3087) * 1.73205077648162841796875;
                                float _3091 = _3033 * (-0.3333333432674407958984375);
                                float _3096 = sqrt((_3091 * ((_3088 + _3090) + 2.0)) + _3030);
                                float _3101 = sqrt((_3091 * ((_3088 - _3090) + 2.0)) + _3030);
                                _3113 = (((_3101 + (float(int(sign(_3023))) * _3096)) + (abs(_3042) / (_3096 * _3101))) - _3026) * 0.5;
                            }
                            else
                            {
                                float _3050 = ((2.0 * _3026) * _3029) * sqrt(_3040);
                                float _3051 = _3039 + _3050;
                                float _3057 = float(int(sign(_3051))) * pow(abs(_3051), 0.3333333432674407958984375);
                                float _3058 = _3039 - _3050;
                                float _3064 = float(int(sign(_3058))) * pow(abs(_3058), 0.3333333432674407958984375);
                                float _3070 = (((-_3057) - _3064) - (_3033 * 1.33333337306976318359375)) + (2.0 * _3030);
                                float _3072 = (_3057 - _3064) * 1.73205077648162841796875;
                                float _3076 = sqrt((_3070 * _3070) + (_3072 * _3072));
                                _3113 = (((_3072 / sqrt(_3076 - _3070)) + ((2.0 * _3042) / _3076)) - _3026) * 0.5;
                            }
                            float _3118 = _3018.y * sqrt(1.0 - (_3113 * _3113));
                            _3127 = length(vec2(_3018.x * _3113, _3118) - _3017) * float(int(sign(_3017.y - _3118)));
                            break;
                        } while(false);
                        _3590 = _3127;
                        break;
                    }
                    float _3130 = _2973 - in_var_COLOR6.y;
                    float _3133 = _2979 + in_var_COLOR7.y;
                    vec2 _3135 = _2968 - vec2(_3130, _3133);
                    bool _3142;
                    if ((in_var_COLOR6.y * in_var_COLOR7.y) > 0.0)
                    {
                        _3142 = _2968.x >= _3130;
                    }
                    else
                    {
                        _3142 = false;
                    }
                    bool _3147;
                    if (_3142)
                    {
                        _3147 = _2968.y <= _3133;
                    }
                    else
                    {
                        _3147 = false;
                    }
                    if (_3147)
                    {
                        vec2 _3150 = vec2(in_var_COLOR6.y, in_var_COLOR7.y);
                        float _3278;
                        do
                        {
                            if (abs(in_var_COLOR6.y - in_var_COLOR7.y) < 0.100000001490116119384765625)
                            {
                                _3278 = length(_3135) - in_var_COLOR6.y;
                                break;
                            }
                            vec2 _3160 = abs(_3135);
                            vec2 _3168;
                            vec2 _3169;
                            if (_3160.x > _3160.y)
                            {
                                _3168 = _3160.yx;
                                _3169 = _3150.yx;
                            }
                            else
                            {
                                _3168 = _3160;
                                _3169 = _3150;
                            }
                            float _3174 = (_3169.y * _3169.y) - (_3169.x * _3169.x);
                            float _3177 = (_3169.x * _3168.x) / _3174;
                            float _3180 = (_3169.y * _3168.y) / _3174;
                            float _3181 = _3177 * _3177;
                            float _3182 = _3180 * _3180;
                            float _3184 = (_3181 + _3182) - 1.0;
                            float _3185 = _3184 * 0.3333333432674407958984375;
                            float _3187 = (_3185 * _3185) * _3185;
                            float _3188 = _3181 * _3182;
                            float _3190 = _3187 + (_3188 * 2.0);
                            float _3191 = _3187 + _3188;
                            float _3193 = _3177 + (_3177 * _3182);
                            float _3264;
                            if (_3191 < 0.0)
                            {
                                float _3238 = acos(_3190 / _3187) * 0.3333333432674407958984375;
                                float _3239 = cos(_3238);
                                float _3241 = sin(_3238) * 1.73205077648162841796875;
                                float _3242 = _3184 * (-0.3333333432674407958984375);
                                float _3247 = sqrt((_3242 * ((_3239 + _3241) + 2.0)) + _3181);
                                float _3252 = sqrt((_3242 * ((_3239 - _3241) + 2.0)) + _3181);
                                _3264 = (((_3252 + (float(int(sign(_3174))) * _3247)) + (abs(_3193) / (_3247 * _3252))) - _3177) * 0.5;
                            }
                            else
                            {
                                float _3201 = ((2.0 * _3177) * _3180) * sqrt(_3191);
                                float _3202 = _3190 + _3201;
                                float _3208 = float(int(sign(_3202))) * pow(abs(_3202), 0.3333333432674407958984375);
                                float _3209 = _3190 - _3201;
                                float _3215 = float(int(sign(_3209))) * pow(abs(_3209), 0.3333333432674407958984375);
                                float _3221 = (((-_3208) - _3215) - (_3184 * 1.33333337306976318359375)) + (2.0 * _3181);
                                float _3223 = (_3208 - _3215) * 1.73205077648162841796875;
                                float _3227 = sqrt((_3221 * _3221) + (_3223 * _3223));
                                _3264 = (((_3223 / sqrt(_3227 - _3221)) + ((2.0 * _3193) / _3227)) - _3177) * 0.5;
                            }
                            float _3269 = _3169.y * sqrt(1.0 - (_3264 * _3264));
                            _3278 = length(vec2(_3169.x * _3264, _3269) - _3168) * float(int(sign(_3168.y - _3269)));
                            break;
                        } while(false);
                        _3590 = _3278;
                        break;
                    }
                    float _3281 = _2973 - in_var_COLOR6.z;
                    float _3284 = _2978 - in_var_COLOR7.z;
                    vec2 _3286 = _2968 - vec2(_3281, _3284);
                    bool _3293;
                    if ((in_var_COLOR6.z * in_var_COLOR7.z) > 0.0)
                    {
                        _3293 = _2968.x >= _3281;
                    }
                    else
                    {
                        _3293 = false;
                    }
                    bool _3298;
                    if (_3293)
                    {
                        _3298 = _2968.y >= _3284;
                    }
                    else
                    {
                        _3298 = false;
                    }
                    if (_3298)
                    {
                        vec2 _3301 = vec2(in_var_COLOR6.z, in_var_COLOR7.z);
                        float _3429;
                        do
                        {
                            if (abs(in_var_COLOR6.z - in_var_COLOR7.z) < 0.100000001490116119384765625)
                            {
                                _3429 = length(_3286) - in_var_COLOR6.z;
                                break;
                            }
                            vec2 _3311 = abs(_3286);
                            vec2 _3319;
                            vec2 _3320;
                            if (_3311.x > _3311.y)
                            {
                                _3319 = _3311.yx;
                                _3320 = _3301.yx;
                            }
                            else
                            {
                                _3319 = _3311;
                                _3320 = _3301;
                            }
                            float _3325 = (_3320.y * _3320.y) - (_3320.x * _3320.x);
                            float _3328 = (_3320.x * _3319.x) / _3325;
                            float _3331 = (_3320.y * _3319.y) / _3325;
                            float _3332 = _3328 * _3328;
                            float _3333 = _3331 * _3331;
                            float _3335 = (_3332 + _3333) - 1.0;
                            float _3336 = _3335 * 0.3333333432674407958984375;
                            float _3338 = (_3336 * _3336) * _3336;
                            float _3339 = _3332 * _3333;
                            float _3341 = _3338 + (_3339 * 2.0);
                            float _3342 = _3338 + _3339;
                            float _3344 = _3328 + (_3328 * _3333);
                            float _3415;
                            if (_3342 < 0.0)
                            {
                                float _3389 = acos(_3341 / _3338) * 0.3333333432674407958984375;
                                float _3390 = cos(_3389);
                                float _3392 = sin(_3389) * 1.73205077648162841796875;
                                float _3393 = _3335 * (-0.3333333432674407958984375);
                                float _3398 = sqrt((_3393 * ((_3390 + _3392) + 2.0)) + _3332);
                                float _3403 = sqrt((_3393 * ((_3390 - _3392) + 2.0)) + _3332);
                                _3415 = (((_3403 + (float(int(sign(_3325))) * _3398)) + (abs(_3344) / (_3398 * _3403))) - _3328) * 0.5;
                            }
                            else
                            {
                                float _3352 = ((2.0 * _3328) * _3331) * sqrt(_3342);
                                float _3353 = _3341 + _3352;
                                float _3359 = float(int(sign(_3353))) * pow(abs(_3353), 0.3333333432674407958984375);
                                float _3360 = _3341 - _3352;
                                float _3366 = float(int(sign(_3360))) * pow(abs(_3360), 0.3333333432674407958984375);
                                float _3372 = (((-_3359) - _3366) - (_3335 * 1.33333337306976318359375)) + (2.0 * _3332);
                                float _3374 = (_3359 - _3366) * 1.73205077648162841796875;
                                float _3378 = sqrt((_3372 * _3372) + (_3374 * _3374));
                                _3415 = (((_3374 / sqrt(_3378 - _3372)) + ((2.0 * _3344) / _3378)) - _3328) * 0.5;
                            }
                            float _3420 = _3320.y * sqrt(1.0 - (_3415 * _3415));
                            _3429 = length(vec2(_3320.x * _3415, _3420) - _3319) * float(int(sign(_3319.y - _3420)));
                            break;
                        } while(false);
                        _3590 = _3429;
                        break;
                    }
                    float _3432 = _2974 + in_var_COLOR6.w;
                    float _3435 = _2978 - in_var_COLOR7.w;
                    vec2 _3437 = _2968 - vec2(_3432, _3435);
                    bool _3444;
                    if ((in_var_COLOR6.w * in_var_COLOR7.w) > 0.0)
                    {
                        _3444 = _2968.x < _3432;
                    }
                    else
                    {
                        _3444 = false;
                    }
                    bool _3449;
                    if (_3444)
                    {
                        _3449 = _2968.y > _3435;
                    }
                    else
                    {
                        _3449 = false;
                    }
                    if (_3449)
                    {
                        vec2 _3452 = vec2(in_var_COLOR6.w, in_var_COLOR7.w);
                        float _3580;
                        do
                        {
                            if (abs(in_var_COLOR6.w - in_var_COLOR7.w) < 0.100000001490116119384765625)
                            {
                                _3580 = length(_3437) - in_var_COLOR6.w;
                                break;
                            }
                            vec2 _3462 = abs(_3437);
                            vec2 _3470;
                            vec2 _3471;
                            if (_3462.x > _3462.y)
                            {
                                _3470 = _3462.yx;
                                _3471 = _3452.yx;
                            }
                            else
                            {
                                _3470 = _3462;
                                _3471 = _3452;
                            }
                            float _3476 = (_3471.y * _3471.y) - (_3471.x * _3471.x);
                            float _3479 = (_3471.x * _3470.x) / _3476;
                            float _3482 = (_3471.y * _3470.y) / _3476;
                            float _3483 = _3479 * _3479;
                            float _3484 = _3482 * _3482;
                            float _3486 = (_3483 + _3484) - 1.0;
                            float _3487 = _3486 * 0.3333333432674407958984375;
                            float _3489 = (_3487 * _3487) * _3487;
                            float _3490 = _3483 * _3484;
                            float _3492 = _3489 + (_3490 * 2.0);
                            float _3493 = _3489 + _3490;
                            float _3495 = _3479 + (_3479 * _3484);
                            float _3566;
                            if (_3493 < 0.0)
                            {
                                float _3540 = acos(_3492 / _3489) * 0.3333333432674407958984375;
                                float _3541 = cos(_3540);
                                float _3543 = sin(_3540) * 1.73205077648162841796875;
                                float _3544 = _3486 * (-0.3333333432674407958984375);
                                float _3549 = sqrt((_3544 * ((_3541 + _3543) + 2.0)) + _3483);
                                float _3554 = sqrt((_3544 * ((_3541 - _3543) + 2.0)) + _3483);
                                _3566 = (((_3554 + (float(int(sign(_3476))) * _3549)) + (abs(_3495) / (_3549 * _3554))) - _3479) * 0.5;
                            }
                            else
                            {
                                float _3503 = ((2.0 * _3479) * _3482) * sqrt(_3493);
                                float _3504 = _3492 + _3503;
                                float _3510 = float(int(sign(_3504))) * pow(abs(_3504), 0.3333333432674407958984375);
                                float _3511 = _3492 - _3503;
                                float _3517 = float(int(sign(_3511))) * pow(abs(_3511), 0.3333333432674407958984375);
                                float _3523 = (((-_3510) - _3517) - (_3486 * 1.33333337306976318359375)) + (2.0 * _3483);
                                float _3525 = (_3510 - _3517) * 1.73205077648162841796875;
                                float _3529 = sqrt((_3523 * _3523) + (_3525 * _3525));
                                _3566 = (((_3525 / sqrt(_3529 - _3523)) + ((2.0 * _3495) / _3529)) - _3479) * 0.5;
                            }
                            float _3571 = _3471.y * sqrt(1.0 - (_3566 * _3566));
                            _3580 = length(vec2(_3471.x * _3566, _3571) - _3470) * float(int(sign(_3470.y - _3571)));
                            break;
                        } while(false);
                        _3590 = _3580;
                        break;
                    }
                    vec2 _3582 = abs(_2968) - _2972;
                    float _3583 = _3582.x;
                    float _3584 = _3582.y;
                    float _3585 = isnan(_3584) ? _3583 : (isnan(_3583) ? _3584 : max(_3583, _3584));
                    bvec2 _6746 = isnan(_3582);
                    bvec2 _6747 = isnan(vec2(0.0));
                    vec2 _6748 = max(_3582, vec2(0.0));
                    vec2 _6749 = vec2(_6746.x ? vec2(0.0).x : _6748.x, _6746.y ? vec2(0.0).y : _6748.y);
                    _3590 = (isnan(0.0) ? _3585 : (isnan(_3585) ? 0.0 : min(_3585, 0.0))) + length(vec2(_6747.x ? _3582.x : _6749.x, _6747.y ? _3582.y : _6749.y));
                    break;
                } while(false);
                float _3603;
                if (_1633)
                {
                    _3603 = clamp(0.5 - (_3590 / fwidth(_3590)), 0.0, 1.0);
                }
                else
                {
                    float _3594 = -_3590;
                    _3603 = clamp(0.5 - (_3594 / fwidth(_3594)), 0.0, 1.0);
                }
                _3605 = _2954 * _3603;
            }
            else
            {
                _3605 = _2954;
            }
            _5772 = in_var_COLOR0 * _3605;
            break;
        }
        case 9u:
        {
            vec4 _1630;
            do
            {
                vec4 _961;
                do
                {
                    vec2 _751 = dFdx(in_var_TEXCOORD0);
                    vec2 _752 = dFdy(in_var_TEXCOORD0);
                    uint _756 = uint(in_var_COLOR1.z + 0.5);
                    if (_756 == 1u)
                    {
                        _961 = textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp((floor(in_var_TEXCOORD0 * in_var_COLOR2.xy) + vec2(0.5)) / in_var_COLOR2.xy, in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * in_var_COLOR0;
                        break;
                    }
                    if (_756 == 2u)
                    {
                        vec2 _779 = vec2(1.0) / in_var_COLOR2.xy;
                        vec2 _780 = in_var_TEXCOORD0 * in_var_COLOR2.xy;
                        vec2 _782 = floor(_780 - vec2(0.5));
                        vec2 _783 = _782 + vec2(0.5);
                        vec2 _784 = _780 - _783;
                        vec2 _785 = _784 * 0.5;
                        vec2 _789 = _784 * (vec2(-0.5) + (_784 * (vec2(1.0) - _785)));
                        vec2 _790 = _784 * _784;
                        vec2 _791 = _784 * 1.5;
                        vec2 _798 = _784 * (vec2(0.5) + (_784 * (vec2(2.0) - _791)));
                        vec2 _800 = _790 * (vec2(-0.5) + _785);
                        vec2 _801 = (vec2(1.0) + (_790 * (vec2(-2.5) + _791))) + _798;
                        vec2 _803 = (_782 + vec2(-0.5)) * _779;
                        vec2 _806 = (_783 + (_798 / _801)) * _779;
                        vec2 _808 = (_782 + vec2(2.5)) * _779;
                        float _811 = _806.x;
                        float _817 = _801.x;
                        float _819 = _817 * _789.y;
                        float _824 = _806.y;
                        float _830 = _801.y;
                        float _831 = _789.x * _830;
                        float _839 = _817 * _830;
                        float _850 = _800.x * _830;
                        float _861 = _817 * _800.y;
                        vec4 _870 = clamp((((((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_811, _803.y), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _819) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_803.x, _824), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _831)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_806, in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _839)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_808.x, _824), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _850)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_811, _808.y), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _861)) / vec4((((_819 + _831) + _839) + _850) + _861), vec4(0.0), vec4(1.0));
                        vec3 _871 = _870.xyz;
                        vec3 _873 = vec3(_870.w);
                        bvec3 _6751 = isnan(_871);
                        bvec3 _6752 = isnan(_873);
                        vec3 _6753 = min(_871, _873);
                        vec3 _6754 = vec3(_6751.x ? _873.x : _6753.x, _6751.y ? _873.y : _6753.y, _6751.z ? _873.z : _6753.z);
                        vec3 _874 = vec3(_6752.x ? _871.x : _6754.x, _6752.y ? _871.y : _6754.y, _6752.z ? _871.z : _6754.z);
                        _961 = vec4(_874.x, _874.y, _874.z, _870.w) * in_var_COLOR0;
                        break;
                    }
                    vec2 _955;
                    if (in_var_COLOR2.x > 0.0)
                    {
                        vec2 _889 = ceil(vec2(length(_751 * in_var_COLOR2.xy), length(_752 * in_var_COLOR2.xy)) - vec2(0.015625));
                        float _890 = _889.x;
                        float _891 = _889.y;
                        if ((isnan(_891) ? _890 : (isnan(_890) ? _891 : max(_890, _891))) > 2.0)
                        {
                            float _901;
                            if (_890 > 2.0)
                            {
                                _901 = isnan(8.0) ? _890 : (isnan(_890) ? 8.0 : min(_890, 8.0));
                            }
                            else
                            {
                                _901 = 1.0;
                            }
                            uint _902 = uint(_901);
                            float _908;
                            if (_891 > 2.0)
                            {
                                _908 = isnan(8.0) ? _891 : (isnan(_891) ? 8.0 : min(_891, 8.0));
                            }
                            else
                            {
                                _908 = 1.0;
                            }
                            uint _909 = uint(_908);
                            vec4 _913;
                            _913 = vec4(0.0);
                            vec4 _914;
                            SPIRV_CROSS_LOOP
                            for (uint _916 = 0u; _916 < _909; _913 = _914, _916++)
                            {
                                float _925 = ((float(_916) + 0.5) / float(_909)) - 0.5;
                                _914 = _913;
                                SPIRV_CROSS_LOOP
                                for (uint _929 = 0u; _929 < _902; )
                                {
                                    _914 += textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp((in_var_TEXCOORD0 + (_751 * (((float(_929) + 0.5) / float(_902)) - 0.5))) + (_752 * _925), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0);
                                    _929++;
                                    continue;
                                }
                            }
                            _961 = (_913 / vec4(float(_902 * _909))) * in_var_COLOR0;
                            break;
                        }
                        _955 = clamp(in_var_TEXCOORD0, in_var_COLOR3.xy, in_var_COLOR3.zw);
                    }
                    else
                    {
                        _955 = in_var_TEXCOORD0;
                    }
                    _961 = texture(SPIRV_Cross_CombinedTexture0Sampler0, _955) * in_var_COLOR0;
                    break;
                } while(false);
                vec4 _965 = texture(SPIRV_Cross_CombinedTexture1Sampler0, in_var_TEXCOORD1);
                float _967 = 1.0 - _961.w;
                float _968 = _965.w;
                float _969 = 1.0 - _968;
                float _970 = _961.w * _968;
                float _972 = _961.w + (_968 * _967);
                vec3 _974 = _961.xyz * _969;
                vec3 _975 = _965.xyz;
                vec3 _976 = _975 * _967;
                float _982;
                if (_961.w > 9.9999997473787516355514526367188e-06)
                {
                    _982 = 1.0 / _961.w;
                }
                else
                {
                    _982 = 0.0;
                }
                float _988;
                if (_968 > 9.9999997473787516355514526367188e-06)
                {
                    _988 = 1.0 / _968;
                }
                else
                {
                    _988 = 0.0;
                }
                vec3 _989 = _961.xyz * _982;
                vec3 _990 = _975 * _988;
                vec4 _1627;
                bool _1628;
                switch (uint(in_var_COLOR1.y + 0.5))
                {
                    case 0u:
                    {
                        _1627 = vec4(0.0);
                        _1628 = true;
                        break;
                    }
                    case 1u:
                    {
                        _1627 = _961;
                        _1628 = true;
                        break;
                    }
                    case 2u:
                    {
                        _1627 = _961 + (_965 * _967);
                        _1628 = true;
                        break;
                    }
                    case 3u:
                    {
                        _1627 = _961 * _968;
                        _1628 = true;
                        break;
                    }
                    case 4u:
                    {
                        _1627 = _961 * _969;
                        _1628 = true;
                        break;
                    }
                    case 5u:
                    {
                        _1627 = (_961 * _968) + (_965 * _967);
                        _1628 = true;
                        break;
                    }
                    case 6u:
                    {
                        _1627 = (_961 * _969) + _965;
                        _1628 = true;
                        break;
                    }
                    case 7u:
                    {
                        _1627 = _965 * _961.w;
                        _1628 = true;
                        break;
                    }
                    case 8u:
                    {
                        _1627 = _965 * _967;
                        _1628 = true;
                        break;
                    }
                    case 9u:
                    {
                        _1627 = (_961 * _969) + (_965 * _961.w);
                        _1628 = true;
                        break;
                    }
                    case 10u:
                    {
                        _1627 = clamp((_961 * _969) + (_965 * _967), vec4(0.0), vec4(1.0));
                        _1628 = true;
                        break;
                    }
                    case 12u:
                    {
                        _1627 = clamp(_961 + _965, vec4(0.0), vec4(1.0));
                        _1628 = true;
                        break;
                    }
                    case 11u:
                    {
                        vec3 _1598 = _961.xyz * _968;
                        vec3 _1599 = _975 * _961.w;
                        bvec3 _6771 = isnan(_1598);
                        bvec3 _6772 = isnan(_1599);
                        vec3 _6773 = min(_1598, _1599);
                        vec3 _6774 = vec3(_6771.x ? _1599.x : _6773.x, _6771.y ? _1599.y : _6773.y, _6771.z ? _1599.z : _6773.z);
                        _1627 = vec4((vec3(_6772.x ? _1598.x : _6774.x, _6772.y ? _1598.y : _6774.y, _6772.z ? _1598.z : _6774.z) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 17u:
                    {
                        vec3 _1589 = _961.xyz * _968;
                        vec3 _1590 = _975 * _961.w;
                        bvec3 _6776 = isnan(_1589);
                        bvec3 _6777 = isnan(_1590);
                        vec3 _6778 = max(_1589, _1590);
                        vec3 _6779 = vec3(_6776.x ? _1590.x : _6778.x, _6776.y ? _1590.y : _6778.y, _6776.z ? _1590.z : _6778.z);
                        _1627 = vec4((vec3(_6777.x ? _1589.x : _6779.x, _6777.y ? _1589.y : _6779.y, _6777.z ? _1589.z : _6779.z) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 13u:
                    {
                        _1627 = vec4((abs((_975 * _961.w) - (_961.xyz * _968)) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 14u:
                    {
                        _1627 = vec4(((_961.xyz * _975) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 15u:
                    {
                        _1627 = vec4(((((_975 * _961.w) + (_961.xyz * _968)) - (_961.xyz * _975)) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 22u:
                    {
                        _1627 = vec4(((((_975 * _961.w) + (_961.xyz * _968)) - ((_961.xyz * 2.0) * _975)) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 16u:
                    {
                        vec3 _195 = _989;
                        vec3 _196 = _990;
                        vec3 _191;
                        for (uint _1514 = 0u; _1514 < 3u; _1514++)
                        {
                            float _1539;
                            if (_196[_1514] < 0.5)
                            {
                                _1539 = (2.0 * _196[_1514]) * _195[_1514];
                            }
                            else
                            {
                                _1539 = 1.0 - ((2.0 * (1.0 - _196[_1514])) * (1.0 - _195[_1514]));
                            }
                            _191[_1514] = _1539;
                        }
                        _1627 = vec4(((_191 * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 18u:
                    {
                        vec3 _197 = _989;
                        vec3 _198 = _990;
                        vec3 _192;
                        for (uint _1479 = 0u; _1479 < 3u; _1479++)
                        {
                            float _1503;
                            if (_198[_1479] == 0.0)
                            {
                                _1503 = 0.0;
                            }
                            else
                            {
                                float _1502;
                                if (_197[_1479] == 1.0)
                                {
                                    _1502 = 1.0;
                                }
                                else
                                {
                                    float _1500 = _198[_1479] / (1.0 - _197[_1479]);
                                    _1502 = isnan(1.0) ? _1500 : (isnan(_1500) ? 1.0 : min(_1500, 1.0));
                                }
                                _1503 = _1502;
                            }
                            _192[_1479] = _1503;
                        }
                        _1627 = vec4(((_192 * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 19u:
                    {
                        vec3 _199 = _989;
                        vec3 _200 = _990;
                        vec3 _193;
                        for (uint _1443 = 0u; _1443 < 3u; _1443++)
                        {
                            float _1468;
                            if (_200[_1443] == 1.0)
                            {
                                _1468 = 1.0;
                            }
                            else
                            {
                                float _1467;
                                if (_199[_1443] == 0.0)
                                {
                                    _1467 = 0.0;
                                }
                                else
                                {
                                    float _1465 = 1.0 - ((1.0 - _200[_1443]) / _199[_1443]);
                                    _1467 = isnan(0.0) ? _1465 : (isnan(_1465) ? 0.0 : max(_1465, 0.0));
                                }
                                _1468 = _1467;
                            }
                            _193[_1443] = _1468;
                        }
                        _1627 = vec4(((_193 * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 20u:
                    {
                        vec3 _201 = _990;
                        vec3 _202 = _989;
                        vec3 _194;
                        for (uint _1407 = 0u; _1407 < 3u; _1407++)
                        {
                            float _1432;
                            if (_202[_1407] < 0.5)
                            {
                                _1432 = (2.0 * _202[_1407]) * _201[_1407];
                            }
                            else
                            {
                                _1432 = 1.0 - ((2.0 * (1.0 - _202[_1407])) * (1.0 - _201[_1407]));
                            }
                            _194[_1407] = _1432;
                        }
                        _1627 = vec4(((_194 * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 21u:
                    {
                        float _1311 = _989.x;
                        float _1312 = _990.x;
                        float _1323;
                        if (_1312 <= 0.25)
                        {
                            _1323 = ((((16.0 * _1312) - 12.0) * _1312) + 4.0) * _1312;
                        }
                        else
                        {
                            _1323 = sqrt(_1312);
                        }
                        float _1339;
                        if (_1311 <= 0.5)
                        {
                            _1339 = _1312 - (((1.0 - (2.0 * _1311)) * _1312) * (1.0 - _1312));
                        }
                        else
                        {
                            _1339 = _1312 + (((2.0 * _1311) - 1.0) * (_1323 - _1312));
                        }
                        float _1340 = _989.y;
                        float _1341 = _990.y;
                        float _1352;
                        if (_1341 <= 0.25)
                        {
                            _1352 = ((((16.0 * _1341) - 12.0) * _1341) + 4.0) * _1341;
                        }
                        else
                        {
                            _1352 = sqrt(_1341);
                        }
                        float _1368;
                        if (_1340 <= 0.5)
                        {
                            _1368 = _1341 - (((1.0 - (2.0 * _1340)) * _1341) * (1.0 - _1341));
                        }
                        else
                        {
                            _1368 = _1341 + (((2.0 * _1340) - 1.0) * (_1352 - _1341));
                        }
                        float _1369 = _989.z;
                        float _1370 = _990.z;
                        float _1381;
                        if (_1370 <= 0.25)
                        {
                            _1381 = ((((16.0 * _1370) - 12.0) * _1370) + 4.0) * _1370;
                        }
                        else
                        {
                            _1381 = sqrt(_1370);
                        }
                        float _1397;
                        if (_1369 <= 0.5)
                        {
                            _1397 = _1370 - (((1.0 - (2.0 * _1369)) * _1370) * (1.0 - _1370));
                        }
                        else
                        {
                            _1397 = _1370 + (((2.0 * _1369) - 1.0) * (_1381 - _1370));
                        }
                        _1627 = vec4(((vec3(_1339, _1368, _1397) * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 23u:
                    {
                        float _1228 = _990.x;
                        float _1229 = _990.y;
                        float _1230 = _990.z;
                        float _1231 = isnan(_1230) ? _1229 : (isnan(_1229) ? _1230 : max(_1229, _1230));
                        float _1233 = isnan(_1230) ? _1229 : (isnan(_1229) ? _1230 : min(_1229, _1230));
                        float _1236 = _989.x;
                        float _1237 = _989.y;
                        float _1238 = _989.z;
                        float _1239 = isnan(_1238) ? _1237 : (isnan(_1237) ? _1238 : min(_1237, _1238));
                        float _1240 = isnan(_1239) ? _1236 : (isnan(_1236) ? _1239 : min(_1236, _1239));
                        float _1241 = isnan(_1238) ? _1237 : (isnan(_1237) ? _1238 : max(_1237, _1238));
                        float _1243 = (isnan(_1241) ? _1236 : (isnan(_1236) ? _1241 : max(_1236, _1241))) - _1240;
                        vec3 _1252;
                        if (_1243 > 0.0)
                        {
                            _1252 = (_989 - vec3(_1240)) * (((isnan(_1231) ? _1228 : (isnan(_1228) ? _1231 : max(_1228, _1231))) - (isnan(_1233) ? _1228 : (isnan(_1228) ? _1233 : min(_1228, _1233)))) / _1243);
                        }
                        else
                        {
                            _1252 = vec3(0.0);
                        }
                        vec3 _1268 = _1252 + vec3((((0.300000011920928955078125 * _1228) + (0.589999973773956298828125 * _1229)) + (0.10999999940395355224609375 * _1230)) - (((0.300000011920928955078125 * _1252.x) + (0.589999973773956298828125 * _1252.y)) + (0.10999999940395355224609375 * _1252.z)));
                        float _1269 = _1268.x;
                        float _1271 = _1268.y;
                        float _1274 = _1268.z;
                        float _1276 = ((0.300000011920928955078125 * _1269) + (0.589999973773956298828125 * _1271)) + (0.10999999940395355224609375 * _1274);
                        float _1277 = isnan(_1274) ? _1271 : (isnan(_1271) ? _1274 : min(_1271, _1274));
                        float _1278 = isnan(_1277) ? _1269 : (isnan(_1269) ? _1277 : min(_1269, _1277));
                        float _1279 = isnan(_1274) ? _1271 : (isnan(_1271) ? _1274 : max(_1271, _1274));
                        float _1280 = isnan(_1279) ? _1269 : (isnan(_1269) ? _1279 : max(_1269, _1279));
                        vec3 _1291;
                        if (_1278 < 0.0)
                        {
                            vec3 _1284 = vec3(_1276);
                            _1291 = _1284 + (((_1268 - _1284) * _1276) / vec3(_1276 - _1278));
                        }
                        else
                        {
                            _1291 = _1268;
                        }
                        vec3 _1303;
                        if (_1280 > 1.0)
                        {
                            vec3 _1295 = vec3(_1276);
                            _1303 = _1295 + (((_1291 - _1295) * (1.0 - _1276)) / vec3(_1280 - _1276));
                        }
                        else
                        {
                            _1303 = _1291;
                        }
                        _1627 = vec4(((_1303 * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 24u:
                    {
                        float _1145 = _989.x;
                        float _1146 = _989.y;
                        float _1147 = _989.z;
                        float _1148 = isnan(_1147) ? _1146 : (isnan(_1146) ? _1147 : max(_1146, _1147));
                        float _1150 = isnan(_1147) ? _1146 : (isnan(_1146) ? _1147 : min(_1146, _1147));
                        float _1153 = _990.x;
                        float _1154 = _990.y;
                        float _1155 = _990.z;
                        float _1156 = isnan(_1155) ? _1154 : (isnan(_1154) ? _1155 : min(_1154, _1155));
                        float _1157 = isnan(_1156) ? _1153 : (isnan(_1153) ? _1156 : min(_1153, _1156));
                        float _1158 = isnan(_1155) ? _1154 : (isnan(_1154) ? _1155 : max(_1154, _1155));
                        float _1160 = (isnan(_1158) ? _1153 : (isnan(_1153) ? _1158 : max(_1153, _1158))) - _1157;
                        vec3 _1169;
                        if (_1160 > 0.0)
                        {
                            _1169 = (_990 - vec3(_1157)) * (((isnan(_1148) ? _1145 : (isnan(_1145) ? _1148 : max(_1145, _1148))) - (isnan(_1150) ? _1145 : (isnan(_1145) ? _1150 : min(_1145, _1150)))) / _1160);
                        }
                        else
                        {
                            _1169 = vec3(0.0);
                        }
                        vec3 _1185 = _1169 + vec3((((0.300000011920928955078125 * _1153) + (0.589999973773956298828125 * _1154)) + (0.10999999940395355224609375 * _1155)) - (((0.300000011920928955078125 * _1169.x) + (0.589999973773956298828125 * _1169.y)) + (0.10999999940395355224609375 * _1169.z)));
                        float _1186 = _1185.x;
                        float _1188 = _1185.y;
                        float _1191 = _1185.z;
                        float _1193 = ((0.300000011920928955078125 * _1186) + (0.589999973773956298828125 * _1188)) + (0.10999999940395355224609375 * _1191);
                        float _1194 = isnan(_1191) ? _1188 : (isnan(_1188) ? _1191 : min(_1188, _1191));
                        float _1195 = isnan(_1194) ? _1186 : (isnan(_1186) ? _1194 : min(_1186, _1194));
                        float _1196 = isnan(_1191) ? _1188 : (isnan(_1188) ? _1191 : max(_1188, _1191));
                        float _1197 = isnan(_1196) ? _1186 : (isnan(_1186) ? _1196 : max(_1186, _1196));
                        vec3 _1208;
                        if (_1195 < 0.0)
                        {
                            vec3 _1201 = vec3(_1193);
                            _1208 = _1201 + (((_1185 - _1201) * _1193) / vec3(_1193 - _1195));
                        }
                        else
                        {
                            _1208 = _1185;
                        }
                        vec3 _1220;
                        if (_1197 > 1.0)
                        {
                            vec3 _1212 = vec3(_1193);
                            _1220 = _1212 + (((_1208 - _1212) * (1.0 - _1193)) / vec3(_1197 - _1193));
                        }
                        else
                        {
                            _1220 = _1208;
                        }
                        _1627 = vec4(((_1220 * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 25u:
                    {
                        vec3 _1102 = _989 + vec3((((0.300000011920928955078125 * _990.x) + (0.589999973773956298828125 * _990.y)) + (0.10999999940395355224609375 * _990.z)) - (((0.300000011920928955078125 * _989.x) + (0.589999973773956298828125 * _989.y)) + (0.10999999940395355224609375 * _989.z)));
                        float _1103 = _1102.x;
                        float _1105 = _1102.y;
                        float _1108 = _1102.z;
                        float _1110 = ((0.300000011920928955078125 * _1103) + (0.589999973773956298828125 * _1105)) + (0.10999999940395355224609375 * _1108);
                        float _1111 = isnan(_1108) ? _1105 : (isnan(_1105) ? _1108 : min(_1105, _1108));
                        float _1112 = isnan(_1111) ? _1103 : (isnan(_1103) ? _1111 : min(_1103, _1111));
                        float _1113 = isnan(_1108) ? _1105 : (isnan(_1105) ? _1108 : max(_1105, _1108));
                        float _1114 = isnan(_1113) ? _1103 : (isnan(_1103) ? _1113 : max(_1103, _1113));
                        vec3 _1125;
                        if (_1112 < 0.0)
                        {
                            vec3 _1118 = vec3(_1110);
                            _1125 = _1118 + (((_1102 - _1118) * _1110) / vec3(_1110 - _1112));
                        }
                        else
                        {
                            _1125 = _1102;
                        }
                        vec3 _1137;
                        if (_1114 > 1.0)
                        {
                            vec3 _1129 = vec3(_1110);
                            _1137 = _1129 + (((_1125 - _1129) * (1.0 - _1110)) / vec3(_1114 - _1110));
                        }
                        else
                        {
                            _1137 = _1125;
                        }
                        _1627 = vec4(((_1137 * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    case 26u:
                    {
                        vec3 _1041 = _990 + vec3((((0.300000011920928955078125 * _989.x) + (0.589999973773956298828125 * _989.y)) + (0.10999999940395355224609375 * _989.z)) - (((0.300000011920928955078125 * _990.x) + (0.589999973773956298828125 * _990.y)) + (0.10999999940395355224609375 * _990.z)));
                        float _1042 = _1041.x;
                        float _1044 = _1041.y;
                        float _1047 = _1041.z;
                        float _1049 = ((0.300000011920928955078125 * _1042) + (0.589999973773956298828125 * _1044)) + (0.10999999940395355224609375 * _1047);
                        float _1050 = isnan(_1047) ? _1044 : (isnan(_1044) ? _1047 : min(_1044, _1047));
                        float _1051 = isnan(_1050) ? _1042 : (isnan(_1042) ? _1050 : min(_1042, _1050));
                        float _1052 = isnan(_1047) ? _1044 : (isnan(_1044) ? _1047 : max(_1044, _1047));
                        float _1053 = isnan(_1052) ? _1042 : (isnan(_1042) ? _1052 : max(_1042, _1052));
                        vec3 _1064;
                        if (_1051 < 0.0)
                        {
                            vec3 _1057 = vec3(_1049);
                            _1064 = _1057 + (((_1041 - _1057) * _1049) / vec3(_1049 - _1051));
                        }
                        else
                        {
                            _1064 = _1041;
                        }
                        vec3 _1076;
                        if (_1053 > 1.0)
                        {
                            vec3 _1068 = vec3(_1049);
                            _1076 = _1068 + (((_1064 - _1068) * (1.0 - _1049)) / vec3(_1053 - _1049));
                        }
                        else
                        {
                            _1076 = _1064;
                        }
                        _1627 = vec4(((_1076 * _970) + _974) + _976, _972);
                        _1628 = true;
                        break;
                    }
                    default:
                    {
                        _1627 = _170;
                        _1628 = false;
                        break;
                    }
                }
                if (_1628)
                {
                    _1630 = _1627;
                    break;
                }
                _1630 = _961;
                break;
            } while(false);
            _5772 = _1630;
            break;
        }
        case 10u:
        {
            vec4 _733;
            do
            {
                vec2 _523 = dFdx(in_var_TEXCOORD0);
                vec2 _524 = dFdy(in_var_TEXCOORD0);
                uint _528 = uint(in_var_COLOR1.z + 0.5);
                if (_528 == 1u)
                {
                    _733 = textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp((floor(in_var_TEXCOORD0 * in_var_COLOR2.xy) + vec2(0.5)) / in_var_COLOR2.xy, in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * in_var_COLOR0;
                    break;
                }
                if (_528 == 2u)
                {
                    vec2 _551 = vec2(1.0) / in_var_COLOR2.xy;
                    vec2 _552 = in_var_TEXCOORD0 * in_var_COLOR2.xy;
                    vec2 _554 = floor(_552 - vec2(0.5));
                    vec2 _555 = _554 + vec2(0.5);
                    vec2 _556 = _552 - _555;
                    vec2 _557 = _556 * 0.5;
                    vec2 _561 = _556 * (vec2(-0.5) + (_556 * (vec2(1.0) - _557)));
                    vec2 _562 = _556 * _556;
                    vec2 _563 = _556 * 1.5;
                    vec2 _570 = _556 * (vec2(0.5) + (_556 * (vec2(2.0) - _563)));
                    vec2 _572 = _562 * (vec2(-0.5) + _557);
                    vec2 _573 = (vec2(1.0) + (_562 * (vec2(-2.5) + _563))) + _570;
                    vec2 _575 = (_554 + vec2(-0.5)) * _551;
                    vec2 _578 = (_555 + (_570 / _573)) * _551;
                    vec2 _580 = (_554 + vec2(2.5)) * _551;
                    float _583 = _578.x;
                    float _589 = _573.x;
                    float _591 = _589 * _561.y;
                    float _596 = _578.y;
                    float _602 = _573.y;
                    float _603 = _561.x * _602;
                    float _611 = _589 * _602;
                    float _622 = _572.x * _602;
                    float _633 = _589 * _572.y;
                    vec4 _642 = clamp((((((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_583, _575.y), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _591) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_575.x, _596), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _603)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_578, in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _611)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_580.x, _596), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _622)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_583, _580.y), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0) * _633)) / vec4((((_591 + _603) + _611) + _622) + _633), vec4(0.0), vec4(1.0));
                    vec3 _643 = _642.xyz;
                    vec3 _645 = vec3(_642.w);
                    bvec3 _6951 = isnan(_643);
                    bvec3 _6952 = isnan(_645);
                    vec3 _6953 = min(_643, _645);
                    vec3 _6954 = vec3(_6951.x ? _645.x : _6953.x, _6951.y ? _645.y : _6953.y, _6951.z ? _645.z : _6953.z);
                    vec3 _646 = vec3(_6952.x ? _643.x : _6954.x, _6952.y ? _643.y : _6954.y, _6952.z ? _643.z : _6954.z);
                    _733 = vec4(_646.x, _646.y, _646.z, _642.w) * in_var_COLOR0;
                    break;
                }
                vec2 _727;
                if (in_var_COLOR2.x > 0.0)
                {
                    vec2 _661 = ceil(vec2(length(_523 * in_var_COLOR2.xy), length(_524 * in_var_COLOR2.xy)) - vec2(0.015625));
                    float _662 = _661.x;
                    float _663 = _661.y;
                    if ((isnan(_663) ? _662 : (isnan(_662) ? _663 : max(_662, _663))) > 2.0)
                    {
                        float _673;
                        if (_662 > 2.0)
                        {
                            _673 = isnan(8.0) ? _662 : (isnan(_662) ? 8.0 : min(_662, 8.0));
                        }
                        else
                        {
                            _673 = 1.0;
                        }
                        uint _674 = uint(_673);
                        float _680;
                        if (_663 > 2.0)
                        {
                            _680 = isnan(8.0) ? _663 : (isnan(_663) ? 8.0 : min(_663, 8.0));
                        }
                        else
                        {
                            _680 = 1.0;
                        }
                        uint _681 = uint(_680);
                        vec4 _685;
                        _685 = vec4(0.0);
                        vec4 _686;
                        SPIRV_CROSS_LOOP
                        for (uint _688 = 0u; _688 < _681; _685 = _686, _688++)
                        {
                            float _697 = ((float(_688) + 0.5) / float(_681)) - 0.5;
                            _686 = _685;
                            SPIRV_CROSS_LOOP
                            for (uint _701 = 0u; _701 < _674; )
                            {
                                _686 += textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp((in_var_TEXCOORD0 + (_523 * (((float(_701) + 0.5) / float(_674)) - 0.5))) + (_524 * _697), in_var_COLOR3.xy, in_var_COLOR3.zw), 0.0);
                                _701++;
                                continue;
                            }
                        }
                        _733 = (_685 / vec4(float(_674 * _681))) * in_var_COLOR0;
                        break;
                    }
                    _727 = clamp(in_var_TEXCOORD0, in_var_COLOR3.xy, in_var_COLOR3.zw);
                }
                else
                {
                    _727 = in_var_TEXCOORD0;
                }
                _733 = texture(SPIRV_Cross_CombinedTexture0Sampler0, _727) * in_var_COLOR0;
                break;
            } while(false);
            vec4 _737 = texture(SPIRV_Cross_CombinedTexture1Sampler0, in_var_TEXCOORD1);
            float _738 = _737.w;
            _5772 = vec4(_733.xyz * _738, _733.w * _738);
            break;
        }
        case 11u:
        {
            vec4 _370 = texture(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0);
            float _371 = _370.w;
            float _378 = (_371 * (1.0 + in_var_COLOR1.w)) / (1.0 + (in_var_COLOR1.w * _371));
            float _511;
            if (in_var_COLOR1.z > 0.5)
            {
                _511 = texture(SPIRV_Cross_CombinedTexture1Sampler0, ((vec2(_378, in_var_COLOR1.y) * 255.0) + vec2(0.5)) * vec2(0.00390625)).w;
            }
            else
            {
                float _501;
                do
                {
                    if (_378 < 0.866666972637176513671875)
                    {
                        float _438 = _378 * _378;
                        float _439 = _438 * _378;
                        float _440 = _439 * _378;
                        float _441 = in_var_COLOR1.y * in_var_COLOR1.y;
                        float _442 = _441 * in_var_COLOR1.y;
                        float _443 = _442 * in_var_COLOR1.y;
                        float _500 = clamp(_378 + ((_378 * (1.0 - _378)) * (((((((((((((((((((((-0.529514312744140625) + (0.672933638095855712890625 * in_var_COLOR1.y)) - (0.997008144855499267578125 * _378)) - (6.97618961334228515625 * _441)) - ((1.241634368896484375 * _378) * in_var_COLOR1.y)) + (8.015369415283203125 * _438)) + (52.680553436279296875 * _442)) - ((23.9237995147705078125 * _378) * _441)) + ((26.8822956085205078125 * _438) * in_var_COLOR1.y)) - (31.4318714141845703125 * _439)) - (72.309783935546875 * _443)) + ((7.179834842681884765625 * _378) * _442)) + ((22.1490955352783203125 * _438) * _441)) - ((44.219791412353515625 * _439) * in_var_COLOR1.y)) + (45.147449493408203125 * _440)) + (29.235294342041015625 * pow(in_var_COLOR1.y, 5.0))) + ((3.7994887828826904296875 * _378) * _443)) - ((5.774257659912109375 * _438) * _442)) - ((12.09290027618408203125 * _439) * _441)) + ((27.816440582275390625 * _440) * in_var_COLOR1.y)) - (23.56078338623046875 * pow(_378, 5.0)))), 0.0, 1.0);
                        _501 = _500;
                        break;
                    }
                    else
                    {
                        float _393 = _378 * _378;
                        float _394 = _393 * _378;
                        float _396 = in_var_COLOR1.y * in_var_COLOR1.y;
                        float _397 = _396 * in_var_COLOR1.y;
                        _501 = clamp(_378 + ((_378 * (1.0 - _378)) * ((((((((((((((359.744049072265625 - (192.8896636962890625 * in_var_COLOR1.y)) - (856.576904296875 * _378)) - (309.42547607421875 * _396)) + ((1099.493896484375 * _378) * in_var_COLOR1.y)) + (75.8802642822265625 * _393)) - (82.2700958251953125 * _397)) + ((837.44329833984375 * _378) * _396)) - ((1796.80322265625 * _393) * in_var_COLOR1.y)) + (1033.9127197265625 * _394)) - (2.5168631076812744140625 * (_397 * in_var_COLOR1.y))) + ((98.20291900634765625 * _378) * _397)) - ((559.15911865234375 * _393) * _396)) + ((914.3739013671875 * _394) * in_var_COLOR1.y)) - (619.1995849609375 * (_394 * _378)))), 0.0, 1.0);
                        break;
                    }
                    break; // unreachable workaround
                } while(false);
                _511 = _501;
            }
            float _514 = _511 * in_var_COLOR0.w;
            _5772 = vec4(in_var_COLOR0.xyz * _514, _514);
            break;
        }
        case 12u:
        {
            vec4 _304 = texture(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0);
            vec4 _309 = texture(SPIRV_Cross_CombinedTexture1Sampler0, in_var_TEXCOORD0);
            vec4 _314 = texture(SPIRV_Cross_CombinedTexture1Sampler0, in_var_TEXCOORD0);
            float _317 = 1.16437995433807373046875 * (_304.w - 0.0625);
            float _318 = _309.x - 0.5;
            float _319 = _314.y - 0.5;
            uint _323 = uint(in_var_COLOR1.y + 0.5);
            vec3 _360;
            if (_323 == 0u)
            {
                _360 = vec3(_317 + (1.5960299968719482421875 * _319), (_317 - (0.39175999164581298828125 * _318)) - (0.812969982624053955078125 * _319), _317 + (2.01723003387451171875 * _318));
            }
            else
            {
                vec3 _350;
                if (_323 == 2u)
                {
                    _350 = vec3(_317 + (1.67867004871368408203125 * _319), (_317 - (0.18732999265193939208984375 * _318)) - (0.650420010089874267578125 * _319), _317 + (2.141769886016845703125 * _318));
                }
                else
                {
                    _350 = vec3(_317 + (1.79273998737335205078125 * _319), (_317 - (0.21324999630451202392578125 * _318)) - (0.53290998935699462890625 * _319), _317 + (2.112400054931640625 * _318));
                }
                _360 = _350;
            }
            _5772 = vec4(clamp(_360, vec3(0.0), vec3(1.0)), 1.0) * in_var_COLOR0;
            break;
        }
        case 13u:
        {
            vec4 _232 = texture(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0);
            vec4 _237 = texture(SPIRV_Cross_CombinedTexture1Sampler0, in_var_TEXCOORD0);
            vec4 _242 = texture(SPIRV_Cross_CombinedTexture1Sampler0, in_var_TEXCOORD0);
            vec4 _247 = texture(SPIRV_Cross_CombinedTexture2Sampler0, in_var_TEXCOORD0);
            float _248 = _247.w;
            float _250 = 1.16437995433807373046875 * (_232.w - 0.0625);
            float _251 = _237.x - 0.5;
            float _252 = _242.y - 0.5;
            uint _256 = uint(in_var_COLOR1.y + 0.5);
            vec3 _293;
            if (_256 == 0u)
            {
                _293 = vec3(_250 + (1.5960299968719482421875 * _252), (_250 - (0.39175999164581298828125 * _251)) - (0.812969982624053955078125 * _252), _250 + (2.01723003387451171875 * _251));
            }
            else
            {
                vec3 _283;
                if (_256 == 2u)
                {
                    _283 = vec3(_250 + (1.67867004871368408203125 * _252), (_250 - (0.18732999265193939208984375 * _251)) - (0.650420010089874267578125 * _252), _250 + (2.141769886016845703125 * _251));
                }
                else
                {
                    _283 = vec3(_250 + (1.79273998737335205078125 * _252), (_250 - (0.21324999630451202392578125 * _251)) - (0.53290998935699462890625 * _252), _250 + (2.112400054931640625 * _251));
                }
                _293 = _283;
            }
            _5772 = vec4(clamp(_293, vec3(0.0), vec3(1.0)) * _248, _248) * in_var_COLOR0;
            break;
        }
        default:
        {
            _5772 = in_var_COLOR0;
            break;
        }
    }
    vec4 _5806;
    SPIRV_CROSS_BRANCH
    if ((in_var_COLOR1.x - float(_216)) > 0.125)
    {
        bvec4 _5779 = bvec4(_216 == 1u);
        vec4 _5780 = vec4(_5779.x ? in_var_COLOR4.x : vec4(0.5).x, _5779.y ? in_var_COLOR4.y : vec4(0.5).y, _5779.z ? in_var_COLOR4.z : vec4(0.5).z, _5779.w ? in_var_COLOR4.w : vec4(0.5).w);
        vec2 _5783 = dFdx(in_var_TEXCOORD0);
        vec2 _5784 = dFdy(in_var_TEXCOORD0);
        vec2 _5789 = (_5783 * _5783) + (_5784 * _5784);
        bvec2 _6971 = isnan(_5789);
        bvec2 _6972 = isnan(vec2(9.9999996826552253889678874634872e-21));
        vec2 _6973 = max(_5789, vec2(9.9999996826552253889678874634872e-21));
        vec2 _6974 = vec2(_6971.x ? vec2(9.9999996826552253889678874634872e-21).x : _6973.x, _6971.y ? vec2(9.9999996826552253889678874634872e-21).y : _6973.y);
        vec2 _5791 = inversesqrt(vec2(_6972.x ? _5789.x : _6974.x, _6972.y ? _5789.y : _6974.y));
        vec2 _5792 = (in_var_TEXCOORD0 - _5780.xy) * _5791;
        vec2 _5794 = ((_5780.zw * 2.0) * 0.5) * _5791;
        vec2 _5795 = _5792 + vec2(0.5);
        bvec2 _6976 = isnan(_5795);
        bvec2 _6977 = isnan(_5794);
        vec2 _6978 = min(_5795, _5794);
        vec2 _6979 = vec2(_6976.x ? _5794.x : _6978.x, _6976.y ? _5794.y : _6978.y);
        vec2 _5797 = _5792 - vec2(0.5);
        vec2 _5798 = -_5794;
        bvec2 _6981 = isnan(_5797);
        bvec2 _6982 = isnan(_5798);
        vec2 _6983 = max(_5797, _5798);
        vec2 _6984 = vec2(_6981.x ? _5798.x : _6983.x, _6981.y ? _5798.y : _6983.y);
        vec2 _5801 = clamp(vec2(_6977.x ? _5795.x : _6979.x, _6977.y ? _5795.y : _6979.y) - vec2(_6982.x ? _5797.x : _6984.x, _6982.y ? _5797.y : _6984.y), vec2(0.0), vec2(1.0));
        _5806 = _5772 * (_5801.x * _5801.y);
    }
    else
    {
        _5806 = _5772;
    }
    vec4 _5808;
    _5808 = _5806;
    vec4 _5809;
    for (uint _5811 = 0u; _5811 < uint(Uniforms.ClipData.x); _5808 = _5809, _5811++)
    {
        vec2 _5828 = vec4(_188, _188, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[2].x, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[3].x).zw;
        vec4 _5833 = vec4(spvWorkaroundRowMajor(Uniforms.Clip[_5811])[0].y, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[1].y, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[2].y, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[3].y);
        vec4 _5835 = floor(_5833 * vec4(1.52587890625e-05));
        vec4 _5838 = floor(_5833 - (_5835 * 65536.0));
        bool _5840 = spvWorkaroundRowMajor(Uniforms.Clip[_5811])[2].w != 0.0;
        vec2 _5861 = (((vec4(spvWorkaroundRowMajor(Uniforms.Clip[_5811])[0].z, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[1].z, _188, _188).xy * in_var_TEXCOORD1.x) + (vec4(_188, _188, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[2].z, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[3].z).zw * in_var_TEXCOORD1.y)) + vec4(spvWorkaroundRowMajor(Uniforms.Clip[_5811])[0].w, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[1].w, _188, _188).xy) - vec4(spvWorkaroundRowMajor(Uniforms.Clip[_5811])[0].x, spvWorkaroundRowMajor(Uniforms.Clip[_5811])[1].x, _188, _188).xy;
        float _6511;
        if (any(greaterThan(_5835 * _5838, vec4(0.0))))
        {
            float _6504;
            do
            {
                vec2 _5894 = _5828 * 0.5;
                float _5895 = _5894.x;
                float _5896 = -_5895;
                float _5897 = _5835.x;
                float _5898 = _5896 + _5897;
                float _5899 = _5894.y;
                float _5900 = -_5899;
                float _5901 = _5838.x;
                float _5902 = _5900 + _5901;
                vec2 _5904 = _5861 - vec2(_5898, _5902);
                bool _5911;
                if ((_5897 * _5901) > 0.0)
                {
                    _5911 = _5861.x < _5898;
                }
                else
                {
                    _5911 = false;
                }
                bool _5916;
                if (_5911)
                {
                    _5916 = _5861.y <= _5902;
                }
                else
                {
                    _5916 = false;
                }
                if (_5916)
                {
                    vec2 _5919 = vec2(_5897, _5901);
                    float _6047;
                    do
                    {
                        if (abs(_5897 - _5901) < 0.100000001490116119384765625)
                        {
                            _6047 = length(_5904) - _5897;
                            break;
                        }
                        vec2 _5929 = abs(_5904);
                        vec2 _5937;
                        vec2 _5938;
                        if (_5929.x > _5929.y)
                        {
                            _5937 = _5929.yx;
                            _5938 = _5919.yx;
                        }
                        else
                        {
                            _5937 = _5929;
                            _5938 = _5919;
                        }
                        float _5943 = (_5938.y * _5938.y) - (_5938.x * _5938.x);
                        float _5946 = (_5938.x * _5937.x) / _5943;
                        float _5949 = (_5938.y * _5937.y) / _5943;
                        float _5950 = _5946 * _5946;
                        float _5951 = _5949 * _5949;
                        float _5953 = (_5950 + _5951) - 1.0;
                        float _5954 = _5953 * 0.3333333432674407958984375;
                        float _5956 = (_5954 * _5954) * _5954;
                        float _5957 = _5950 * _5951;
                        float _5959 = _5956 + (_5957 * 2.0);
                        float _5960 = _5956 + _5957;
                        float _5962 = _5946 + (_5946 * _5951);
                        float _6033;
                        if (_5960 < 0.0)
                        {
                            float _6007 = acos(_5959 / _5956) * 0.3333333432674407958984375;
                            float _6008 = cos(_6007);
                            float _6010 = sin(_6007) * 1.73205077648162841796875;
                            float _6011 = _5953 * (-0.3333333432674407958984375);
                            float _6016 = sqrt((_6011 * ((_6008 + _6010) + 2.0)) + _5950);
                            float _6021 = sqrt((_6011 * ((_6008 - _6010) + 2.0)) + _5950);
                            _6033 = (((_6021 + (float(int(sign(_5943))) * _6016)) + (abs(_5962) / (_6016 * _6021))) - _5946) * 0.5;
                        }
                        else
                        {
                            float _5970 = ((2.0 * _5946) * _5949) * sqrt(_5960);
                            float _5971 = _5959 + _5970;
                            float _5977 = float(int(sign(_5971))) * pow(abs(_5971), 0.3333333432674407958984375);
                            float _5978 = _5959 - _5970;
                            float _5984 = float(int(sign(_5978))) * pow(abs(_5978), 0.3333333432674407958984375);
                            float _5990 = (((-_5977) - _5984) - (_5953 * 1.33333337306976318359375)) + (2.0 * _5950);
                            float _5992 = (_5977 - _5984) * 1.73205077648162841796875;
                            float _5996 = sqrt((_5990 * _5990) + (_5992 * _5992));
                            _6033 = (((_5992 / sqrt(_5996 - _5990)) + ((2.0 * _5962) / _5996)) - _5946) * 0.5;
                        }
                        float _6038 = _5938.y * sqrt(1.0 - (_6033 * _6033));
                        _6047 = length(vec2(_5938.x * _6033, _6038) - _5937) * float(int(sign(_5937.y - _6038)));
                        break;
                    } while(false);
                    _6504 = _6047;
                    break;
                }
                float _6048 = _5835.y;
                float _6049 = _5895 - _6048;
                float _6050 = _5838.y;
                float _6051 = _5900 + _6050;
                vec2 _6053 = _5861 - vec2(_6049, _6051);
                bool _6060;
                if ((_6048 * _6050) > 0.0)
                {
                    _6060 = _5861.x >= _6049;
                }
                else
                {
                    _6060 = false;
                }
                bool _6065;
                if (_6060)
                {
                    _6065 = _5861.y <= _6051;
                }
                else
                {
                    _6065 = false;
                }
                if (_6065)
                {
                    vec2 _6068 = vec2(_6048, _6050);
                    float _6196;
                    do
                    {
                        if (abs(_6048 - _6050) < 0.100000001490116119384765625)
                        {
                            _6196 = length(_6053) - _6048;
                            break;
                        }
                        vec2 _6078 = abs(_6053);
                        vec2 _6086;
                        vec2 _6087;
                        if (_6078.x > _6078.y)
                        {
                            _6086 = _6078.yx;
                            _6087 = _6068.yx;
                        }
                        else
                        {
                            _6086 = _6078;
                            _6087 = _6068;
                        }
                        float _6092 = (_6087.y * _6087.y) - (_6087.x * _6087.x);
                        float _6095 = (_6087.x * _6086.x) / _6092;
                        float _6098 = (_6087.y * _6086.y) / _6092;
                        float _6099 = _6095 * _6095;
                        float _6100 = _6098 * _6098;
                        float _6102 = (_6099 + _6100) - 1.0;
                        float _6103 = _6102 * 0.3333333432674407958984375;
                        float _6105 = (_6103 * _6103) * _6103;
                        float _6106 = _6099 * _6100;
                        float _6108 = _6105 + (_6106 * 2.0);
                        float _6109 = _6105 + _6106;
                        float _6111 = _6095 + (_6095 * _6100);
                        float _6182;
                        if (_6109 < 0.0)
                        {
                            float _6156 = acos(_6108 / _6105) * 0.3333333432674407958984375;
                            float _6157 = cos(_6156);
                            float _6159 = sin(_6156) * 1.73205077648162841796875;
                            float _6160 = _6102 * (-0.3333333432674407958984375);
                            float _6165 = sqrt((_6160 * ((_6157 + _6159) + 2.0)) + _6099);
                            float _6170 = sqrt((_6160 * ((_6157 - _6159) + 2.0)) + _6099);
                            _6182 = (((_6170 + (float(int(sign(_6092))) * _6165)) + (abs(_6111) / (_6165 * _6170))) - _6095) * 0.5;
                        }
                        else
                        {
                            float _6119 = ((2.0 * _6095) * _6098) * sqrt(_6109);
                            float _6120 = _6108 + _6119;
                            float _6126 = float(int(sign(_6120))) * pow(abs(_6120), 0.3333333432674407958984375);
                            float _6127 = _6108 - _6119;
                            float _6133 = float(int(sign(_6127))) * pow(abs(_6127), 0.3333333432674407958984375);
                            float _6139 = (((-_6126) - _6133) - (_6102 * 1.33333337306976318359375)) + (2.0 * _6099);
                            float _6141 = (_6126 - _6133) * 1.73205077648162841796875;
                            float _6145 = sqrt((_6139 * _6139) + (_6141 * _6141));
                            _6182 = (((_6141 / sqrt(_6145 - _6139)) + ((2.0 * _6111) / _6145)) - _6095) * 0.5;
                        }
                        float _6187 = _6087.y * sqrt(1.0 - (_6182 * _6182));
                        _6196 = length(vec2(_6087.x * _6182, _6187) - _6086) * float(int(sign(_6086.y - _6187)));
                        break;
                    } while(false);
                    _6504 = _6196;
                    break;
                }
                float _6197 = _5835.z;
                float _6198 = _5895 - _6197;
                float _6199 = _5838.z;
                float _6200 = _5899 - _6199;
                vec2 _6202 = _5861 - vec2(_6198, _6200);
                bool _6209;
                if ((_6197 * _6199) > 0.0)
                {
                    _6209 = _5861.x >= _6198;
                }
                else
                {
                    _6209 = false;
                }
                bool _6214;
                if (_6209)
                {
                    _6214 = _5861.y >= _6200;
                }
                else
                {
                    _6214 = false;
                }
                if (_6214)
                {
                    vec2 _6217 = vec2(_6197, _6199);
                    float _6345;
                    do
                    {
                        if (abs(_6197 - _6199) < 0.100000001490116119384765625)
                        {
                            _6345 = length(_6202) - _6197;
                            break;
                        }
                        vec2 _6227 = abs(_6202);
                        vec2 _6235;
                        vec2 _6236;
                        if (_6227.x > _6227.y)
                        {
                            _6235 = _6227.yx;
                            _6236 = _6217.yx;
                        }
                        else
                        {
                            _6235 = _6227;
                            _6236 = _6217;
                        }
                        float _6241 = (_6236.y * _6236.y) - (_6236.x * _6236.x);
                        float _6244 = (_6236.x * _6235.x) / _6241;
                        float _6247 = (_6236.y * _6235.y) / _6241;
                        float _6248 = _6244 * _6244;
                        float _6249 = _6247 * _6247;
                        float _6251 = (_6248 + _6249) - 1.0;
                        float _6252 = _6251 * 0.3333333432674407958984375;
                        float _6254 = (_6252 * _6252) * _6252;
                        float _6255 = _6248 * _6249;
                        float _6257 = _6254 + (_6255 * 2.0);
                        float _6258 = _6254 + _6255;
                        float _6260 = _6244 + (_6244 * _6249);
                        float _6331;
                        if (_6258 < 0.0)
                        {
                            float _6305 = acos(_6257 / _6254) * 0.3333333432674407958984375;
                            float _6306 = cos(_6305);
                            float _6308 = sin(_6305) * 1.73205077648162841796875;
                            float _6309 = _6251 * (-0.3333333432674407958984375);
                            float _6314 = sqrt((_6309 * ((_6306 + _6308) + 2.0)) + _6248);
                            float _6319 = sqrt((_6309 * ((_6306 - _6308) + 2.0)) + _6248);
                            _6331 = (((_6319 + (float(int(sign(_6241))) * _6314)) + (abs(_6260) / (_6314 * _6319))) - _6244) * 0.5;
                        }
                        else
                        {
                            float _6268 = ((2.0 * _6244) * _6247) * sqrt(_6258);
                            float _6269 = _6257 + _6268;
                            float _6275 = float(int(sign(_6269))) * pow(abs(_6269), 0.3333333432674407958984375);
                            float _6276 = _6257 - _6268;
                            float _6282 = float(int(sign(_6276))) * pow(abs(_6276), 0.3333333432674407958984375);
                            float _6288 = (((-_6275) - _6282) - (_6251 * 1.33333337306976318359375)) + (2.0 * _6248);
                            float _6290 = (_6275 - _6282) * 1.73205077648162841796875;
                            float _6294 = sqrt((_6288 * _6288) + (_6290 * _6290));
                            _6331 = (((_6290 / sqrt(_6294 - _6288)) + ((2.0 * _6260) / _6294)) - _6244) * 0.5;
                        }
                        float _6336 = _6236.y * sqrt(1.0 - (_6331 * _6331));
                        _6345 = length(vec2(_6236.x * _6331, _6336) - _6235) * float(int(sign(_6235.y - _6336)));
                        break;
                    } while(false);
                    _6504 = _6345;
                    break;
                }
                float _6346 = _5835.w;
                float _6347 = _5896 + _6346;
                float _6348 = _5838.w;
                float _6349 = _5899 - _6348;
                vec2 _6351 = _5861 - vec2(_6347, _6349);
                bool _6358;
                if ((_6346 * _6348) > 0.0)
                {
                    _6358 = _5861.x < _6347;
                }
                else
                {
                    _6358 = false;
                }
                bool _6363;
                if (_6358)
                {
                    _6363 = _5861.y > _6349;
                }
                else
                {
                    _6363 = false;
                }
                if (_6363)
                {
                    vec2 _6366 = vec2(_6346, _6348);
                    float _6494;
                    do
                    {
                        if (abs(_6346 - _6348) < 0.100000001490116119384765625)
                        {
                            _6494 = length(_6351) - _6346;
                            break;
                        }
                        vec2 _6376 = abs(_6351);
                        vec2 _6384;
                        vec2 _6385;
                        if (_6376.x > _6376.y)
                        {
                            _6384 = _6376.yx;
                            _6385 = _6366.yx;
                        }
                        else
                        {
                            _6384 = _6376;
                            _6385 = _6366;
                        }
                        float _6390 = (_6385.y * _6385.y) - (_6385.x * _6385.x);
                        float _6393 = (_6385.x * _6384.x) / _6390;
                        float _6396 = (_6385.y * _6384.y) / _6390;
                        float _6397 = _6393 * _6393;
                        float _6398 = _6396 * _6396;
                        float _6400 = (_6397 + _6398) - 1.0;
                        float _6401 = _6400 * 0.3333333432674407958984375;
                        float _6403 = (_6401 * _6401) * _6401;
                        float _6404 = _6397 * _6398;
                        float _6406 = _6403 + (_6404 * 2.0);
                        float _6407 = _6403 + _6404;
                        float _6409 = _6393 + (_6393 * _6398);
                        float _6480;
                        if (_6407 < 0.0)
                        {
                            float _6454 = acos(_6406 / _6403) * 0.3333333432674407958984375;
                            float _6455 = cos(_6454);
                            float _6457 = sin(_6454) * 1.73205077648162841796875;
                            float _6458 = _6400 * (-0.3333333432674407958984375);
                            float _6463 = sqrt((_6458 * ((_6455 + _6457) + 2.0)) + _6397);
                            float _6468 = sqrt((_6458 * ((_6455 - _6457) + 2.0)) + _6397);
                            _6480 = (((_6468 + (float(int(sign(_6390))) * _6463)) + (abs(_6409) / (_6463 * _6468))) - _6393) * 0.5;
                        }
                        else
                        {
                            float _6417 = ((2.0 * _6393) * _6396) * sqrt(_6407);
                            float _6418 = _6406 + _6417;
                            float _6424 = float(int(sign(_6418))) * pow(abs(_6418), 0.3333333432674407958984375);
                            float _6425 = _6406 - _6417;
                            float _6431 = float(int(sign(_6425))) * pow(abs(_6425), 0.3333333432674407958984375);
                            float _6437 = (((-_6424) - _6431) - (_6400 * 1.33333337306976318359375)) + (2.0 * _6397);
                            float _6439 = (_6424 - _6431) * 1.73205077648162841796875;
                            float _6443 = sqrt((_6437 * _6437) + (_6439 * _6439));
                            _6480 = (((_6439 / sqrt(_6443 - _6437)) + ((2.0 * _6409) / _6443)) - _6393) * 0.5;
                        }
                        float _6485 = _6385.y * sqrt(1.0 - (_6480 * _6480));
                        _6494 = length(vec2(_6385.x * _6480, _6485) - _6384) * float(int(sign(_6384.y - _6485)));
                        break;
                    } while(false);
                    _6504 = _6494;
                    break;
                }
                vec2 _6496 = abs(_5861) - _5894;
                float _6497 = _6496.x;
                float _6498 = _6496.y;
                float _6499 = isnan(_6498) ? _6497 : (isnan(_6497) ? _6498 : max(_6497, _6498));
                bvec2 _6996 = isnan(_6496);
                bvec2 _6997 = isnan(vec2(0.0));
                vec2 _6998 = max(_6496, vec2(0.0));
                vec2 _6999 = vec2(_6996.x ? vec2(0.0).x : _6998.x, _6996.y ? vec2(0.0).y : _6998.y);
                _6504 = (isnan(0.0) ? _6499 : (isnan(_6499) ? 0.0 : min(_6499, 0.0))) + length(vec2(_6997.x ? _6496.x : _6999.x, _6997.y ? _6496.y : _6999.y));
                break;
            } while(false);
            float _6506 = _6504 * (_5840 ? (-1.0) : 1.0);
            _6511 = clamp(0.5 - (_6506 / fwidth(_6506)), 0.0, 1.0);
        }
        else
        {
            vec2 _5868 = dFdx(_5861);
            vec2 _5869 = dFdy(_5861);
            vec2 _5872 = (_5868 * _5868) + (_5869 * _5869);
            bvec2 _7001 = isnan(_5872);
            bvec2 _7002 = isnan(vec2(9.9999996826552253889678874634872e-21));
            vec2 _7003 = max(_5872, vec2(9.9999996826552253889678874634872e-21));
            vec2 _7004 = vec2(_7001.x ? vec2(9.9999996826552253889678874634872e-21).x : _7003.x, _7001.y ? vec2(9.9999996826552253889678874634872e-21).y : _7003.y);
            vec2 _5874 = inversesqrt(vec2(_7002.x ? _5872.x : _7004.x, _7002.y ? _5872.y : _7004.y));
            vec2 _5875 = _5861 * _5874;
            vec2 _5877 = (_5828 * 0.5) * _5874;
            vec2 _5878 = _5875 + vec2(0.5);
            bvec2 _7006 = isnan(_5878);
            bvec2 _7007 = isnan(_5877);
            vec2 _7008 = min(_5878, _5877);
            vec2 _7009 = vec2(_7006.x ? _5877.x : _7008.x, _7006.y ? _5877.y : _7008.y);
            vec2 _5880 = _5875 - vec2(0.5);
            vec2 _5881 = -_5877;
            bvec2 _7011 = isnan(_5880);
            bvec2 _7012 = isnan(_5881);
            vec2 _7013 = max(_5880, _5881);
            vec2 _7014 = vec2(_7011.x ? _5881.x : _7013.x, _7011.y ? _5881.y : _7013.y);
            vec2 _5884 = clamp(vec2(_7007.x ? _5878.x : _7009.x, _7007.y ? _5878.y : _7009.y) - vec2(_7012.x ? _5880.x : _7014.x, _7012.y ? _5880.y : _7014.y), vec2(0.0), vec2(1.0));
            float _5887 = _5884.x * _5884.y;
            float _5891;
            if (_5840)
            {
                _5891 = 1.0 - _5887;
            }
            else
            {
                _5891 = _5887;
            }
            _6511 = _5891;
        }
        _5809 = vec4(_5808.xyz * _6511, _5808.w * _6511);
    }
    out_var_SV_Target = _5808;
}

)GLSL";