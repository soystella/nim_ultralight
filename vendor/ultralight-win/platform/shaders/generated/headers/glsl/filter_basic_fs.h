// Generated shader header for filter_basic_fs
// Generated from: filter_basic.glsl

#pragma once

static const char* filter_basic_fs_source = R"GLSL(#version 420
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

const float _155[81] = float[](0.0, 0.0, 0.0, 0.0, -2.0, 2.0, 0.0, -1.0, 1.0, 0.0, 0.0, 0.0, -2.0, 0.0, 2.0, -1.0, 0.0, 1.0, 0.0, 0.0, 0.0, -2.0, 2.0, 0.0, -1.0, 1.0, 0.0, 0.0, -1.0, 1.0, 0.0, -2.0, 2.0, 0.0, -1.0, 1.0, -1.0, 0.0, 1.0, -2.0, 0.0, 2.0, -1.0, 0.0, 1.0, -1.0, 1.0, 0.0, -2.0, 2.0, 0.0, -1.0, 1.0, 0.0, 0.0, -1.0, 1.0, 0.0, -2.0, 2.0, 0.0, 0.0, 0.0, -1.0, 0.0, 1.0, -2.0, 0.0, 2.0, 0.0, 0.0, 0.0, -1.0, 1.0, 0.0, -2.0, 2.0, 0.0, 0.0, 0.0, 0.0);
const float _156[81] = float[](0.0, 0.0, 0.0, 0.0, -2.0, -1.0, 0.0, 2.0, 1.0, 0.0, 0.0, 0.0, -1.0, -2.0, -1.0, 1.0, 2.0, 1.0, 0.0, 0.0, 0.0, -1.0, -2.0, 0.0, 1.0, 2.0, 0.0, 0.0, -2.0, -1.0, 0.0, 0.0, 0.0, 0.0, 2.0, 1.0, -1.0, -2.0, -1.0, 0.0, 0.0, 0.0, 1.0, 2.0, 1.0, -1.0, -2.0, 0.0, 0.0, 0.0, 0.0, 1.0, 2.0, 0.0, 0.0, -2.0, -1.0, 0.0, 2.0, 1.0, 0.0, 0.0, 0.0, -1.0, -2.0, -1.0, 1.0, 2.0, 1.0, 0.0, 0.0, 0.0, -1.0, -2.0, 0.0, 1.0, 2.0, 0.0, 0.0, 0.0, 0.0);
const float _157[9] = float[](-0.666666686534881591796875, -0.3333333432674407958984375, -0.666666686534881591796875, -0.5, -0.25, -0.5, -0.666666686534881591796875, -0.3333333432674407958984375, -0.666666686534881591796875);
const float _158[9] = float[](-0.666666686534881591796875, -0.5, -0.666666686534881591796875, -0.3333333432674407958984375, -0.25, -0.3333333432674407958984375, -0.666666686534881591796875, -0.5, -0.666666686534881591796875);
float _185;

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

layout(location = 0) in vec4 in_var_COLOR0;
layout(location = 1) in vec2 in_var_TEXCOORD0;
layout(location = 2) in vec2 in_var_TEXCOORD1;
layout(location = 3) in vec4 in_var_COLOR1;
layout(location = 0) out vec4 out_var_SV_Target;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    vec4 _2670;
    do
    {
        vec4 _194 = texture(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0);
        vec4 _195 = _194 * in_var_COLOR0;
        if (Uniforms.Integer4[0].x == (-8))
        {
            vec2 _210 = vec2(Uniforms.Scalar4[0].x, Uniforms.Scalar4[0].y);
            vec2 _231 = floor(((in_var_TEXCOORD0 - Uniforms.Vector[4].xy) / Uniforms.Vector[4].zw) * vec2(Uniforms.Scalar4[1].z, Uniforms.Scalar4[1].w));
            float _241 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0 + (_210 * vec2(-1.0)), 0.0).w * 255.0) + 0.5);
            float _251 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0 + (_210 * vec2(0.0, -1.0)), 0.0).w * 255.0) + 0.5);
            float _261 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0 + (_210 * vec2(1.0, -1.0)), 0.0).w * 255.0) + 0.5);
            float _271 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0 + (_210 * vec2(-1.0, 0.0)), 0.0).w * 255.0) + 0.5);
            float _279 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0, 0.0).w * 255.0) + 0.5);
            float _289 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0 + (_210 * vec2(1.0, 0.0)), 0.0).w * 255.0) + 0.5);
            float _299 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0 + (_210 * vec2(-1.0, 1.0)), 0.0).w * 255.0) + 0.5);
            float _309 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0 + (_210 * vec2(0.0, 1.0)), 0.0).w * 255.0) + 0.5);
            float _318 = floor((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0 + _210, 0.0).w * 255.0) + 0.5);
            float _319 = _231.x;
            int _327;
            if (_319 <= 0.5)
            {
                _327 = 0;
            }
            else
            {
                _327 = (_319 >= (Uniforms.Scalar4[1].z - 1.5)) ? 2 : 1;
            }
            float _329 = _231.y;
            int _337;
            if (_329 <= 0.5)
            {
                _337 = 0;
            }
            else
            {
                _337 = (_329 >= (Uniforms.Scalar4[1].w - 1.5)) ? 2 : 1;
            }
            int _340 = ((_337) * 3) + (_327);
            int _341 = _340 * 9;
            int _348 = _341 + 1;
            int _357 = _341 + 2;
            int _366 = _341 + 3;
            int _375 = _341 + 4;
            int _384 = _341 + 5;
            int _393 = _341 + 6;
            int _402 = _341 + 7;
            int _411 = _341 + 8;
            vec3 _434;
            float _435;
            if (Uniforms.Integer4[0].y == 0)
            {
                _434 = Uniforms.Vector[1].xyz;
                _435 = 1.0;
            }
            else
            {
                vec3 _429 = Uniforms.Vector[1].xyz - vec3(_319, _329, _279 * Uniforms.Scalar4[0].z);
                _434 = _429;
                _435 = length(_429);
            }
            vec3 _479;
            if (Uniforms.Integer4[0].y == 2)
            {
                float _446 = dot(_434, Uniforms.Vector[2].xyz) / _435;
                vec3 _478;
                if (_446 > Uniforms.Vector[3].x)
                {
                    _478 = vec3(0.0);
                }
                else
                {
                    float _467;
                    if (Uniforms.Scalar4[1].y == 0.0)
                    {
                        _467 = 1.0;
                    }
                    else
                    {
                        float _466;
                        if (Uniforms.Scalar4[1].y == 1.0)
                        {
                            _466 = -_446;
                        }
                        else
                        {
                            _466 = pow(-_446, Uniforms.Scalar4[1].y);
                        }
                        _467 = _466;
                    }
                    float _475;
                    if (_446 > Uniforms.Vector[3].y)
                    {
                        _475 = _467 * ((Uniforms.Vector[3].x - _446) / (Uniforms.Vector[3].x - Uniforms.Vector[3].y));
                    }
                    else
                    {
                        _475 = _467;
                    }
                    _478 = Uniforms.Vector[0].xyz * (isnan(1.0) ? _475 : (isnan(_475) ? 1.0 : min(_475, 1.0)));
                }
                _479 = _478;
            }
            else
            {
                _479 = Uniforms.Vector[0].xyz;
            }
            vec3 _488 = vec3((_157[_340] * (((((((((_155[_341] * _241) + (_155[_348] * _251)) + (_155[_357] * _261)) + (_155[_366] * _271)) + (_155[_375] * _279)) + (_155[_384] * _289)) + (_155[_393] * _299)) + (_155[_402] * _309)) + (_155[_411] * _318))) * Uniforms.Scalar4[0].z, (_158[_340] * (((((((((_156[_341] * _241) + (_156[_348] * _251)) + (_156[_357] * _261)) + (_156[_366] * _271)) + (_156[_375] * _279)) + (_156[_384] * _289)) + (_156[_393] * _299)) + (_156[_402] * _309)) + (_156[_411] * _318))) * Uniforms.Scalar4[0].z, 1.0);
            float _489 = length(_488);
            bool _490 = !(Uniforms.Integer4[0].z != 0);
            float _515;
            if (_490)
            {
                _515 = (Uniforms.Scalar4[0].w * dot(_488, _434)) / (_489 * _435);
            }
            else
            {
                vec3 _498 = vec3(_434.xy, _434.z + _435);
                float _502 = dot(_488, _498) / (_489 * length(_498));
                float _510;
                if (Uniforms.Scalar4[1].x == 1.0)
                {
                    _510 = Uniforms.Scalar4[0].w * _502;
                }
                else
                {
                    _510 = Uniforms.Scalar4[0].w * pow(_502, Uniforms.Scalar4[1].x);
                }
                _515 = _510;
            }
            vec3 _520 = clamp(floor((_479 * clamp(_515, 0.0, 1.0)) * 255.0), vec3(0.0), vec3(255.0));
            if (_490)
            {
                _2670 = vec4(_520 * vec3(0.0039215688593685626983642578125), 1.0);
                break;
            }
            float _528 = _520.x;
            float _529 = _520.y;
            float _530 = _520.z;
            float _531 = isnan(_530) ? _529 : (isnan(_529) ? _530 : max(_529, _530));
            _2670 = vec4(_520 * vec3(0.0039215688593685626983642578125), (isnan(_531) ? _528 : (isnan(_528) ? _531 : max(_528, _531))) * 0.0039215688593685626983642578125);
            break;
        }
        if (Uniforms.Integer4[0].x == (-7))
        {
            bool _546 = Uniforms.Integer4[0].z != 0;
            bool _549 = Uniforms.Integer4[0].w != 0;
            ivec2 _587;
            ivec2 _590;
            vec2 _594;
            vec4 _596;
            _587 = ivec2(Uniforms.Integer4[1].x, Uniforms.Integer4[1].y);
            _590 = ivec2(Uniforms.Integer4[1].z, Uniforms.Integer4[1].w);
            _594 = (((vec2(Uniforms.Scalar4[1].x, Uniforms.Scalar4[1].y) + ((in_var_TEXCOORD0 * vec2(Uniforms.Scalar4[1].z, Uniforms.Scalar4[1].w)) - vec2(0.5))) + vec2(1.0)) * vec2(Uniforms.Scalar4[0].z, Uniforms.Scalar4[0].w)) * vec2(Uniforms.Scalar4[0].x, Uniforms.Scalar4[0].y);
            _596 = vec4(0.0);
            float _593;
            vec2 _595;
            vec4 _597;
            ivec2 _588;
            ivec2 _591;
            float _592 = 1.0;
            int _598 = 0;
            SPIRV_CROSS_LOOP
            for (; _598 < Uniforms.Integer4[0].y; _587 = _588, _590 = _591, _592 = _593, _594 = _595, _596 = _597, _598++)
            {
                vec2 _603 = _594 + vec2(4096.0);
                ivec2 _604 = ivec2(_603);
                ivec2 _605 = _604 + ivec2(1);
                vec2 _607 = _603 - vec2(_604);
                ivec2 _644;
                ivec2 _645;
                if (_549)
                {
                    int _610 = _604.x;
                    ivec2 _618;
                    if (_610 >= _590.x)
                    {
                        ivec2 _617 = _604;
                        _617.x = _610 - _587.x;
                        _618 = _617;
                    }
                    else
                    {
                        _618 = _604;
                    }
                    int _619 = _605.x;
                    ivec2 _626;
                    if (_619 >= _590.x)
                    {
                        ivec2 _625 = _605;
                        _625.x = _619 - _587.x;
                        _626 = _625;
                    }
                    else
                    {
                        _626 = _605;
                    }
                    ivec2 _635;
                    if (_618.y >= _590.y)
                    {
                        ivec2 _634 = _618;
                        _634.y = _618.y - _587.y;
                        _635 = _634;
                    }
                    else
                    {
                        _635 = _618;
                    }
                    ivec2 _643;
                    if (_626.y >= _590.y)
                    {
                        ivec2 _642 = _626;
                        _642.y = _626.y - _587.y;
                        _643 = _642;
                    }
                    else
                    {
                        _643 = _626;
                    }
                    _644 = _643;
                    _645 = _635;
                }
                else
                {
                    _644 = _605;
                    _645 = _604;
                }
                ivec2 _646 = _645 & ivec2(255);
                ivec2 _647 = _644 & ivec2(255);
                int _660 = int((textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2((float(_646.x) + 0.5) * 0.00390625, 0.100000001490116119384765625), 0.0).x * 255.0) + 0.5);
                int _673 = int((textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2((float(_647.x) + 0.5) * 0.00390625, 0.100000001490116119384765625), 0.0).x * 255.0) + 0.5);
                int _674 = _646.y;
                int _703 = _647.y;
                float _732 = _607.x;
                float _736 = (_732 * _732) * (3.0 - (2.0 * _732));
                float _737 = _607.y;
                float _741 = (_737 * _737) * (3.0 - (2.0 * _737));
                float _746 = (float(int((textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2((float((_660 + _674) & 255) + 0.5) * 0.00390625, 0.100000001490116119384765625), 0.0).x * 255.0) + 0.5)) + 0.5) * 0.00390625;
                vec4 _749 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_746, 0.300000011920928955078125), 0.0);
                vec2 _766 = ((((floor((vec2(_749.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_749.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                float _776 = (float(int((textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2((float((_673 + _674) & 255) + 0.5) * 0.00390625, 0.100000001490116119384765625), 0.0).x * 255.0) + 0.5)) + 0.5) * 0.00390625;
                vec4 _779 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_776, 0.300000011920928955078125), 0.0);
                vec2 _796 = ((((floor((vec2(_779.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_779.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                float _797 = _732 - 1.0;
                float _808 = (float(int((textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2((float((_660 + _703) & 255) + 0.5) * 0.00390625, 0.100000001490116119384765625), 0.0).x * 255.0) + 0.5)) + 0.5) * 0.00390625;
                vec4 _811 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_808, 0.300000011920928955078125), 0.0);
                vec2 _828 = ((((floor((vec2(_811.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_811.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                float _831 = _737 - 1.0;
                float _839 = (float(int((textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2((float((_673 + _703) & 255) + 0.5) * 0.00390625, 0.100000001490116119384765625), 0.0).x * 255.0) + 0.5)) + 0.5) * 0.00390625;
                vec4 _842 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_839, 0.300000011920928955078125), 0.0);
                vec2 _859 = ((((floor((vec2(_842.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_842.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _871 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_746, 0.5), 0.0);
                vec2 _888 = ((((floor((vec2(_871.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_871.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _898 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_776, 0.5), 0.0);
                vec2 _915 = ((((floor((vec2(_898.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_898.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _926 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_808, 0.5), 0.0);
                vec2 _943 = ((((floor((vec2(_926.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_926.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _953 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_839, 0.5), 0.0);
                vec2 _970 = ((((floor((vec2(_953.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_953.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _982 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_746, 0.699999988079071044921875), 0.0);
                vec2 _999 = ((((floor((vec2(_982.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_982.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _1009 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_776, 0.699999988079071044921875), 0.0);
                vec2 _1026 = ((((floor((vec2(_1009.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_1009.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _1037 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_808, 0.699999988079071044921875), 0.0);
                vec2 _1054 = ((((floor((vec2(_1037.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_1037.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _1064 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_839, 0.699999988079071044921875), 0.0);
                vec2 _1081 = ((((floor((vec2(_1064.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_1064.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _1093 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_746, 0.89999997615814208984375), 0.0);
                vec2 _1110 = ((((floor((vec2(_1093.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_1093.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _1120 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_776, 0.89999997615814208984375), 0.0);
                vec2 _1137 = ((((floor((vec2(_1120.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_1120.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _1148 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_808, 0.89999997615814208984375), 0.0);
                vec2 _1165 = ((((floor((vec2(_1148.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_1148.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _1175 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, vec2(_839, 0.89999997615814208984375), 0.0);
                vec2 _1192 = ((((floor((vec2(_1175.xz) * 255.0) + vec2(0.5)) * 256.0) + floor((vec2(_1175.yw) * 255.0) + vec2(0.5))) * vec2(1.525902189314365386962890625e-05)) * 2.0) - vec2(1.0);
                vec4 _1200 = vec4(mix(mix((_732 * _766.x) + (_737 * _766.y), (_797 * _796.x) + (_737 * _796.y), _736), mix((_732 * _828.x) + (_831 * _828.y), (_797 * _859.x) + (_831 * _859.y), _736), _741), mix(mix((_732 * _888.x) + (_737 * _888.y), (_797 * _915.x) + (_737 * _915.y), _736), mix((_732 * _943.x) + (_831 * _943.y), (_797 * _970.x) + (_831 * _970.y), _736), _741), mix(mix((_732 * _999.x) + (_737 * _999.y), (_797 * _1026.x) + (_737 * _1026.y), _736), mix((_732 * _1054.x) + (_831 * _1054.y), (_797 * _1081.x) + (_831 * _1081.y), _736), _741), mix(mix((_732 * _1110.x) + (_737 * _1110.y), (_797 * _1137.x) + (_737 * _1137.y), _736), mix((_732 * _1165.x) + (_831 * _1165.y), (_797 * _1192.x) + (_831 * _1192.y), _736), _741));
                vec4 _1205;
                if (_546)
                {
                    _1205 = _1200;
                }
                else
                {
                    _1205 = abs(_1200);
                }
                _597 = _596 + (_1205 / vec4(_592));
                _595 = _594 * 2.0;
                _593 = _592 * 2.0;
                if (_549)
                {
                    _588 = _587 * ivec2(2);
                    _591 = (ivec2(2) * _590) - ivec2(4096);
                }
                else
                {
                    _588 = _587;
                    _591 = _590;
                }
            }
            vec4 _1217;
            if (_546)
            {
                _1217 = (_596 * 0.5) + vec4(0.5);
            }
            else
            {
                _1217 = _596;
            }
            vec4 _1221 = clamp(floor(_1217 * 255.0), vec4(0.0), vec4(255.0)) * vec4(0.0039215688593685626983642578125);
            float _1223 = _1221.w;
            _2670 = vec4(_1221.xyz * _1223, _1223);
            break;
        }
        if (Uniforms.Integer4[0].x == (-6))
        {
            vec2 _1240 = vec2(Uniforms.Scalar4[0].x, Uniforms.Scalar4[0].y);
            vec2 _1251 = Uniforms.Vector[1].xy + Uniforms.Vector[1].zw;
            if (Uniforms.Integer4[0].w == 0)
            {
                vec4 _1268 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, Uniforms.Vector[2].xy + (((in_var_TEXCOORD0 - Uniforms.Vector[1].xy) / Uniforms.Vector[1].zw) * Uniforms.Vector[2].zw), 0.0);
                float _1269 = _1268.w;
                vec3 _1277;
                if (_1269 > 0.0)
                {
                    _1277 = _1268.xyz / vec3(_1269);
                }
                else
                {
                    _1277 = vec3(0.0);
                }
                float _1292;
                if (Uniforms.Integer4[0].y == 0)
                {
                    _1292 = _1277.x;
                }
                else
                {
                    float _1291;
                    if (Uniforms.Integer4[0].y == 1)
                    {
                        _1291 = _1277.y;
                    }
                    else
                    {
                        _1291 = (Uniforms.Integer4[0].y == 2) ? _1277.z : _1269;
                    }
                    _1292 = _1291;
                }
                float _1304;
                if (Uniforms.Integer4[0].z == 0)
                {
                    _1304 = _1277.x;
                }
                else
                {
                    float _1303;
                    if (Uniforms.Integer4[0].z == 1)
                    {
                        _1303 = _1277.y;
                    }
                    else
                    {
                        _1303 = (Uniforms.Integer4[0].z == 2) ? _1277.z : _1269;
                    }
                    _1304 = _1303;
                }
                vec2 _1315 = in_var_TEXCOORD0 + (vec2(trunc((Uniforms.Scalar4[0].z * (_1292 - 0.5)) + 0.5), trunc((Uniforms.Scalar4[0].w * (_1304 - 0.5)) + 0.5)) * _1240);
                float _1316 = _1315.x;
                bool _1324;
                if (_1316 >= Uniforms.Vector[1].x)
                {
                    _1324 = _1315.y >= Uniforms.Vector[1].y;
                }
                else
                {
                    _1324 = false;
                }
                bool _1329;
                if (_1324)
                {
                    _1329 = _1316 <= _1251.x;
                }
                else
                {
                    _1329 = false;
                }
                bool _1335;
                if (_1329)
                {
                    _1335 = _1315.y <= _1251.y;
                }
                else
                {
                    _1335 = false;
                }
                vec4 _1346;
                if (_1335)
                {
                    _1346 = textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_1315, Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0);
                }
                else
                {
                    _1346 = vec4(0.0);
                }
                _2670 = _1346;
                break;
            }
            vec4 _1358 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, Uniforms.Vector[2].xy + (((in_var_TEXCOORD0 - Uniforms.Vector[1].xy) / Uniforms.Vector[1].zw) * Uniforms.Vector[2].zw), 0.0);
            float _1359 = _1358.w;
            vec3 _1367;
            if (_1359 > 0.0)
            {
                _1367 = _1358.xyz / vec3(_1359);
            }
            else
            {
                _1367 = vec3(0.0);
            }
            bool _1371 = Uniforms.Integer4[0].y == 0;
            float _1382;
            if (_1371)
            {
                _1382 = _1367.x;
            }
            else
            {
                float _1381;
                if (Uniforms.Integer4[0].y == 1)
                {
                    _1381 = _1367.y;
                }
                else
                {
                    _1381 = (Uniforms.Integer4[0].y == 2) ? _1367.z : _1359;
                }
                _1382 = _1381;
            }
            bool _1383 = Uniforms.Integer4[0].z == 0;
            float _1394;
            if (_1383)
            {
                _1394 = _1367.x;
            }
            else
            {
                float _1393;
                if (Uniforms.Integer4[0].z == 1)
                {
                    _1393 = _1367.y;
                }
                else
                {
                    _1393 = (Uniforms.Integer4[0].z == 2) ? _1367.z : _1359;
                }
                _1394 = _1393;
            }
            float _1396 = Uniforms.Scalar4[0].z * (_1382 - 0.5);
            float _1398 = Uniforms.Scalar4[0].w * (_1394 - 0.5);
            float _1400 = fwidth(_1396);
            float _1401 = fwidth(_1398);
            if ((isnan(_1401) ? _1400 : (isnan(_1400) ? _1401 : max(_1400, _1401))) < 1.0)
            {
                vec2 _1407 = in_var_TEXCOORD0 + (vec2(_1396, _1398) * _1240);
                float _1408 = _1407.x;
                bool _1416;
                if (_1408 >= Uniforms.Vector[1].x)
                {
                    _1416 = _1407.y >= Uniforms.Vector[1].y;
                }
                else
                {
                    _1416 = false;
                }
                bool _1421;
                if (_1416)
                {
                    _1421 = _1408 <= _1251.x;
                }
                else
                {
                    _1421 = false;
                }
                bool _1427;
                if (_1421)
                {
                    _1427 = _1407.y <= _1251.y;
                }
                else
                {
                    _1427 = false;
                }
                if (!_1427)
                {
                    _2670 = vec4(0.0);
                    break;
                }
                vec2 _1434 = clamp(_1407, Uniforms.Vector[0].xy, Uniforms.Vector[0].zw) / _1240;
                vec2 _1436 = floor(_1434 - vec2(0.5));
                vec2 _1437 = _1436 + vec2(0.5);
                vec2 _1438 = _1434 - _1437;
                vec2 _1439 = _1438 * 0.5;
                vec2 _1443 = _1438 * (vec2(-0.5) + (_1438 * (vec2(1.0) - _1439)));
                vec2 _1444 = _1438 * _1438;
                vec2 _1445 = _1438 * 1.5;
                vec2 _1452 = _1438 * (vec2(0.5) + (_1438 * (vec2(2.0) - _1445)));
                vec2 _1454 = _1444 * (vec2(-0.5) + _1439);
                vec2 _1455 = (vec2(1.0) + (_1444 * (vec2(-2.5) + _1445))) + _1452;
                vec2 _1457 = (_1436 + vec2(-0.5)) * _1240;
                vec2 _1460 = (_1437 + (_1452 / _1455)) * _1240;
                vec2 _1462 = (_1436 + vec2(2.5)) * _1240;
                float _1465 = _1460.x;
                float _1471 = _1455.x;
                float _1473 = _1471 * _1443.y;
                float _1478 = _1460.y;
                float _1484 = _1455.y;
                float _1485 = _1443.x * _1484;
                float _1493 = _1471 * _1484;
                float _1504 = _1454.x * _1484;
                float _1515 = _1471 * _1454.y;
                vec4 _1523 = (((((textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_1465, _1457.y), Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0) * _1473) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_1457.x, _1478), Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0) * _1485)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_1460, Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0) * _1493)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_1462.x, _1478), Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0) * _1504)) + (textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(vec2(_1465, _1462.y), Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0) * _1515)) / vec4((((_1473 + _1485) + _1493) + _1504) + _1515);
                bvec4 _3408 = isnan(_1523);
                bvec4 _3409 = isnan(vec4(0.0));
                vec4 _3410 = max(_1523, vec4(0.0));
                vec4 _3411 = vec4(_3408.x ? vec4(0.0).x : _3410.x, _3408.y ? vec4(0.0).y : _3410.y, _3408.z ? vec4(0.0).z : _3410.z, _3408.w ? vec4(0.0).w : _3410.w);
                vec4 _1524 = vec4(_3409.x ? _1523.x : _3411.x, _3409.y ? _1523.y : _3411.y, _3409.z ? _1523.z : _3411.z, _3409.w ? _1523.w : _3411.w);
                vec3 _1525 = _1524.xyz;
                vec3 _1527 = vec3(_1524.w);
                bvec3 _3413 = isnan(_1525);
                bvec3 _3414 = isnan(_1527);
                vec3 _3415 = min(_1525, _1527);
                vec3 _3416 = vec3(_3413.x ? _1527.x : _3415.x, _3413.y ? _1527.y : _3415.y, _3413.z ? _1527.z : _3415.z);
                vec3 _1528 = vec3(_3414.x ? _1525.x : _3416.x, _3414.y ? _1525.y : _3416.y, _3414.z ? _1525.z : _3416.z);
                _2670 = vec4(_1528.x, _1528.y, _1528.z, _1524.w);
                break;
            }
            vec2 _1531 = in_var_TEXCOORD0 + (vec2(0.125, 0.375) * _1240);
            vec4 _1539 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, Uniforms.Vector[2].xy + (((_1531 - Uniforms.Vector[1].xy) / Uniforms.Vector[1].zw) * Uniforms.Vector[2].zw), 0.0);
            float _1540 = _1539.w;
            vec3 _1548;
            if (_1540 > 0.0)
            {
                _1548 = _1539.xyz / vec3(_1540);
            }
            else
            {
                _1548 = vec3(0.0);
            }
            float _1562;
            if (_1371)
            {
                _1562 = _1548.x;
            }
            else
            {
                float _1561;
                if (Uniforms.Integer4[0].y == 1)
                {
                    _1561 = _1548.y;
                }
                else
                {
                    _1561 = (Uniforms.Integer4[0].y == 2) ? _1548.z : _1540;
                }
                _1562 = _1561;
            }
            float _1573;
            if (_1383)
            {
                _1573 = _1548.x;
            }
            else
            {
                float _1572;
                if (Uniforms.Integer4[0].z == 1)
                {
                    _1572 = _1548.y;
                }
                else
                {
                    _1572 = (Uniforms.Integer4[0].z == 2) ? _1548.z : _1540;
                }
                _1573 = _1572;
            }
            vec2 _1580 = _1531 + (vec2(Uniforms.Scalar4[0].z * (_1562 - 0.5), Uniforms.Scalar4[0].w * (_1573 - 0.5)) * _1240);
            float _1581 = _1580.x;
            bool _1589;
            if (_1581 >= Uniforms.Vector[1].x)
            {
                _1589 = _1580.y >= Uniforms.Vector[1].y;
            }
            else
            {
                _1589 = false;
            }
            bool _1594;
            if (_1589)
            {
                _1594 = _1581 <= _1251.x;
            }
            else
            {
                _1594 = false;
            }
            bool _1600;
            if (_1594)
            {
                _1600 = _1580.y <= _1251.y;
            }
            else
            {
                _1600 = false;
            }
            vec4 _1610;
            if (_1600)
            {
                _1610 = textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_1580, Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0);
            }
            else
            {
                _1610 = vec4(0.0);
            }
            vec2 _1612 = in_var_TEXCOORD0 + (vec2(-0.375, 0.125) * _1240);
            vec4 _1620 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, Uniforms.Vector[2].xy + (((_1612 - Uniforms.Vector[1].xy) / Uniforms.Vector[1].zw) * Uniforms.Vector[2].zw), 0.0);
            float _1621 = _1620.w;
            vec3 _1629;
            if (_1621 > 0.0)
            {
                _1629 = _1620.xyz / vec3(_1621);
            }
            else
            {
                _1629 = vec3(0.0);
            }
            float _1643;
            if (_1371)
            {
                _1643 = _1629.x;
            }
            else
            {
                float _1642;
                if (Uniforms.Integer4[0].y == 1)
                {
                    _1642 = _1629.y;
                }
                else
                {
                    _1642 = (Uniforms.Integer4[0].y == 2) ? _1629.z : _1621;
                }
                _1643 = _1642;
            }
            float _1654;
            if (_1383)
            {
                _1654 = _1629.x;
            }
            else
            {
                float _1653;
                if (Uniforms.Integer4[0].z == 1)
                {
                    _1653 = _1629.y;
                }
                else
                {
                    _1653 = (Uniforms.Integer4[0].z == 2) ? _1629.z : _1621;
                }
                _1654 = _1653;
            }
            vec2 _1661 = _1612 + (vec2(Uniforms.Scalar4[0].z * (_1643 - 0.5), Uniforms.Scalar4[0].w * (_1654 - 0.5)) * _1240);
            float _1662 = _1661.x;
            bool _1669;
            if (_1662 >= Uniforms.Vector[1].x)
            {
                _1669 = _1661.y >= Uniforms.Vector[1].y;
            }
            else
            {
                _1669 = false;
            }
            bool _1674;
            if (_1669)
            {
                _1674 = _1662 <= _1251.x;
            }
            else
            {
                _1674 = false;
            }
            bool _1680;
            if (_1674)
            {
                _1680 = _1661.y <= _1251.y;
            }
            else
            {
                _1680 = false;
            }
            vec4 _1691;
            if (_1680)
            {
                _1691 = _1610 + textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_1661, Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0);
            }
            else
            {
                _1691 = _1610;
            }
            vec2 _1693 = in_var_TEXCOORD0 + (vec2(-0.125, -0.375) * _1240);
            vec4 _1701 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, Uniforms.Vector[2].xy + (((_1693 - Uniforms.Vector[1].xy) / Uniforms.Vector[1].zw) * Uniforms.Vector[2].zw), 0.0);
            float _1702 = _1701.w;
            vec3 _1710;
            if (_1702 > 0.0)
            {
                _1710 = _1701.xyz / vec3(_1702);
            }
            else
            {
                _1710 = vec3(0.0);
            }
            float _1724;
            if (_1371)
            {
                _1724 = _1710.x;
            }
            else
            {
                float _1723;
                if (Uniforms.Integer4[0].y == 1)
                {
                    _1723 = _1710.y;
                }
                else
                {
                    _1723 = (Uniforms.Integer4[0].y == 2) ? _1710.z : _1702;
                }
                _1724 = _1723;
            }
            float _1735;
            if (_1383)
            {
                _1735 = _1710.x;
            }
            else
            {
                float _1734;
                if (Uniforms.Integer4[0].z == 1)
                {
                    _1734 = _1710.y;
                }
                else
                {
                    _1734 = (Uniforms.Integer4[0].z == 2) ? _1710.z : _1702;
                }
                _1735 = _1734;
            }
            vec2 _1742 = _1693 + (vec2(Uniforms.Scalar4[0].z * (_1724 - 0.5), Uniforms.Scalar4[0].w * (_1735 - 0.5)) * _1240);
            float _1743 = _1742.x;
            bool _1750;
            if (_1743 >= Uniforms.Vector[1].x)
            {
                _1750 = _1742.y >= Uniforms.Vector[1].y;
            }
            else
            {
                _1750 = false;
            }
            bool _1755;
            if (_1750)
            {
                _1755 = _1743 <= _1251.x;
            }
            else
            {
                _1755 = false;
            }
            bool _1761;
            if (_1755)
            {
                _1761 = _1742.y <= _1251.y;
            }
            else
            {
                _1761 = false;
            }
            vec4 _1772;
            if (_1761)
            {
                _1772 = _1691 + textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_1742, Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0);
            }
            else
            {
                _1772 = _1691;
            }
            vec2 _1774 = in_var_TEXCOORD0 + (vec2(0.375, -0.125) * _1240);
            vec4 _1782 = textureLod(SPIRV_Cross_CombinedTexture1Sampler0, Uniforms.Vector[2].xy + (((_1774 - Uniforms.Vector[1].xy) / Uniforms.Vector[1].zw) * Uniforms.Vector[2].zw), 0.0);
            float _1783 = _1782.w;
            vec3 _1791;
            if (_1783 > 0.0)
            {
                _1791 = _1782.xyz / vec3(_1783);
            }
            else
            {
                _1791 = vec3(0.0);
            }
            float _1805;
            if (_1371)
            {
                _1805 = _1791.x;
            }
            else
            {
                float _1804;
                if (Uniforms.Integer4[0].y == 1)
                {
                    _1804 = _1791.y;
                }
                else
                {
                    _1804 = (Uniforms.Integer4[0].y == 2) ? _1791.z : _1783;
                }
                _1805 = _1804;
            }
            float _1816;
            if (_1383)
            {
                _1816 = _1791.x;
            }
            else
            {
                float _1815;
                if (Uniforms.Integer4[0].z == 1)
                {
                    _1815 = _1791.y;
                }
                else
                {
                    _1815 = (Uniforms.Integer4[0].z == 2) ? _1791.z : _1783;
                }
                _1816 = _1815;
            }
            vec2 _1823 = _1774 + (vec2(Uniforms.Scalar4[0].z * (_1805 - 0.5), Uniforms.Scalar4[0].w * (_1816 - 0.5)) * _1240);
            float _1824 = _1823.x;
            bool _1831;
            if (_1824 >= Uniforms.Vector[1].x)
            {
                _1831 = _1823.y >= Uniforms.Vector[1].y;
            }
            else
            {
                _1831 = false;
            }
            bool _1836;
            if (_1831)
            {
                _1836 = _1824 <= _1251.x;
            }
            else
            {
                _1836 = false;
            }
            bool _1842;
            if (_1836)
            {
                _1842 = _1823.y <= _1251.y;
            }
            else
            {
                _1842 = false;
            }
            vec4 _1853;
            if (_1842)
            {
                _1853 = _1772 + textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_1823, Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0);
            }
            else
            {
                _1853 = _1772;
            }
            _2670 = _1853 * 0.25;
            break;
        }
        if (Uniforms.Integer4[0].x == (-5))
        {
            bool _1866 = Uniforms.Integer4[1].x != 0;
            vec2 _1875 = vec2(Uniforms.Scalar4[0].x, Uniforms.Scalar4[0].y);
            vec4 _1884 = vec4(Uniforms.Scalar4[0].z, Uniforms.Scalar4[0].w, Uniforms.Scalar4[1].x, Uniforms.Scalar4[1].y);
            int _1891 = (Uniforms.Integer4[0].y * Uniforms.Integer4[0].z) - 1;
            vec4 _1893;
            _1893 = vec4(0.0);
            vec4 _1894;
            int _1899;
            SPIRV_CROSS_LOOP
            for (int _1896 = 0, _1898 = _1891; _1896 < Uniforms.Integer4[0].z; _1893 = _1894, _1896++, _1898 = _1899)
            {
                _1894 = _1893;
                _1899 = _1898;
                vec4 _1904;
                int _1906;
                SPIRV_CROSS_LOOP
                for (int _1907 = 0; _1907 < Uniforms.Integer4[0].y; _1894 = _1904, _1899 = _1906, _1907++)
                {
                    vec2 _1918 = in_var_TEXCOORD0 + (_1875 * vec2(float(_1907 - Uniforms.Integer4[1].y), float(_1896 - Uniforms.Integer4[1].z)));
                    vec4 _1954;
                    if (Uniforms.Integer4[0].w == 0)
                    {
                        _1954 = textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_1918, _1884.xy, _1884.zw), 0.0);
                    }
                    else
                    {
                        float _1923 = _1918.x;
                        bool _1929;
                        if (_1923 >= Uniforms.Scalar4[0].z)
                        {
                            _1929 = _1918.y >= Uniforms.Scalar4[0].w;
                        }
                        else
                        {
                            _1929 = false;
                        }
                        bool _1933;
                        if (_1929)
                        {
                            _1933 = _1923 <= Uniforms.Scalar4[1].x;
                        }
                        else
                        {
                            _1933 = false;
                        }
                        bool _1938;
                        if (_1933)
                        {
                            _1938 = _1918.y <= Uniforms.Scalar4[1].y;
                        }
                        else
                        {
                            _1938 = false;
                        }
                        vec4 _1946;
                        if (_1938)
                        {
                            _1946 = textureLod(SPIRV_Cross_CombinedTexture0Sampler0, _1918, 0.0);
                        }
                        else
                        {
                            _1946 = vec4(0.0);
                        }
                        _1954 = _1946;
                    }
                    vec4 _1967;
                    if (_1866)
                    {
                        vec3 _1965;
                        if (_1954.w > 0.0)
                        {
                            _1965 = _1954.xyz / vec3(_1954.w);
                        }
                        else
                        {
                            _1965 = vec3(0.0);
                        }
                        _1967 = vec4(_1965.x, _1965.y, _1965.z, _1954.w);
                    }
                    else
                    {
                        _1967 = _1954;
                    }
                    int _1969 = _1899 & 3;
                    _1904 = _1894 + (_1967 * dot(Uniforms.Vector[_1899 >> 2], vec4(float(_1969 == 0), float(_1969 == 1), float(_1969 == 2), float(_1969 == 3))));
                    _1906 = _1899 - 1;
                }
            }
            vec4 _1986 = (_1893 / vec4(Uniforms.Scalar4[1].z)) + vec4(Uniforms.Scalar4[1].w * 0.0039215688593685626983642578125);
            if (_1866)
            {
                vec4 _1992 = texture(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0);
                float _1993 = _1992.w;
                _2670 = vec4(clamp(_1986.xyz, vec3(0.0), vec3(1.0)) * _1993, _1993);
                break;
            }
            vec4 _2001 = clamp(_1986, vec4(0.0), vec4(1.0));
            vec3 _2002 = _2001.xyz;
            vec3 _2004 = vec3(_2001.w);
            bvec3 _3418 = isnan(_2002);
            bvec3 _3419 = isnan(_2004);
            vec3 _3420 = min(_2002, _2004);
            vec3 _3421 = vec3(_3418.x ? _2004.x : _3420.x, _3418.y ? _2004.y : _3420.y, _3418.z ? _2004.z : _3420.z);
            vec3 _2005 = vec3(_3419.x ? _2002.x : _3421.x, _3419.y ? _2002.y : _3421.y, _3419.z ? _2002.z : _3421.z);
            _2670 = vec4(_2005.x, _2005.y, _2005.z, _2001.w);
            break;
        }
        if (Uniforms.Integer4[0].x == (-4))
        {
            bool _2014 = Uniforms.Integer4[0].z != 0;
            vec2 _2019 = vec2(Uniforms.Scalar4[0].x, Uniforms.Scalar4[0].y);
            bvec4 _2022 = bvec4(_2014);
            int _2024 = -Uniforms.Integer4[0].y;
            vec4 _2026;
            _2026 = vec4(_2022.x ? vec4(0.0).x : vec4(1.0).x, _2022.y ? vec4(0.0).y : vec4(1.0).y, _2022.z ? vec4(0.0).z : vec4(1.0).z, _2022.w ? vec4(0.0).w : vec4(1.0).w);
            vec4 _2027;
            SPIRV_CROSS_LOOP
            for (int _2029 = _2024; _2029 <= Uniforms.Integer4[0].y; _2026 = _2027, _2029++)
            {
                vec4 _2043 = textureLod(SPIRV_Cross_CombinedTexture0Sampler0, clamp(in_var_TEXCOORD0 + (_2019 * float(_2029)), Uniforms.Vector[0].xy, Uniforms.Vector[0].zw), 0.0);
                if (_2014)
                {
                    bvec4 _3423 = isnan(_2026);
                    bvec4 _3424 = isnan(_2043);
                    vec4 _3425 = max(_2026, _2043);
                    vec4 _3426 = vec4(_3423.x ? _2043.x : _3425.x, _3423.y ? _2043.y : _3425.y, _3423.z ? _2043.z : _3425.z, _3423.w ? _2043.w : _3425.w);
                    _2027 = vec4(_3424.x ? _2026.x : _3426.x, _3424.y ? _2026.y : _3426.y, _3424.z ? _2026.z : _3426.z, _3424.w ? _2026.w : _3426.w);
                }
                else
                {
                    bvec4 _3428 = isnan(_2026);
                    bvec4 _3429 = isnan(_2043);
                    vec4 _3430 = min(_2026, _2043);
                    vec4 _3431 = vec4(_3428.x ? _2043.x : _3430.x, _3428.y ? _2043.y : _3430.y, _3428.z ? _2043.z : _3430.z, _3428.w ? _2043.w : _3430.w);
                    _2027 = vec4(_3429.x ? _2026.x : _3431.x, _3429.y ? _2026.y : _3431.y, _3429.z ? _2026.z : _3431.z, _3429.w ? _2026.w : _3431.w);
                }
            }
            _2670 = _2026;
            break;
        }
        if (Uniforms.Integer4[0].x == (-2))
        {
            vec4 _2061 = texture(SPIRV_Cross_CombinedTexture0Sampler0, in_var_TEXCOORD0);
            vec4 _2071 = texture(SPIRV_Cross_CombinedTexture1Sampler0, Uniforms.Vector[2].xy + (((in_var_TEXCOORD0 - Uniforms.Vector[1].xy) / Uniforms.Vector[1].zw) * Uniforms.Vector[2].zw));
            vec4 _2086 = clamp(((((_2061 * Uniforms.Vector[0].x) * _2071) + (_2061 * Uniforms.Vector[0].y)) + (_2071 * Uniforms.Vector[0].z)) + vec4(Uniforms.Vector[0].w), vec4(0.0), vec4(1.0));
            vec3 _2087 = _2086.xyz;
            vec3 _2089 = vec3(_2086.w);
            bvec3 _3433 = isnan(_2087);
            bvec3 _3434 = isnan(_2089);
            vec3 _3435 = min(_2087, _2089);
            vec3 _3436 = vec3(_3433.x ? _2089.x : _3435.x, _3433.y ? _2089.y : _3435.y, _3433.z ? _2089.z : _3435.z);
            vec3 _2090 = vec3(_3434.x ? _2087.x : _3436.x, _3434.y ? _2087.y : _3436.y, _3434.z ? _2087.z : _3436.z);
            _2670 = vec4(_2090.x, _2090.y, _2090.z, _2086.w);
            break;
        }
        if (Uniforms.Integer4[0].x == (-1))
        {
            float _2095 = _195.w;
            vec3 _2103;
            if (_2095 > 0.0)
            {
                _2103 = _195.xyz / vec3(_2095);
            }
            else
            {
                _2103 = vec3(0.0);
            }
            vec4 _2107 = vec4(_2103, _2095);
            vec4 _2133 = clamp(vec4(dot(Uniforms.Vector[0], _2107) + Uniforms.Vector[4].x, dot(Uniforms.Vector[1], _2107) + Uniforms.Vector[4].y, dot(Uniforms.Vector[2], _2107) + Uniforms.Vector[4].z, dot(Uniforms.Vector[3], _2107) + Uniforms.Vector[4].w), vec4(0.0), vec4(1.0));
            float _2135 = _2133.w;
            _2670 = vec4(_2133.xyz * _2135, _2135);
            break;
        }
        if (Uniforms.Integer4[0].x == (-3))
        {
            float _2144 = _195.w;
            vec3 _2152;
            if (_2144 > 0.0)
            {
                _2152 = _195.xyz / vec3(_2144);
            }
            else
            {
                _2152 = vec3(0.0);
            }
            vec4 _2202 = texture(SPIRV_Cross_CombinedTexture1Sampler0, vec2((floor((clamp(_2144, 0.0, 1.0) * 255.0) + 0.5) + 0.5) * 0.00390625, 0.5));
            float _2203 = _2202.w;
            _2670 = vec4(vec4(texture(SPIRV_Cross_CombinedTexture1Sampler0, vec2((floor((clamp(_2152.x, 0.0, 1.0) * 255.0) + 0.5) + 0.5) * 0.00390625, 0.5)).x, texture(SPIRV_Cross_CombinedTexture1Sampler0, vec2((floor((clamp(_2152.y, 0.0, 1.0) * 255.0) + 0.5) + 0.5) * 0.00390625, 0.5)).y, texture(SPIRV_Cross_CombinedTexture1Sampler0, vec2((floor((clamp(_2152.z, 0.0, 1.0) * 255.0) + 0.5) + 0.5) * 0.00390625, 0.5)).z, _2203).xyz * _2203, _2203);
            break;
        }
        uint _2211 = uint(Uniforms.Integer4[0].x);
        if (_2211 == 0u)
        {
            uint _2220 = uint(in_var_COLOR1.x + 0.5);
            if (_2220 == 0u)
            {
                float _2224 = 1.0 - in_var_COLOR1.y;
                float _2227 = _195.x;
                float _2231 = _195.y;
                float _2232 = (0.715200006961822509765625 - (0.715200006961822509765625 * _2224)) * _2231;
                float _2236 = _195.z;
                float _2237 = (0.072200000286102294921875 - (0.072200000286102294921875 * _2224)) * _2236;
                float _2241 = (0.2125999927520751953125 - (0.2125999927520751953125 * _2224)) * _2227;
                _2670 = vec4((((0.2125999927520751953125 + (0.7874000072479248046875 * _2224)) * _2227) + _2232) + _2237, (_2241 + ((0.715200006961822509765625 + (0.284799993038177490234375 * _2224)) * _2231)) + _2237, (_2241 + _2232) + ((0.072200000286102294921875 + (0.927799999713897705078125 * _2224)) * _2236), _195.w);
                break;
            }
            if (_2220 == 5u)
            {
                _2670 = _195 * in_var_COLOR1.y;
                break;
            }
            float _2258 = _195.w;
            vec4 _2447;
            if (_2258 > 0.0)
            {
                vec3 _2264 = _195.xyz / vec3(_2258);
                float _2265 = _2264.x;
                float _2266 = _2264.y;
                float _2267 = _2264.z;
                vec4 _2439;
                switch (_2220)
                {
                    case 0u:
                    {
                        float _2413 = 1.0 - in_var_COLOR1.y;
                        float _2419 = (0.715200006961822509765625 - (0.715200006961822509765625 * _2413)) * _2266;
                        float _2423 = (0.072200000286102294921875 - (0.072200000286102294921875 * _2413)) * _2267;
                        float _2427 = (0.2125999927520751953125 - (0.2125999927520751953125 * _2413)) * _2265;
                        _2439 = vec4((((0.2125999927520751953125 + (0.7874000072479248046875 * _2413)) * _2265) + _2419) + _2423, (_2427 + ((0.715200006961822509765625 + (0.284799993038177490234375 * _2413)) * _2266)) + _2423, (_2427 + _2419) + ((0.072200000286102294921875 + (0.927799999713897705078125 * _2413)) * _2267), 1.0);
                        break;
                    }
                    case 1u:
                    {
                        float _2378 = 1.0 - in_var_COLOR1.y;
                        _2439 = vec4((((0.39300000667572021484375 + (0.60699999332427978515625 * _2378)) * _2265) + ((0.768999993801116943359375 - (0.768999993801116943359375 * _2378)) * _2266)) + ((0.18899999558925628662109375 - (0.18899999558925628662109375 * _2378)) * _2267), (((0.3490000069141387939453125 - (0.3490000069141387939453125 * _2378)) * _2265) + ((0.68599998950958251953125 + (0.31400001049041748046875 * _2378)) * _2266)) + ((0.16799999773502349853515625 - (0.16799999773502349853515625 * _2378)) * _2267), (((0.272000014781951904296875 - (0.272000014781951904296875 * _2378)) * _2265) + ((0.533999979496002197265625 - (0.533999979496002197265625 * _2378)) * _2266)) + ((0.13099999725818634033203125 + (0.869000017642974853515625 * _2378)) * _2267), 1.0);
                        break;
                    }
                    case 2u:
                    {
                        float _2358 = (0.714999973773956298828125 - (0.714999973773956298828125 * in_var_COLOR1.y)) * _2266;
                        float _2362 = (0.0719999969005584716796875 - (0.0719999969005584716796875 * in_var_COLOR1.y)) * _2267;
                        float _2366 = (0.212999999523162841796875 - (0.212999999523162841796875 * in_var_COLOR1.y)) * _2265;
                        _2439 = vec4((((0.212999999523162841796875 + (0.787000000476837158203125 * in_var_COLOR1.y)) * _2265) + _2358) + _2362, (_2366 + ((0.714999973773956298828125 + (0.2849999964237213134765625 * in_var_COLOR1.y)) * _2266)) + _2362, (_2366 + _2358) + ((0.0719999969005584716796875 + (0.927999973297119140625 * in_var_COLOR1.y)) * _2267), 1.0);
                        break;
                    }
                    case 3u:
                    {
                        float _2305 = in_var_COLOR1.y * 0.0174532942473888397216796875;
                        float _2306 = cos(_2305);
                        float _2307 = sin(_2305);
                        float _2314 = 0.714999973773956298828125 - (_2306 * 0.714999973773956298828125);
                        float _2315 = _2307 * 0.714999973773956298828125;
                        float _2320 = 0.0719999969005584716796875 - (_2306 * 0.0719999969005584716796875);
                        float _2326 = 0.212999999523162841796875 - (_2306 * 0.212999999523162841796875);
                        _2439 = vec4(((_2265 * ((0.212999999523162841796875 + (_2306 * 0.787000000476837158203125)) - (_2307 * 0.212999999523162841796875))) + (_2266 * (_2314 - _2315))) + (_2267 * (_2320 + (_2307 * 0.927999973297119140625))), ((_2265 * (_2326 + (_2307 * 0.14300000667572021484375))) + (_2266 * ((0.714999973773956298828125 + (_2306 * 0.2849999964237213134765625)) + (_2307 * 0.14000000059604644775390625)))) + (_2267 * (_2320 - (_2307 * 0.28299999237060546875))), ((_2265 * (_2326 - (_2307 * 0.787000000476837158203125))) + (_2266 * (_2314 + _2315))) + (_2267 * ((0.0719999969005584716796875 + (_2306 * 0.927999973297119140625)) + (_2307 * 0.0719999969005584716796875))), 1.0);
                        break;
                    }
                    case 4u:
                    {
                        float _2293 = 1.0 - in_var_COLOR1.y;
                        _2439 = vec4(((1.0 - _2265) * in_var_COLOR1.y) + (_2265 * _2293), ((1.0 - _2266) * in_var_COLOR1.y) + (_2266 * _2293), ((1.0 - _2267) * in_var_COLOR1.y) + (_2267 * _2293), 1.0);
                        break;
                    }
                    case 6u:
                    {
                        _2439 = vec4(_2265 * in_var_COLOR1.y, _2266 * in_var_COLOR1.y, _2267 * in_var_COLOR1.y, 1.0);
                        break;
                    }
                    case 7u:
                    {
                        _2439 = vec4(((_2265 - 0.5) * in_var_COLOR1.y) + 0.5, ((_2266 - 0.5) * in_var_COLOR1.y) + 0.5, ((_2267 - 0.5) * in_var_COLOR1.y) + 0.5, 1.0);
                        break;
                    }
                    default:
                    {
                        _2439 = vec4(_2265, _2266, _2267, 1.0);
                        break;
                    }
                }
                _2447 = vec4(clamp(_2439.xyz, vec3(0.0), vec3(1.0)) * _2258, _2258);
            }
            else
            {
                _2447 = _195;
            }
            _2670 = _2447;
            break;
        }
        float _2448 = _195.w;
        vec4 _2669;
        if (_2448 > 0.0)
        {
            float _2456;
            vec3 _2459;
            _2456 = _2448;
            _2459 = _195.xyz / vec3(_2448);
            float _2457;
            vec3 _2460;
            SPIRV_CROSS_LOOP
            for (uint _2461 = 0u; _2461 < _2211; _2456 = _2457, _2459 = _2460, _2461++)
            {
                uint _2466 = _2461 >> 1u;
                vec2 _2476;
                if ((_2461 & 1u) != 0u)
                {
                    _2476 = Uniforms.Vector[_2466].zw;
                }
                else
                {
                    _2476 = Uniforms.Vector[_2466].xy;
                }
                uint _2479 = uint(_2476.x + 0.5);
                if (_2479 == 5u)
                {
                    _2457 = clamp(_2456 * _2476.y, 0.0, 1.0);
                    _2460 = _2459;
                }
                else
                {
                    vec4 _2659;
                    switch (_2479)
                    {
                        case 0u:
                        {
                            float _2633 = 1.0 - _2476.y;
                            float _2639 = (0.715200006961822509765625 - (0.715200006961822509765625 * _2633)) * _2459.y;
                            float _2643 = (0.072200000286102294921875 - (0.072200000286102294921875 * _2633)) * _2459.z;
                            float _2647 = (0.2125999927520751953125 - (0.2125999927520751953125 * _2633)) * _2459.x;
                            _2659 = vec4((((0.2125999927520751953125 + (0.7874000072479248046875 * _2633)) * _2459.x) + _2639) + _2643, (_2647 + ((0.715200006961822509765625 + (0.284799993038177490234375 * _2633)) * _2459.y)) + _2643, (_2647 + _2639) + ((0.072200000286102294921875 + (0.927799999713897705078125 * _2633)) * _2459.z), 1.0);
                            break;
                        }
                        case 1u:
                        {
                            float _2598 = 1.0 - _2476.y;
                            _2659 = vec4((((0.39300000667572021484375 + (0.60699999332427978515625 * _2598)) * _2459.x) + ((0.768999993801116943359375 - (0.768999993801116943359375 * _2598)) * _2459.y)) + ((0.18899999558925628662109375 - (0.18899999558925628662109375 * _2598)) * _2459.z), (((0.3490000069141387939453125 - (0.3490000069141387939453125 * _2598)) * _2459.x) + ((0.68599998950958251953125 + (0.31400001049041748046875 * _2598)) * _2459.y)) + ((0.16799999773502349853515625 - (0.16799999773502349853515625 * _2598)) * _2459.z), (((0.272000014781951904296875 - (0.272000014781951904296875 * _2598)) * _2459.x) + ((0.533999979496002197265625 - (0.533999979496002197265625 * _2598)) * _2459.y)) + ((0.13099999725818634033203125 + (0.869000017642974853515625 * _2598)) * _2459.z), 1.0);
                            break;
                        }
                        case 2u:
                        {
                            float _2578 = (0.714999973773956298828125 - (0.714999973773956298828125 * _2476.y)) * _2459.y;
                            float _2582 = (0.0719999969005584716796875 - (0.0719999969005584716796875 * _2476.y)) * _2459.z;
                            float _2586 = (0.212999999523162841796875 - (0.212999999523162841796875 * _2476.y)) * _2459.x;
                            _2659 = vec4((((0.212999999523162841796875 + (0.787000000476837158203125 * _2476.y)) * _2459.x) + _2578) + _2582, (_2586 + ((0.714999973773956298828125 + (0.2849999964237213134765625 * _2476.y)) * _2459.y)) + _2582, (_2586 + _2578) + ((0.0719999969005584716796875 + (0.927999973297119140625 * _2476.y)) * _2459.z), 1.0);
                            break;
                        }
                        case 3u:
                        {
                            float _2525 = _2476.y * 0.0174532942473888397216796875;
                            float _2526 = cos(_2525);
                            float _2527 = sin(_2525);
                            float _2534 = 0.714999973773956298828125 - (_2526 * 0.714999973773956298828125);
                            float _2535 = _2527 * 0.714999973773956298828125;
                            float _2540 = 0.0719999969005584716796875 - (_2526 * 0.0719999969005584716796875);
                            float _2546 = 0.212999999523162841796875 - (_2526 * 0.212999999523162841796875);
                            _2659 = vec4(((_2459.x * ((0.212999999523162841796875 + (_2526 * 0.787000000476837158203125)) - (_2527 * 0.212999999523162841796875))) + (_2459.y * (_2534 - _2535))) + (_2459.z * (_2540 + (_2527 * 0.927999973297119140625))), ((_2459.x * (_2546 + (_2527 * 0.14300000667572021484375))) + (_2459.y * ((0.714999973773956298828125 + (_2526 * 0.2849999964237213134765625)) + (_2527 * 0.14000000059604644775390625)))) + (_2459.z * (_2540 - (_2527 * 0.28299999237060546875))), ((_2459.x * (_2546 - (_2527 * 0.787000000476837158203125))) + (_2459.y * (_2534 + _2535))) + (_2459.z * ((0.0719999969005584716796875 + (_2526 * 0.927999973297119140625)) + (_2527 * 0.0719999969005584716796875))), 1.0);
                            break;
                        }
                        case 4u:
                        {
                            float _2513 = 1.0 - _2476.y;
                            _2659 = vec4(((1.0 - _2459.x) * _2476.y) + (_2459.x * _2513), ((1.0 - _2459.y) * _2476.y) + (_2459.y * _2513), ((1.0 - _2459.z) * _2476.y) + (_2459.z * _2513), 1.0);
                            break;
                        }
                        case 6u:
                        {
                            _2659 = vec4(_2459.x * _2476.y, _2459.y * _2476.y, _2459.z * _2476.y, 1.0);
                            break;
                        }
                        case 7u:
                        {
                            _2659 = vec4(((_2459.x - 0.5) * _2476.y) + 0.5, ((_2459.y - 0.5) * _2476.y) + 0.5, ((_2459.z - 0.5) * _2476.y) + 0.5, 1.0);
                            break;
                        }
                        default:
                        {
                            _2659 = vec4(_2459, 1.0);
                            break;
                        }
                    }
                    _2457 = _2456;
                    _2460 = clamp(_2659.xyz, vec3(0.0), vec3(1.0));
                }
            }
            _2669 = vec4(_2459 * _2456, _2456);
        }
        else
        {
            _2669 = _195;
        }
        _2670 = _2669;
        break;
    } while(false);
    vec4 _2672;
    _2672 = _2670;
    vec4 _2673;
    for (uint _2675 = 0u; _2675 < uint(Uniforms.ClipData.x); _2672 = _2673, _2675++)
    {
        vec2 _2692 = vec4(_185, _185, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[2].x, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[3].x).zw;
        vec4 _2697 = vec4(spvWorkaroundRowMajor(Uniforms.Clip[_2675])[0].y, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[1].y, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[2].y, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[3].y);
        vec4 _2699 = floor(_2697 * vec4(1.52587890625e-05));
        vec4 _2702 = floor(_2697 - (_2699 * 65536.0));
        bool _2704 = spvWorkaroundRowMajor(Uniforms.Clip[_2675])[2].w != 0.0;
        vec2 _2725 = (((vec4(spvWorkaroundRowMajor(Uniforms.Clip[_2675])[0].z, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[1].z, _185, _185).xy * in_var_TEXCOORD1.x) + (vec4(_185, _185, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[2].z, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[3].z).zw * in_var_TEXCOORD1.y)) + vec4(spvWorkaroundRowMajor(Uniforms.Clip[_2675])[0].w, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[1].w, _185, _185).xy) - vec4(spvWorkaroundRowMajor(Uniforms.Clip[_2675])[0].x, spvWorkaroundRowMajor(Uniforms.Clip[_2675])[1].x, _185, _185).xy;
        float _3375;
        if (any(greaterThan(_2699 * _2702, vec4(0.0))))
        {
            float _3368;
            do
            {
                vec2 _2758 = _2692 * 0.5;
                float _2759 = _2758.x;
                float _2760 = -_2759;
                float _2761 = _2699.x;
                float _2762 = _2760 + _2761;
                float _2763 = _2758.y;
                float _2764 = -_2763;
                float _2765 = _2702.x;
                float _2766 = _2764 + _2765;
                vec2 _2768 = _2725 - vec2(_2762, _2766);
                bool _2775;
                if ((_2761 * _2765) > 0.0)
                {
                    _2775 = _2725.x < _2762;
                }
                else
                {
                    _2775 = false;
                }
                bool _2780;
                if (_2775)
                {
                    _2780 = _2725.y <= _2766;
                }
                else
                {
                    _2780 = false;
                }
                if (_2780)
                {
                    vec2 _2783 = vec2(_2761, _2765);
                    float _2911;
                    do
                    {
                        if (abs(_2761 - _2765) < 0.100000001490116119384765625)
                        {
                            _2911 = length(_2768) - _2761;
                            break;
                        }
                        vec2 _2793 = abs(_2768);
                        vec2 _2801;
                        vec2 _2802;
                        if (_2793.x > _2793.y)
                        {
                            _2801 = _2793.yx;
                            _2802 = _2783.yx;
                        }
                        else
                        {
                            _2801 = _2793;
                            _2802 = _2783;
                        }
                        float _2807 = (_2802.y * _2802.y) - (_2802.x * _2802.x);
                        float _2810 = (_2802.x * _2801.x) / _2807;
                        float _2813 = (_2802.y * _2801.y) / _2807;
                        float _2814 = _2810 * _2810;
                        float _2815 = _2813 * _2813;
                        float _2817 = (_2814 + _2815) - 1.0;
                        float _2818 = _2817 * 0.3333333432674407958984375;
                        float _2820 = (_2818 * _2818) * _2818;
                        float _2821 = _2814 * _2815;
                        float _2823 = _2820 + (_2821 * 2.0);
                        float _2824 = _2820 + _2821;
                        float _2826 = _2810 + (_2810 * _2815);
                        float _2897;
                        if (_2824 < 0.0)
                        {
                            float _2871 = acos(_2823 / _2820) * 0.3333333432674407958984375;
                            float _2872 = cos(_2871);
                            float _2874 = sin(_2871) * 1.73205077648162841796875;
                            float _2875 = _2817 * (-0.3333333432674407958984375);
                            float _2880 = sqrt((_2875 * ((_2872 + _2874) + 2.0)) + _2814);
                            float _2885 = sqrt((_2875 * ((_2872 - _2874) + 2.0)) + _2814);
                            _2897 = (((_2885 + (float(int(sign(_2807))) * _2880)) + (abs(_2826) / (_2880 * _2885))) - _2810) * 0.5;
                        }
                        else
                        {
                            float _2834 = ((2.0 * _2810) * _2813) * sqrt(_2824);
                            float _2835 = _2823 + _2834;
                            float _2841 = float(int(sign(_2835))) * pow(abs(_2835), 0.3333333432674407958984375);
                            float _2842 = _2823 - _2834;
                            float _2848 = float(int(sign(_2842))) * pow(abs(_2842), 0.3333333432674407958984375);
                            float _2854 = (((-_2841) - _2848) - (_2817 * 1.33333337306976318359375)) + (2.0 * _2814);
                            float _2856 = (_2841 - _2848) * 1.73205077648162841796875;
                            float _2860 = sqrt((_2854 * _2854) + (_2856 * _2856));
                            _2897 = (((_2856 / sqrt(_2860 - _2854)) + ((2.0 * _2826) / _2860)) - _2810) * 0.5;
                        }
                        float _2902 = _2802.y * sqrt(1.0 - (_2897 * _2897));
                        _2911 = length(vec2(_2802.x * _2897, _2902) - _2801) * float(int(sign(_2801.y - _2902)));
                        break;
                    } while(false);
                    _3368 = _2911;
                    break;
                }
                float _2912 = _2699.y;
                float _2913 = _2759 - _2912;
                float _2914 = _2702.y;
                float _2915 = _2764 + _2914;
                vec2 _2917 = _2725 - vec2(_2913, _2915);
                bool _2924;
                if ((_2912 * _2914) > 0.0)
                {
                    _2924 = _2725.x >= _2913;
                }
                else
                {
                    _2924 = false;
                }
                bool _2929;
                if (_2924)
                {
                    _2929 = _2725.y <= _2915;
                }
                else
                {
                    _2929 = false;
                }
                if (_2929)
                {
                    vec2 _2932 = vec2(_2912, _2914);
                    float _3060;
                    do
                    {
                        if (abs(_2912 - _2914) < 0.100000001490116119384765625)
                        {
                            _3060 = length(_2917) - _2912;
                            break;
                        }
                        vec2 _2942 = abs(_2917);
                        vec2 _2950;
                        vec2 _2951;
                        if (_2942.x > _2942.y)
                        {
                            _2950 = _2942.yx;
                            _2951 = _2932.yx;
                        }
                        else
                        {
                            _2950 = _2942;
                            _2951 = _2932;
                        }
                        float _2956 = (_2951.y * _2951.y) - (_2951.x * _2951.x);
                        float _2959 = (_2951.x * _2950.x) / _2956;
                        float _2962 = (_2951.y * _2950.y) / _2956;
                        float _2963 = _2959 * _2959;
                        float _2964 = _2962 * _2962;
                        float _2966 = (_2963 + _2964) - 1.0;
                        float _2967 = _2966 * 0.3333333432674407958984375;
                        float _2969 = (_2967 * _2967) * _2967;
                        float _2970 = _2963 * _2964;
                        float _2972 = _2969 + (_2970 * 2.0);
                        float _2973 = _2969 + _2970;
                        float _2975 = _2959 + (_2959 * _2964);
                        float _3046;
                        if (_2973 < 0.0)
                        {
                            float _3020 = acos(_2972 / _2969) * 0.3333333432674407958984375;
                            float _3021 = cos(_3020);
                            float _3023 = sin(_3020) * 1.73205077648162841796875;
                            float _3024 = _2966 * (-0.3333333432674407958984375);
                            float _3029 = sqrt((_3024 * ((_3021 + _3023) + 2.0)) + _2963);
                            float _3034 = sqrt((_3024 * ((_3021 - _3023) + 2.0)) + _2963);
                            _3046 = (((_3034 + (float(int(sign(_2956))) * _3029)) + (abs(_2975) / (_3029 * _3034))) - _2959) * 0.5;
                        }
                        else
                        {
                            float _2983 = ((2.0 * _2959) * _2962) * sqrt(_2973);
                            float _2984 = _2972 + _2983;
                            float _2990 = float(int(sign(_2984))) * pow(abs(_2984), 0.3333333432674407958984375);
                            float _2991 = _2972 - _2983;
                            float _2997 = float(int(sign(_2991))) * pow(abs(_2991), 0.3333333432674407958984375);
                            float _3003 = (((-_2990) - _2997) - (_2966 * 1.33333337306976318359375)) + (2.0 * _2963);
                            float _3005 = (_2990 - _2997) * 1.73205077648162841796875;
                            float _3009 = sqrt((_3003 * _3003) + (_3005 * _3005));
                            _3046 = (((_3005 / sqrt(_3009 - _3003)) + ((2.0 * _2975) / _3009)) - _2959) * 0.5;
                        }
                        float _3051 = _2951.y * sqrt(1.0 - (_3046 * _3046));
                        _3060 = length(vec2(_2951.x * _3046, _3051) - _2950) * float(int(sign(_2950.y - _3051)));
                        break;
                    } while(false);
                    _3368 = _3060;
                    break;
                }
                float _3061 = _2699.z;
                float _3062 = _2759 - _3061;
                float _3063 = _2702.z;
                float _3064 = _2763 - _3063;
                vec2 _3066 = _2725 - vec2(_3062, _3064);
                bool _3073;
                if ((_3061 * _3063) > 0.0)
                {
                    _3073 = _2725.x >= _3062;
                }
                else
                {
                    _3073 = false;
                }
                bool _3078;
                if (_3073)
                {
                    _3078 = _2725.y >= _3064;
                }
                else
                {
                    _3078 = false;
                }
                if (_3078)
                {
                    vec2 _3081 = vec2(_3061, _3063);
                    float _3209;
                    do
                    {
                        if (abs(_3061 - _3063) < 0.100000001490116119384765625)
                        {
                            _3209 = length(_3066) - _3061;
                            break;
                        }
                        vec2 _3091 = abs(_3066);
                        vec2 _3099;
                        vec2 _3100;
                        if (_3091.x > _3091.y)
                        {
                            _3099 = _3091.yx;
                            _3100 = _3081.yx;
                        }
                        else
                        {
                            _3099 = _3091;
                            _3100 = _3081;
                        }
                        float _3105 = (_3100.y * _3100.y) - (_3100.x * _3100.x);
                        float _3108 = (_3100.x * _3099.x) / _3105;
                        float _3111 = (_3100.y * _3099.y) / _3105;
                        float _3112 = _3108 * _3108;
                        float _3113 = _3111 * _3111;
                        float _3115 = (_3112 + _3113) - 1.0;
                        float _3116 = _3115 * 0.3333333432674407958984375;
                        float _3118 = (_3116 * _3116) * _3116;
                        float _3119 = _3112 * _3113;
                        float _3121 = _3118 + (_3119 * 2.0);
                        float _3122 = _3118 + _3119;
                        float _3124 = _3108 + (_3108 * _3113);
                        float _3195;
                        if (_3122 < 0.0)
                        {
                            float _3169 = acos(_3121 / _3118) * 0.3333333432674407958984375;
                            float _3170 = cos(_3169);
                            float _3172 = sin(_3169) * 1.73205077648162841796875;
                            float _3173 = _3115 * (-0.3333333432674407958984375);
                            float _3178 = sqrt((_3173 * ((_3170 + _3172) + 2.0)) + _3112);
                            float _3183 = sqrt((_3173 * ((_3170 - _3172) + 2.0)) + _3112);
                            _3195 = (((_3183 + (float(int(sign(_3105))) * _3178)) + (abs(_3124) / (_3178 * _3183))) - _3108) * 0.5;
                        }
                        else
                        {
                            float _3132 = ((2.0 * _3108) * _3111) * sqrt(_3122);
                            float _3133 = _3121 + _3132;
                            float _3139 = float(int(sign(_3133))) * pow(abs(_3133), 0.3333333432674407958984375);
                            float _3140 = _3121 - _3132;
                            float _3146 = float(int(sign(_3140))) * pow(abs(_3140), 0.3333333432674407958984375);
                            float _3152 = (((-_3139) - _3146) - (_3115 * 1.33333337306976318359375)) + (2.0 * _3112);
                            float _3154 = (_3139 - _3146) * 1.73205077648162841796875;
                            float _3158 = sqrt((_3152 * _3152) + (_3154 * _3154));
                            _3195 = (((_3154 / sqrt(_3158 - _3152)) + ((2.0 * _3124) / _3158)) - _3108) * 0.5;
                        }
                        float _3200 = _3100.y * sqrt(1.0 - (_3195 * _3195));
                        _3209 = length(vec2(_3100.x * _3195, _3200) - _3099) * float(int(sign(_3099.y - _3200)));
                        break;
                    } while(false);
                    _3368 = _3209;
                    break;
                }
                float _3210 = _2699.w;
                float _3211 = _2760 + _3210;
                float _3212 = _2702.w;
                float _3213 = _2763 - _3212;
                vec2 _3215 = _2725 - vec2(_3211, _3213);
                bool _3222;
                if ((_3210 * _3212) > 0.0)
                {
                    _3222 = _2725.x < _3211;
                }
                else
                {
                    _3222 = false;
                }
                bool _3227;
                if (_3222)
                {
                    _3227 = _2725.y > _3213;
                }
                else
                {
                    _3227 = false;
                }
                if (_3227)
                {
                    vec2 _3230 = vec2(_3210, _3212);
                    float _3358;
                    do
                    {
                        if (abs(_3210 - _3212) < 0.100000001490116119384765625)
                        {
                            _3358 = length(_3215) - _3210;
                            break;
                        }
                        vec2 _3240 = abs(_3215);
                        vec2 _3248;
                        vec2 _3249;
                        if (_3240.x > _3240.y)
                        {
                            _3248 = _3240.yx;
                            _3249 = _3230.yx;
                        }
                        else
                        {
                            _3248 = _3240;
                            _3249 = _3230;
                        }
                        float _3254 = (_3249.y * _3249.y) - (_3249.x * _3249.x);
                        float _3257 = (_3249.x * _3248.x) / _3254;
                        float _3260 = (_3249.y * _3248.y) / _3254;
                        float _3261 = _3257 * _3257;
                        float _3262 = _3260 * _3260;
                        float _3264 = (_3261 + _3262) - 1.0;
                        float _3265 = _3264 * 0.3333333432674407958984375;
                        float _3267 = (_3265 * _3265) * _3265;
                        float _3268 = _3261 * _3262;
                        float _3270 = _3267 + (_3268 * 2.0);
                        float _3271 = _3267 + _3268;
                        float _3273 = _3257 + (_3257 * _3262);
                        float _3344;
                        if (_3271 < 0.0)
                        {
                            float _3318 = acos(_3270 / _3267) * 0.3333333432674407958984375;
                            float _3319 = cos(_3318);
                            float _3321 = sin(_3318) * 1.73205077648162841796875;
                            float _3322 = _3264 * (-0.3333333432674407958984375);
                            float _3327 = sqrt((_3322 * ((_3319 + _3321) + 2.0)) + _3261);
                            float _3332 = sqrt((_3322 * ((_3319 - _3321) + 2.0)) + _3261);
                            _3344 = (((_3332 + (float(int(sign(_3254))) * _3327)) + (abs(_3273) / (_3327 * _3332))) - _3257) * 0.5;
                        }
                        else
                        {
                            float _3281 = ((2.0 * _3257) * _3260) * sqrt(_3271);
                            float _3282 = _3270 + _3281;
                            float _3288 = float(int(sign(_3282))) * pow(abs(_3282), 0.3333333432674407958984375);
                            float _3289 = _3270 - _3281;
                            float _3295 = float(int(sign(_3289))) * pow(abs(_3289), 0.3333333432674407958984375);
                            float _3301 = (((-_3288) - _3295) - (_3264 * 1.33333337306976318359375)) + (2.0 * _3261);
                            float _3303 = (_3288 - _3295) * 1.73205077648162841796875;
                            float _3307 = sqrt((_3301 * _3301) + (_3303 * _3303));
                            _3344 = (((_3303 / sqrt(_3307 - _3301)) + ((2.0 * _3273) / _3307)) - _3257) * 0.5;
                        }
                        float _3349 = _3249.y * sqrt(1.0 - (_3344 * _3344));
                        _3358 = length(vec2(_3249.x * _3344, _3349) - _3248) * float(int(sign(_3248.y - _3349)));
                        break;
                    } while(false);
                    _3368 = _3358;
                    break;
                }
                vec2 _3360 = abs(_2725) - _2758;
                float _3361 = _3360.x;
                float _3362 = _3360.y;
                float _3363 = isnan(_3362) ? _3361 : (isnan(_3361) ? _3362 : max(_3361, _3362));
                bvec2 _3448 = isnan(_3360);
                bvec2 _3449 = isnan(vec2(0.0));
                vec2 _3450 = max(_3360, vec2(0.0));
                vec2 _3451 = vec2(_3448.x ? vec2(0.0).x : _3450.x, _3448.y ? vec2(0.0).y : _3450.y);
                _3368 = (isnan(0.0) ? _3363 : (isnan(_3363) ? 0.0 : min(_3363, 0.0))) + length(vec2(_3449.x ? _3360.x : _3451.x, _3449.y ? _3360.y : _3451.y));
                break;
            } while(false);
            float _3370 = _3368 * (_2704 ? (-1.0) : 1.0);
            _3375 = clamp(0.5 - (_3370 / fwidth(_3370)), 0.0, 1.0);
        }
        else
        {
            vec2 _2732 = dFdx(_2725);
            vec2 _2733 = dFdy(_2725);
            vec2 _2736 = (_2732 * _2732) + (_2733 * _2733);
            bvec2 _3453 = isnan(_2736);
            bvec2 _3454 = isnan(vec2(9.9999996826552253889678874634872e-21));
            vec2 _3455 = max(_2736, vec2(9.9999996826552253889678874634872e-21));
            vec2 _3456 = vec2(_3453.x ? vec2(9.9999996826552253889678874634872e-21).x : _3455.x, _3453.y ? vec2(9.9999996826552253889678874634872e-21).y : _3455.y);
            vec2 _2738 = inversesqrt(vec2(_3454.x ? _2736.x : _3456.x, _3454.y ? _2736.y : _3456.y));
            vec2 _2739 = _2725 * _2738;
            vec2 _2741 = (_2692 * 0.5) * _2738;
            vec2 _2742 = _2739 + vec2(0.5);
            bvec2 _3458 = isnan(_2742);
            bvec2 _3459 = isnan(_2741);
            vec2 _3460 = min(_2742, _2741);
            vec2 _3461 = vec2(_3458.x ? _2741.x : _3460.x, _3458.y ? _2741.y : _3460.y);
            vec2 _2744 = _2739 - vec2(0.5);
            vec2 _2745 = -_2741;
            bvec2 _3463 = isnan(_2744);
            bvec2 _3464 = isnan(_2745);
            vec2 _3465 = max(_2744, _2745);
            vec2 _3466 = vec2(_3463.x ? _2745.x : _3465.x, _3463.y ? _2745.y : _3465.y);
            vec2 _2748 = clamp(vec2(_3459.x ? _2742.x : _3461.x, _3459.y ? _2742.y : _3461.y) - vec2(_3464.x ? _2744.x : _3466.x, _3464.y ? _2744.y : _3466.y), vec2(0.0), vec2(1.0));
            float _2751 = _2748.x * _2748.y;
            float _2755;
            if (_2704)
            {
                _2755 = 1.0 - _2751;
            }
            else
            {
                _2755 = _2751;
            }
            _3375 = _2755;
        }
        _2673 = vec4(_2672.xyz * _3375, _2672.w * _3375);
    }
    out_var_SV_Target = _2672;
}

)GLSL";