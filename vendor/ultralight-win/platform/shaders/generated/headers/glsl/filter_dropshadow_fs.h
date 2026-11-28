// Generated shader header for filter_dropshadow_fs
// Generated from: filter_dropshadow.glsl

#pragma once

static const char* filter_dropshadow_fs_source = R"GLSL(#version 420

float _72;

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
layout(location = 0) out vec4 out_var_SV_Target;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    vec4 _104 = texture(SPIRV_Cross_CombinedTexture1Sampler0, Uniforms.Vector[1].xy + (((in_var_TEXCOORD0 - Uniforms.Vector[0].xy) / Uniforms.Vector[0].zw) * Uniforms.Vector[1].zw));
    vec4 _111;
    _111 = (_104 + ((Uniforms.Vector[2] * texture(SPIRV_Cross_CombinedTexture0Sampler0, clamp(in_var_TEXCOORD0, Uniforms.Vector[3].xy, Uniforms.Vector[3].zw)).x) * (1.0 - _104.w))) * in_var_COLOR0;
    vec4 _112;
    for (uint _114 = 0u; _114 < uint(Uniforms.ClipData.x); _111 = _112, _114++)
    {
        vec2 _131 = vec4(_72, _72, spvWorkaroundRowMajor(Uniforms.Clip[_114])[2].x, spvWorkaroundRowMajor(Uniforms.Clip[_114])[3].x).zw;
        vec4 _136 = vec4(spvWorkaroundRowMajor(Uniforms.Clip[_114])[0].y, spvWorkaroundRowMajor(Uniforms.Clip[_114])[1].y, spvWorkaroundRowMajor(Uniforms.Clip[_114])[2].y, spvWorkaroundRowMajor(Uniforms.Clip[_114])[3].y);
        vec4 _138 = floor(_136 * vec4(1.52587890625e-05));
        vec4 _141 = floor(_136 - (_138 * 65536.0));
        bool _143 = spvWorkaroundRowMajor(Uniforms.Clip[_114])[2].w != 0.0;
        vec2 _164 = (((vec4(spvWorkaroundRowMajor(Uniforms.Clip[_114])[0].z, spvWorkaroundRowMajor(Uniforms.Clip[_114])[1].z, _72, _72).xy * in_var_TEXCOORD1.x) + (vec4(_72, _72, spvWorkaroundRowMajor(Uniforms.Clip[_114])[2].z, spvWorkaroundRowMajor(Uniforms.Clip[_114])[3].z).zw * in_var_TEXCOORD1.y)) + vec4(spvWorkaroundRowMajor(Uniforms.Clip[_114])[0].w, spvWorkaroundRowMajor(Uniforms.Clip[_114])[1].w, _72, _72).xy) - vec4(spvWorkaroundRowMajor(Uniforms.Clip[_114])[0].x, spvWorkaroundRowMajor(Uniforms.Clip[_114])[1].x, _72, _72).xy;
        float _814;
        if (any(greaterThan(_138 * _141, vec4(0.0))))
        {
            float _783;
            do
            {
                vec2 _173 = _131 * 0.5;
                float _174 = _173.x;
                float _175 = -_174;
                float _176 = _138.x;
                float _177 = _175 + _176;
                float _178 = _173.y;
                float _179 = -_178;
                float _180 = _141.x;
                float _181 = _179 + _180;
                vec2 _183 = _164 - vec2(_177, _181);
                bool _190;
                if ((_176 * _180) > 0.0)
                {
                    _190 = _164.x < _177;
                }
                else
                {
                    _190 = false;
                }
                bool _195;
                if (_190)
                {
                    _195 = _164.y <= _181;
                }
                else
                {
                    _195 = false;
                }
                if (_195)
                {
                    vec2 _198 = vec2(_176, _180);
                    float _326;
                    do
                    {
                        if (abs(_176 - _180) < 0.100000001490116119384765625)
                        {
                            _326 = length(_183) - _176;
                            break;
                        }
                        vec2 _208 = abs(_183);
                        vec2 _216;
                        vec2 _217;
                        if (_208.x > _208.y)
                        {
                            _216 = _208.yx;
                            _217 = _198.yx;
                        }
                        else
                        {
                            _216 = _208;
                            _217 = _198;
                        }
                        float _222 = (_217.y * _217.y) - (_217.x * _217.x);
                        float _225 = (_217.x * _216.x) / _222;
                        float _228 = (_217.y * _216.y) / _222;
                        float _229 = _225 * _225;
                        float _230 = _228 * _228;
                        float _232 = (_229 + _230) - 1.0;
                        float _233 = _232 * 0.3333333432674407958984375;
                        float _235 = (_233 * _233) * _233;
                        float _236 = _229 * _230;
                        float _238 = _235 + (_236 * 2.0);
                        float _239 = _235 + _236;
                        float _241 = _225 + (_225 * _230);
                        float _312;
                        if (_239 < 0.0)
                        {
                            float _248 = acos(_238 / _235) * 0.3333333432674407958984375;
                            float _249 = cos(_248);
                            float _251 = sin(_248) * 1.73205077648162841796875;
                            float _252 = _232 * (-0.3333333432674407958984375);
                            float _257 = sqrt((_252 * ((_249 + _251) + 2.0)) + _229);
                            float _262 = sqrt((_252 * ((_249 - _251) + 2.0)) + _229);
                            _312 = (((_262 + (float(int(sign(_222))) * _257)) + (abs(_241) / (_257 * _262))) - _225) * 0.5;
                        }
                        else
                        {
                            float _277 = ((2.0 * _225) * _228) * sqrt(_239);
                            float _278 = _238 + _277;
                            float _284 = float(int(sign(_278))) * pow(abs(_278), 0.3333333432674407958984375);
                            float _285 = _238 - _277;
                            float _291 = float(int(sign(_285))) * pow(abs(_285), 0.3333333432674407958984375);
                            float _297 = (((-_284) - _291) - (_232 * 1.33333337306976318359375)) + (2.0 * _229);
                            float _299 = (_284 - _291) * 1.73205077648162841796875;
                            float _303 = sqrt((_297 * _297) + (_299 * _299));
                            _312 = (((_299 / sqrt(_303 - _297)) + ((2.0 * _241) / _303)) - _225) * 0.5;
                        }
                        float _317 = _217.y * sqrt(1.0 - (_312 * _312));
                        _326 = length(vec2(_217.x * _312, _317) - _216) * float(int(sign(_216.y - _317)));
                        break;
                    } while(false);
                    _783 = _326;
                    break;
                }
                float _327 = _138.y;
                float _328 = _174 - _327;
                float _329 = _141.y;
                float _330 = _179 + _329;
                vec2 _332 = _164 - vec2(_328, _330);
                bool _339;
                if ((_327 * _329) > 0.0)
                {
                    _339 = _164.x >= _328;
                }
                else
                {
                    _339 = false;
                }
                bool _344;
                if (_339)
                {
                    _344 = _164.y <= _330;
                }
                else
                {
                    _344 = false;
                }
                if (_344)
                {
                    vec2 _347 = vec2(_327, _329);
                    float _475;
                    do
                    {
                        if (abs(_327 - _329) < 0.100000001490116119384765625)
                        {
                            _475 = length(_332) - _327;
                            break;
                        }
                        vec2 _357 = abs(_332);
                        vec2 _365;
                        vec2 _366;
                        if (_357.x > _357.y)
                        {
                            _365 = _357.yx;
                            _366 = _347.yx;
                        }
                        else
                        {
                            _365 = _357;
                            _366 = _347;
                        }
                        float _371 = (_366.y * _366.y) - (_366.x * _366.x);
                        float _374 = (_366.x * _365.x) / _371;
                        float _377 = (_366.y * _365.y) / _371;
                        float _378 = _374 * _374;
                        float _379 = _377 * _377;
                        float _381 = (_378 + _379) - 1.0;
                        float _382 = _381 * 0.3333333432674407958984375;
                        float _384 = (_382 * _382) * _382;
                        float _385 = _378 * _379;
                        float _387 = _384 + (_385 * 2.0);
                        float _388 = _384 + _385;
                        float _390 = _374 + (_374 * _379);
                        float _461;
                        if (_388 < 0.0)
                        {
                            float _397 = acos(_387 / _384) * 0.3333333432674407958984375;
                            float _398 = cos(_397);
                            float _400 = sin(_397) * 1.73205077648162841796875;
                            float _401 = _381 * (-0.3333333432674407958984375);
                            float _406 = sqrt((_401 * ((_398 + _400) + 2.0)) + _378);
                            float _411 = sqrt((_401 * ((_398 - _400) + 2.0)) + _378);
                            _461 = (((_411 + (float(int(sign(_371))) * _406)) + (abs(_390) / (_406 * _411))) - _374) * 0.5;
                        }
                        else
                        {
                            float _426 = ((2.0 * _374) * _377) * sqrt(_388);
                            float _427 = _387 + _426;
                            float _433 = float(int(sign(_427))) * pow(abs(_427), 0.3333333432674407958984375);
                            float _434 = _387 - _426;
                            float _440 = float(int(sign(_434))) * pow(abs(_434), 0.3333333432674407958984375);
                            float _446 = (((-_433) - _440) - (_381 * 1.33333337306976318359375)) + (2.0 * _378);
                            float _448 = (_433 - _440) * 1.73205077648162841796875;
                            float _452 = sqrt((_446 * _446) + (_448 * _448));
                            _461 = (((_448 / sqrt(_452 - _446)) + ((2.0 * _390) / _452)) - _374) * 0.5;
                        }
                        float _466 = _366.y * sqrt(1.0 - (_461 * _461));
                        _475 = length(vec2(_366.x * _461, _466) - _365) * float(int(sign(_365.y - _466)));
                        break;
                    } while(false);
                    _783 = _475;
                    break;
                }
                float _476 = _138.z;
                float _477 = _174 - _476;
                float _478 = _141.z;
                float _479 = _178 - _478;
                vec2 _481 = _164 - vec2(_477, _479);
                bool _488;
                if ((_476 * _478) > 0.0)
                {
                    _488 = _164.x >= _477;
                }
                else
                {
                    _488 = false;
                }
                bool _493;
                if (_488)
                {
                    _493 = _164.y >= _479;
                }
                else
                {
                    _493 = false;
                }
                if (_493)
                {
                    vec2 _496 = vec2(_476, _478);
                    float _624;
                    do
                    {
                        if (abs(_476 - _478) < 0.100000001490116119384765625)
                        {
                            _624 = length(_481) - _476;
                            break;
                        }
                        vec2 _506 = abs(_481);
                        vec2 _514;
                        vec2 _515;
                        if (_506.x > _506.y)
                        {
                            _514 = _506.yx;
                            _515 = _496.yx;
                        }
                        else
                        {
                            _514 = _506;
                            _515 = _496;
                        }
                        float _520 = (_515.y * _515.y) - (_515.x * _515.x);
                        float _523 = (_515.x * _514.x) / _520;
                        float _526 = (_515.y * _514.y) / _520;
                        float _527 = _523 * _523;
                        float _528 = _526 * _526;
                        float _530 = (_527 + _528) - 1.0;
                        float _531 = _530 * 0.3333333432674407958984375;
                        float _533 = (_531 * _531) * _531;
                        float _534 = _527 * _528;
                        float _536 = _533 + (_534 * 2.0);
                        float _537 = _533 + _534;
                        float _539 = _523 + (_523 * _528);
                        float _610;
                        if (_537 < 0.0)
                        {
                            float _546 = acos(_536 / _533) * 0.3333333432674407958984375;
                            float _547 = cos(_546);
                            float _549 = sin(_546) * 1.73205077648162841796875;
                            float _550 = _530 * (-0.3333333432674407958984375);
                            float _555 = sqrt((_550 * ((_547 + _549) + 2.0)) + _527);
                            float _560 = sqrt((_550 * ((_547 - _549) + 2.0)) + _527);
                            _610 = (((_560 + (float(int(sign(_520))) * _555)) + (abs(_539) / (_555 * _560))) - _523) * 0.5;
                        }
                        else
                        {
                            float _575 = ((2.0 * _523) * _526) * sqrt(_537);
                            float _576 = _536 + _575;
                            float _582 = float(int(sign(_576))) * pow(abs(_576), 0.3333333432674407958984375);
                            float _583 = _536 - _575;
                            float _589 = float(int(sign(_583))) * pow(abs(_583), 0.3333333432674407958984375);
                            float _595 = (((-_582) - _589) - (_530 * 1.33333337306976318359375)) + (2.0 * _527);
                            float _597 = (_582 - _589) * 1.73205077648162841796875;
                            float _601 = sqrt((_595 * _595) + (_597 * _597));
                            _610 = (((_597 / sqrt(_601 - _595)) + ((2.0 * _539) / _601)) - _523) * 0.5;
                        }
                        float _615 = _515.y * sqrt(1.0 - (_610 * _610));
                        _624 = length(vec2(_515.x * _610, _615) - _514) * float(int(sign(_514.y - _615)));
                        break;
                    } while(false);
                    _783 = _624;
                    break;
                }
                float _625 = _138.w;
                float _626 = _175 + _625;
                float _627 = _141.w;
                float _628 = _178 - _627;
                vec2 _630 = _164 - vec2(_626, _628);
                bool _637;
                if ((_625 * _627) > 0.0)
                {
                    _637 = _164.x < _626;
                }
                else
                {
                    _637 = false;
                }
                bool _642;
                if (_637)
                {
                    _642 = _164.y > _628;
                }
                else
                {
                    _642 = false;
                }
                if (_642)
                {
                    vec2 _645 = vec2(_625, _627);
                    float _773;
                    do
                    {
                        if (abs(_625 - _627) < 0.100000001490116119384765625)
                        {
                            _773 = length(_630) - _625;
                            break;
                        }
                        vec2 _655 = abs(_630);
                        vec2 _663;
                        vec2 _664;
                        if (_655.x > _655.y)
                        {
                            _663 = _655.yx;
                            _664 = _645.yx;
                        }
                        else
                        {
                            _663 = _655;
                            _664 = _645;
                        }
                        float _669 = (_664.y * _664.y) - (_664.x * _664.x);
                        float _672 = (_664.x * _663.x) / _669;
                        float _675 = (_664.y * _663.y) / _669;
                        float _676 = _672 * _672;
                        float _677 = _675 * _675;
                        float _679 = (_676 + _677) - 1.0;
                        float _680 = _679 * 0.3333333432674407958984375;
                        float _682 = (_680 * _680) * _680;
                        float _683 = _676 * _677;
                        float _685 = _682 + (_683 * 2.0);
                        float _686 = _682 + _683;
                        float _688 = _672 + (_672 * _677);
                        float _759;
                        if (_686 < 0.0)
                        {
                            float _695 = acos(_685 / _682) * 0.3333333432674407958984375;
                            float _696 = cos(_695);
                            float _698 = sin(_695) * 1.73205077648162841796875;
                            float _699 = _679 * (-0.3333333432674407958984375);
                            float _704 = sqrt((_699 * ((_696 + _698) + 2.0)) + _676);
                            float _709 = sqrt((_699 * ((_696 - _698) + 2.0)) + _676);
                            _759 = (((_709 + (float(int(sign(_669))) * _704)) + (abs(_688) / (_704 * _709))) - _672) * 0.5;
                        }
                        else
                        {
                            float _724 = ((2.0 * _672) * _675) * sqrt(_686);
                            float _725 = _685 + _724;
                            float _731 = float(int(sign(_725))) * pow(abs(_725), 0.3333333432674407958984375);
                            float _732 = _685 - _724;
                            float _738 = float(int(sign(_732))) * pow(abs(_732), 0.3333333432674407958984375);
                            float _744 = (((-_731) - _738) - (_679 * 1.33333337306976318359375)) + (2.0 * _676);
                            float _746 = (_731 - _738) * 1.73205077648162841796875;
                            float _750 = sqrt((_744 * _744) + (_746 * _746));
                            _759 = (((_746 / sqrt(_750 - _744)) + ((2.0 * _688) / _750)) - _672) * 0.5;
                        }
                        float _764 = _664.y * sqrt(1.0 - (_759 * _759));
                        _773 = length(vec2(_664.x * _759, _764) - _663) * float(int(sign(_663.y - _764)));
                        break;
                    } while(false);
                    _783 = _773;
                    break;
                }
                vec2 _775 = abs(_164) - _173;
                float _776 = _775.x;
                float _777 = _775.y;
                float _778 = isnan(_777) ? _776 : (isnan(_776) ? _777 : max(_776, _777));
                bvec2 _837 = isnan(_775);
                bvec2 _838 = isnan(vec2(0.0));
                vec2 _839 = max(_775, vec2(0.0));
                vec2 _840 = vec2(_837.x ? vec2(0.0).x : _839.x, _837.y ? vec2(0.0).y : _839.y);
                _783 = (isnan(0.0) ? _778 : (isnan(_778) ? 0.0 : min(_778, 0.0))) + length(vec2(_838.x ? _775.x : _840.x, _838.y ? _775.y : _840.y));
                break;
            } while(false);
            float _785 = _783 * (_143 ? (-1.0) : 1.0);
            _814 = clamp(0.5 - (_785 / fwidth(_785)), 0.0, 1.0);
        }
        else
        {
            vec2 _790 = dFdx(_164);
            vec2 _791 = dFdy(_164);
            vec2 _794 = (_790 * _790) + (_791 * _791);
            bvec2 _842 = isnan(_794);
            bvec2 _843 = isnan(vec2(9.9999996826552253889678874634872e-21));
            vec2 _844 = max(_794, vec2(9.9999996826552253889678874634872e-21));
            vec2 _845 = vec2(_842.x ? vec2(9.9999996826552253889678874634872e-21).x : _844.x, _842.y ? vec2(9.9999996826552253889678874634872e-21).y : _844.y);
            vec2 _796 = inversesqrt(vec2(_843.x ? _794.x : _845.x, _843.y ? _794.y : _845.y));
            vec2 _797 = _164 * _796;
            vec2 _799 = (_131 * 0.5) * _796;
            vec2 _800 = _797 + vec2(0.5);
            bvec2 _847 = isnan(_800);
            bvec2 _848 = isnan(_799);
            vec2 _849 = min(_800, _799);
            vec2 _850 = vec2(_847.x ? _799.x : _849.x, _847.y ? _799.y : _849.y);
            vec2 _802 = _797 - vec2(0.5);
            vec2 _803 = -_799;
            bvec2 _852 = isnan(_802);
            bvec2 _853 = isnan(_803);
            vec2 _854 = max(_802, _803);
            vec2 _855 = vec2(_852.x ? _803.x : _854.x, _852.y ? _803.y : _854.y);
            vec2 _806 = clamp(vec2(_848.x ? _800.x : _850.x, _848.y ? _800.y : _850.y) - vec2(_853.x ? _802.x : _855.x, _853.y ? _802.y : _855.y), vec2(0.0), vec2(1.0));
            float _809 = _806.x * _806.y;
            float _813;
            if (_143)
            {
                _813 = 1.0 - _809;
            }
            else
            {
                _813 = _809;
            }
            _814 = _813;
        }
        _112 = vec4(_111.xyz * _814, _111.w * _814);
    }
    out_var_SV_Target = _111;
}

)GLSL";