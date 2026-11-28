// Generated shader header for filter_blur_fs
// Generated from: filter_blur.glsl

#pragma once

static const char* filter_blur_fs_source = R"GLSL(#version 420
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

float _75;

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

layout(location = 0) in vec4 in_var_COLOR0;
layout(location = 1) in vec2 in_var_TEXCOORD0;
layout(location = 2) in vec2 in_var_TEXCOORD1;
layout(location = 0) out vec4 out_var_SV_Target;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    vec4 _302;
    if (Uniforms.Integer4[0].y != 0)
    {
        bvec4 _184 = bvec4(Uniforms.Integer4[0].z == 1);
        vec4 _185 = vec4(_184.x ? vec4(1.0, 0.0, 0.0, 0.0).x : vec4(0.0, 0.0, 0.0, 1.0).x, _184.y ? vec4(1.0, 0.0, 0.0, 0.0).y : vec4(0.0, 0.0, 0.0, 1.0).y, _184.z ? vec4(1.0, 0.0, 0.0, 0.0).z : vec4(0.0, 0.0, 0.0, 1.0).z, _184.w ? vec4(1.0, 0.0, 0.0, 0.0).w : vec4(0.0, 0.0, 0.0, 1.0).w);
        vec2 _192 = vec2(Uniforms.Scalar4[0].x, Uniforms.Scalar4[0].y);
        vec2 _197 = vec2(Uniforms.Scalar4[0].z, Uniforms.Scalar4[0].w);
        vec2 _202 = vec2(Uniforms.Scalar4[1].x, Uniforms.Scalar4[1].y);
        vec2 _207 = vec2(Uniforms.Scalar4[1].z, Uniforms.Scalar4[1].w);
        float _300;
        do
        {
            if (Uniforms.Integer4[0].w <= 0)
            {
                vec2 _213 = in_var_TEXCOORD0 + _197;
                float _214 = _213.x;
                bool _220;
                if (_214 >= 0.0)
                {
                    _220 = _213.y >= 0.0;
                }
                else
                {
                    _220 = false;
                }
                bool _224;
                if (_220)
                {
                    _224 = _214 <= Uniforms.Scalar4[1].x;
                }
                else
                {
                    _224 = false;
                }
                bool _229;
                if (_224)
                {
                    _229 = _213.y <= Uniforms.Scalar4[1].y;
                }
                else
                {
                    _229 = false;
                }
                if (_229)
                {
                    _300 = dot(texture(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_213, _207, _202 - _207)), _185);
                    break;
                }
                _300 = 0.0;
                break;
            }
            float _240;
            float _243;
            _240 = 0.0;
            _243 = 0.0;
            float _241;
            float _244;
            SPIRV_CROSS_LOOP
            for (int _245 = 0; _245 < Uniforms.Integer4[0].w; _240 = _241, _243 = _244, _245++)
            {
                int _250 = _245 >> 1;
                vec2 _260;
                if ((_245 & 1) != 0)
                {
                    _260 = Uniforms.Vector[_250].zw;
                }
                else
                {
                    _260 = Uniforms.Vector[_250].xy;
                }
                vec2 _264 = (in_var_TEXCOORD0 + _197) + (_192 * _260.x);
                float _265 = _264.x;
                bool _271;
                if (_265 >= 0.0)
                {
                    _271 = _264.y >= 0.0;
                }
                else
                {
                    _271 = false;
                }
                bool _275;
                if (_271)
                {
                    _275 = _265 <= Uniforms.Scalar4[1].x;
                }
                else
                {
                    _275 = false;
                }
                bool _280;
                if (_275)
                {
                    _280 = _264.y <= Uniforms.Scalar4[1].y;
                }
                else
                {
                    _280 = false;
                }
                if (_280)
                {
                    _241 = _240 + (dot(texture(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_264, _207, _202 - _207)), _185) * _260.y);
                    _244 = _243 + _260.y;
                }
                else
                {
                    _241 = _240;
                    _244 = _243;
                }
            }
            float _299;
            if (_243 > 0.0)
            {
                _299 = _240 / _243;
            }
            else
            {
                _299 = 0.0;
            }
            _300 = _299;
            break;
        } while(false);
        _302 = vec4(_300);
    }
    else
    {
        vec2 _91 = vec2(Uniforms.Scalar4[0].x, Uniforms.Scalar4[0].y);
        vec2 _96 = vec2(Uniforms.Scalar4[0].z, Uniforms.Scalar4[0].w);
        vec2 _101 = vec2(Uniforms.Scalar4[1].x, Uniforms.Scalar4[1].y);
        vec2 _106 = vec2(Uniforms.Scalar4[1].z, Uniforms.Scalar4[1].w);
        vec4 _180;
        do
        {
            if (Uniforms.Integer4[0].w <= 0)
            {
                _180 = texture(SPIRV_Cross_CombinedTexture0Sampler0, clamp(in_var_TEXCOORD0 + _96, _106, _101 - _106));
                break;
            }
            vec4 _120;
            float _123;
            _120 = vec4(0.0);
            _123 = 0.0;
            vec4 _121;
            float _124;
            SPIRV_CROSS_LOOP
            for (int _125 = 0; _125 < Uniforms.Integer4[0].w; _120 = _121, _123 = _124, _125++)
            {
                int _130 = _125 >> 1;
                vec2 _140;
                if ((_125 & 1) != 0)
                {
                    _140 = Uniforms.Vector[_130].zw;
                }
                else
                {
                    _140 = Uniforms.Vector[_130].xy;
                }
                vec2 _144 = (in_var_TEXCOORD0 + _96) + (_91 * _140.x);
                float _145 = _144.x;
                bool _151;
                if (_145 >= 0.0)
                {
                    _151 = _144.y >= 0.0;
                }
                else
                {
                    _151 = false;
                }
                bool _155;
                if (_151)
                {
                    _155 = _145 <= Uniforms.Scalar4[1].x;
                }
                else
                {
                    _155 = false;
                }
                bool _160;
                if (_155)
                {
                    _160 = _144.y <= Uniforms.Scalar4[1].y;
                }
                else
                {
                    _160 = false;
                }
                if (_160)
                {
                    _121 = _120 + (texture(SPIRV_Cross_CombinedTexture0Sampler0, clamp(_144, _106, _101 - _106)) * _140.y);
                    _124 = _123 + _140.y;
                }
                else
                {
                    _121 = _120;
                    _124 = _123;
                }
            }
            vec4 _179;
            if (_123 > 0.0)
            {
                _179 = _120 / vec4(_123);
            }
            else
            {
                _179 = vec4(0.0);
            }
            _180 = _179;
            break;
        } while(false);
        _302 = _180;
    }
    vec4 _309;
    if (Uniforms.Integer4[0].x == 1)
    {
        _309 = _302 * in_var_COLOR0;
    }
    else
    {
        _309 = _302;
    }
    vec4 _311;
    _311 = _309;
    vec4 _312;
    for (uint _314 = 0u; _314 < uint(Uniforms.ClipData.x); _311 = _312, _314++)
    {
        vec2 _331 = vec4(_75, _75, spvWorkaroundRowMajor(Uniforms.Clip[_314])[2].x, spvWorkaroundRowMajor(Uniforms.Clip[_314])[3].x).zw;
        vec4 _336 = vec4(spvWorkaroundRowMajor(Uniforms.Clip[_314])[0].y, spvWorkaroundRowMajor(Uniforms.Clip[_314])[1].y, spvWorkaroundRowMajor(Uniforms.Clip[_314])[2].y, spvWorkaroundRowMajor(Uniforms.Clip[_314])[3].y);
        vec4 _338 = floor(_336 * vec4(1.52587890625e-05));
        vec4 _341 = floor(_336 - (_338 * 65536.0));
        bool _343 = spvWorkaroundRowMajor(Uniforms.Clip[_314])[2].w != 0.0;
        vec2 _364 = (((vec4(spvWorkaroundRowMajor(Uniforms.Clip[_314])[0].z, spvWorkaroundRowMajor(Uniforms.Clip[_314])[1].z, _75, _75).xy * in_var_TEXCOORD1.x) + (vec4(_75, _75, spvWorkaroundRowMajor(Uniforms.Clip[_314])[2].z, spvWorkaroundRowMajor(Uniforms.Clip[_314])[3].z).zw * in_var_TEXCOORD1.y)) + vec4(spvWorkaroundRowMajor(Uniforms.Clip[_314])[0].w, spvWorkaroundRowMajor(Uniforms.Clip[_314])[1].w, _75, _75).xy) - vec4(spvWorkaroundRowMajor(Uniforms.Clip[_314])[0].x, spvWorkaroundRowMajor(Uniforms.Clip[_314])[1].x, _75, _75).xy;
        float _1014;
        if (any(greaterThan(_338 * _341, vec4(0.0))))
        {
            float _1007;
            do
            {
                vec2 _397 = _331 * 0.5;
                float _398 = _397.x;
                float _399 = -_398;
                float _400 = _338.x;
                float _401 = _399 + _400;
                float _402 = _397.y;
                float _403 = -_402;
                float _404 = _341.x;
                float _405 = _403 + _404;
                vec2 _407 = _364 - vec2(_401, _405);
                bool _414;
                if ((_400 * _404) > 0.0)
                {
                    _414 = _364.x < _401;
                }
                else
                {
                    _414 = false;
                }
                bool _419;
                if (_414)
                {
                    _419 = _364.y <= _405;
                }
                else
                {
                    _419 = false;
                }
                if (_419)
                {
                    vec2 _422 = vec2(_400, _404);
                    float _550;
                    do
                    {
                        if (abs(_400 - _404) < 0.100000001490116119384765625)
                        {
                            _550 = length(_407) - _400;
                            break;
                        }
                        vec2 _432 = abs(_407);
                        vec2 _440;
                        vec2 _441;
                        if (_432.x > _432.y)
                        {
                            _440 = _432.yx;
                            _441 = _422.yx;
                        }
                        else
                        {
                            _440 = _432;
                            _441 = _422;
                        }
                        float _446 = (_441.y * _441.y) - (_441.x * _441.x);
                        float _449 = (_441.x * _440.x) / _446;
                        float _452 = (_441.y * _440.y) / _446;
                        float _453 = _449 * _449;
                        float _454 = _452 * _452;
                        float _456 = (_453 + _454) - 1.0;
                        float _457 = _456 * 0.3333333432674407958984375;
                        float _459 = (_457 * _457) * _457;
                        float _460 = _453 * _454;
                        float _462 = _459 + (_460 * 2.0);
                        float _463 = _459 + _460;
                        float _465 = _449 + (_449 * _454);
                        float _536;
                        if (_463 < 0.0)
                        {
                            float _510 = acos(_462 / _459) * 0.3333333432674407958984375;
                            float _511 = cos(_510);
                            float _513 = sin(_510) * 1.73205077648162841796875;
                            float _514 = _456 * (-0.3333333432674407958984375);
                            float _519 = sqrt((_514 * ((_511 + _513) + 2.0)) + _453);
                            float _524 = sqrt((_514 * ((_511 - _513) + 2.0)) + _453);
                            _536 = (((_524 + (float(int(sign(_446))) * _519)) + (abs(_465) / (_519 * _524))) - _449) * 0.5;
                        }
                        else
                        {
                            float _473 = ((2.0 * _449) * _452) * sqrt(_463);
                            float _474 = _462 + _473;
                            float _480 = float(int(sign(_474))) * pow(abs(_474), 0.3333333432674407958984375);
                            float _481 = _462 - _473;
                            float _487 = float(int(sign(_481))) * pow(abs(_481), 0.3333333432674407958984375);
                            float _493 = (((-_480) - _487) - (_456 * 1.33333337306976318359375)) + (2.0 * _453);
                            float _495 = (_480 - _487) * 1.73205077648162841796875;
                            float _499 = sqrt((_493 * _493) + (_495 * _495));
                            _536 = (((_495 / sqrt(_499 - _493)) + ((2.0 * _465) / _499)) - _449) * 0.5;
                        }
                        float _541 = _441.y * sqrt(1.0 - (_536 * _536));
                        _550 = length(vec2(_441.x * _536, _541) - _440) * float(int(sign(_440.y - _541)));
                        break;
                    } while(false);
                    _1007 = _550;
                    break;
                }
                float _551 = _338.y;
                float _552 = _398 - _551;
                float _553 = _341.y;
                float _554 = _403 + _553;
                vec2 _556 = _364 - vec2(_552, _554);
                bool _563;
                if ((_551 * _553) > 0.0)
                {
                    _563 = _364.x >= _552;
                }
                else
                {
                    _563 = false;
                }
                bool _568;
                if (_563)
                {
                    _568 = _364.y <= _554;
                }
                else
                {
                    _568 = false;
                }
                if (_568)
                {
                    vec2 _571 = vec2(_551, _553);
                    float _699;
                    do
                    {
                        if (abs(_551 - _553) < 0.100000001490116119384765625)
                        {
                            _699 = length(_556) - _551;
                            break;
                        }
                        vec2 _581 = abs(_556);
                        vec2 _589;
                        vec2 _590;
                        if (_581.x > _581.y)
                        {
                            _589 = _581.yx;
                            _590 = _571.yx;
                        }
                        else
                        {
                            _589 = _581;
                            _590 = _571;
                        }
                        float _595 = (_590.y * _590.y) - (_590.x * _590.x);
                        float _598 = (_590.x * _589.x) / _595;
                        float _601 = (_590.y * _589.y) / _595;
                        float _602 = _598 * _598;
                        float _603 = _601 * _601;
                        float _605 = (_602 + _603) - 1.0;
                        float _606 = _605 * 0.3333333432674407958984375;
                        float _608 = (_606 * _606) * _606;
                        float _609 = _602 * _603;
                        float _611 = _608 + (_609 * 2.0);
                        float _612 = _608 + _609;
                        float _614 = _598 + (_598 * _603);
                        float _685;
                        if (_612 < 0.0)
                        {
                            float _659 = acos(_611 / _608) * 0.3333333432674407958984375;
                            float _660 = cos(_659);
                            float _662 = sin(_659) * 1.73205077648162841796875;
                            float _663 = _605 * (-0.3333333432674407958984375);
                            float _668 = sqrt((_663 * ((_660 + _662) + 2.0)) + _602);
                            float _673 = sqrt((_663 * ((_660 - _662) + 2.0)) + _602);
                            _685 = (((_673 + (float(int(sign(_595))) * _668)) + (abs(_614) / (_668 * _673))) - _598) * 0.5;
                        }
                        else
                        {
                            float _622 = ((2.0 * _598) * _601) * sqrt(_612);
                            float _623 = _611 + _622;
                            float _629 = float(int(sign(_623))) * pow(abs(_623), 0.3333333432674407958984375);
                            float _630 = _611 - _622;
                            float _636 = float(int(sign(_630))) * pow(abs(_630), 0.3333333432674407958984375);
                            float _642 = (((-_629) - _636) - (_605 * 1.33333337306976318359375)) + (2.0 * _602);
                            float _644 = (_629 - _636) * 1.73205077648162841796875;
                            float _648 = sqrt((_642 * _642) + (_644 * _644));
                            _685 = (((_644 / sqrt(_648 - _642)) + ((2.0 * _614) / _648)) - _598) * 0.5;
                        }
                        float _690 = _590.y * sqrt(1.0 - (_685 * _685));
                        _699 = length(vec2(_590.x * _685, _690) - _589) * float(int(sign(_589.y - _690)));
                        break;
                    } while(false);
                    _1007 = _699;
                    break;
                }
                float _700 = _338.z;
                float _701 = _398 - _700;
                float _702 = _341.z;
                float _703 = _402 - _702;
                vec2 _705 = _364 - vec2(_701, _703);
                bool _712;
                if ((_700 * _702) > 0.0)
                {
                    _712 = _364.x >= _701;
                }
                else
                {
                    _712 = false;
                }
                bool _717;
                if (_712)
                {
                    _717 = _364.y >= _703;
                }
                else
                {
                    _717 = false;
                }
                if (_717)
                {
                    vec2 _720 = vec2(_700, _702);
                    float _848;
                    do
                    {
                        if (abs(_700 - _702) < 0.100000001490116119384765625)
                        {
                            _848 = length(_705) - _700;
                            break;
                        }
                        vec2 _730 = abs(_705);
                        vec2 _738;
                        vec2 _739;
                        if (_730.x > _730.y)
                        {
                            _738 = _730.yx;
                            _739 = _720.yx;
                        }
                        else
                        {
                            _738 = _730;
                            _739 = _720;
                        }
                        float _744 = (_739.y * _739.y) - (_739.x * _739.x);
                        float _747 = (_739.x * _738.x) / _744;
                        float _750 = (_739.y * _738.y) / _744;
                        float _751 = _747 * _747;
                        float _752 = _750 * _750;
                        float _754 = (_751 + _752) - 1.0;
                        float _755 = _754 * 0.3333333432674407958984375;
                        float _757 = (_755 * _755) * _755;
                        float _758 = _751 * _752;
                        float _760 = _757 + (_758 * 2.0);
                        float _761 = _757 + _758;
                        float _763 = _747 + (_747 * _752);
                        float _834;
                        if (_761 < 0.0)
                        {
                            float _808 = acos(_760 / _757) * 0.3333333432674407958984375;
                            float _809 = cos(_808);
                            float _811 = sin(_808) * 1.73205077648162841796875;
                            float _812 = _754 * (-0.3333333432674407958984375);
                            float _817 = sqrt((_812 * ((_809 + _811) + 2.0)) + _751);
                            float _822 = sqrt((_812 * ((_809 - _811) + 2.0)) + _751);
                            _834 = (((_822 + (float(int(sign(_744))) * _817)) + (abs(_763) / (_817 * _822))) - _747) * 0.5;
                        }
                        else
                        {
                            float _771 = ((2.0 * _747) * _750) * sqrt(_761);
                            float _772 = _760 + _771;
                            float _778 = float(int(sign(_772))) * pow(abs(_772), 0.3333333432674407958984375);
                            float _779 = _760 - _771;
                            float _785 = float(int(sign(_779))) * pow(abs(_779), 0.3333333432674407958984375);
                            float _791 = (((-_778) - _785) - (_754 * 1.33333337306976318359375)) + (2.0 * _751);
                            float _793 = (_778 - _785) * 1.73205077648162841796875;
                            float _797 = sqrt((_791 * _791) + (_793 * _793));
                            _834 = (((_793 / sqrt(_797 - _791)) + ((2.0 * _763) / _797)) - _747) * 0.5;
                        }
                        float _839 = _739.y * sqrt(1.0 - (_834 * _834));
                        _848 = length(vec2(_739.x * _834, _839) - _738) * float(int(sign(_738.y - _839)));
                        break;
                    } while(false);
                    _1007 = _848;
                    break;
                }
                float _849 = _338.w;
                float _850 = _399 + _849;
                float _851 = _341.w;
                float _852 = _402 - _851;
                vec2 _854 = _364 - vec2(_850, _852);
                bool _861;
                if ((_849 * _851) > 0.0)
                {
                    _861 = _364.x < _850;
                }
                else
                {
                    _861 = false;
                }
                bool _866;
                if (_861)
                {
                    _866 = _364.y > _852;
                }
                else
                {
                    _866 = false;
                }
                if (_866)
                {
                    vec2 _869 = vec2(_849, _851);
                    float _997;
                    do
                    {
                        if (abs(_849 - _851) < 0.100000001490116119384765625)
                        {
                            _997 = length(_854) - _849;
                            break;
                        }
                        vec2 _879 = abs(_854);
                        vec2 _887;
                        vec2 _888;
                        if (_879.x > _879.y)
                        {
                            _887 = _879.yx;
                            _888 = _869.yx;
                        }
                        else
                        {
                            _887 = _879;
                            _888 = _869;
                        }
                        float _893 = (_888.y * _888.y) - (_888.x * _888.x);
                        float _896 = (_888.x * _887.x) / _893;
                        float _899 = (_888.y * _887.y) / _893;
                        float _900 = _896 * _896;
                        float _901 = _899 * _899;
                        float _903 = (_900 + _901) - 1.0;
                        float _904 = _903 * 0.3333333432674407958984375;
                        float _906 = (_904 * _904) * _904;
                        float _907 = _900 * _901;
                        float _909 = _906 + (_907 * 2.0);
                        float _910 = _906 + _907;
                        float _912 = _896 + (_896 * _901);
                        float _983;
                        if (_910 < 0.0)
                        {
                            float _957 = acos(_909 / _906) * 0.3333333432674407958984375;
                            float _958 = cos(_957);
                            float _960 = sin(_957) * 1.73205077648162841796875;
                            float _961 = _903 * (-0.3333333432674407958984375);
                            float _966 = sqrt((_961 * ((_958 + _960) + 2.0)) + _900);
                            float _971 = sqrt((_961 * ((_958 - _960) + 2.0)) + _900);
                            _983 = (((_971 + (float(int(sign(_893))) * _966)) + (abs(_912) / (_966 * _971))) - _896) * 0.5;
                        }
                        else
                        {
                            float _920 = ((2.0 * _896) * _899) * sqrt(_910);
                            float _921 = _909 + _920;
                            float _927 = float(int(sign(_921))) * pow(abs(_921), 0.3333333432674407958984375);
                            float _928 = _909 - _920;
                            float _934 = float(int(sign(_928))) * pow(abs(_928), 0.3333333432674407958984375);
                            float _940 = (((-_927) - _934) - (_903 * 1.33333337306976318359375)) + (2.0 * _900);
                            float _942 = (_927 - _934) * 1.73205077648162841796875;
                            float _946 = sqrt((_940 * _940) + (_942 * _942));
                            _983 = (((_942 / sqrt(_946 - _940)) + ((2.0 * _912) / _946)) - _896) * 0.5;
                        }
                        float _988 = _888.y * sqrt(1.0 - (_983 * _983));
                        _997 = length(vec2(_888.x * _983, _988) - _887) * float(int(sign(_887.y - _988)));
                        break;
                    } while(false);
                    _1007 = _997;
                    break;
                }
                vec2 _999 = abs(_364) - _397;
                float _1000 = _999.x;
                float _1001 = _999.y;
                float _1002 = isnan(_1001) ? _1000 : (isnan(_1000) ? _1001 : max(_1000, _1001));
                bvec2 _1035 = isnan(_999);
                bvec2 _1036 = isnan(vec2(0.0));
                vec2 _1037 = max(_999, vec2(0.0));
                vec2 _1038 = vec2(_1035.x ? vec2(0.0).x : _1037.x, _1035.y ? vec2(0.0).y : _1037.y);
                _1007 = (isnan(0.0) ? _1002 : (isnan(_1002) ? 0.0 : min(_1002, 0.0))) + length(vec2(_1036.x ? _999.x : _1038.x, _1036.y ? _999.y : _1038.y));
                break;
            } while(false);
            float _1009 = _1007 * (_343 ? (-1.0) : 1.0);
            _1014 = clamp(0.5 - (_1009 / fwidth(_1009)), 0.0, 1.0);
        }
        else
        {
            vec2 _371 = dFdx(_364);
            vec2 _372 = dFdy(_364);
            vec2 _375 = (_371 * _371) + (_372 * _372);
            bvec2 _1040 = isnan(_375);
            bvec2 _1041 = isnan(vec2(9.9999996826552253889678874634872e-21));
            vec2 _1042 = max(_375, vec2(9.9999996826552253889678874634872e-21));
            vec2 _1043 = vec2(_1040.x ? vec2(9.9999996826552253889678874634872e-21).x : _1042.x, _1040.y ? vec2(9.9999996826552253889678874634872e-21).y : _1042.y);
            vec2 _377 = inversesqrt(vec2(_1041.x ? _375.x : _1043.x, _1041.y ? _375.y : _1043.y));
            vec2 _378 = _364 * _377;
            vec2 _380 = (_331 * 0.5) * _377;
            vec2 _381 = _378 + vec2(0.5);
            bvec2 _1045 = isnan(_381);
            bvec2 _1046 = isnan(_380);
            vec2 _1047 = min(_381, _380);
            vec2 _1048 = vec2(_1045.x ? _380.x : _1047.x, _1045.y ? _380.y : _1047.y);
            vec2 _383 = _378 - vec2(0.5);
            vec2 _384 = -_380;
            bvec2 _1050 = isnan(_383);
            bvec2 _1051 = isnan(_384);
            vec2 _1052 = max(_383, _384);
            vec2 _1053 = vec2(_1050.x ? _384.x : _1052.x, _1050.y ? _384.y : _1052.y);
            vec2 _387 = clamp(vec2(_1046.x ? _381.x : _1048.x, _1046.y ? _381.y : _1048.y) - vec2(_1051.x ? _383.x : _1053.x, _1051.y ? _383.y : _1053.y), vec2(0.0), vec2(1.0));
            float _390 = _387.x * _387.y;
            float _394;
            if (_343)
            {
                _394 = 1.0 - _390;
            }
            else
            {
                _394 = _390;
            }
            _1014 = _394;
        }
        _312 = vec4(_311.xyz * _1014, _311.w * _1014);
    }
    out_var_SV_Target = _311;
}

)GLSL";