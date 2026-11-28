// Generated shader header for fill_photon_grid_fs
// Generated from: fill_photon_grid.glsl

#pragma once

static const char* fill_photon_grid_fs_source = R"GLSL(#version 420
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

float _92;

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

layout(binding = 3) uniform usampler2D SPIRV_Cross_CombinedIndexTextureSPIRV_Cross_DummySampler;
layout(binding = 0) uniform sampler2D SPIRV_Cross_CombinedTexture0SPIRV_Cross_DummySampler;

layout(location = 0) in vec2 in_var_TEXCOORD0;
layout(location = 1) in vec2 in_var_TEXCOORD1;
layout(location = 2) flat in vec4 in_var_COLOR0;
layout(location = 3) flat in vec4 in_var_TEXCOORD2;
layout(location = 4) flat in uvec4 in_var_TEXCOORD3;
layout(location = 0) out vec4 out_var_SV_Target;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    vec2 _97 = fwidth(in_var_TEXCOORD1);
    float _98 = _97.x;
    float _99 = isnan(9.9999999747524270787835121154785e-07) ? _98 : (isnan(_98) ? 9.9999999747524270787835121154785e-07 : max(_98, 9.9999999747524270787835121154785e-07));
    float _100 = _97.y;
    float _101 = isnan(9.9999999747524270787835121154785e-07) ? _100 : (isnan(_100) ? 9.9999999747524270787835121154785e-07 : max(_100, 9.9999999747524270787835121154785e-07));
    float _105 = in_var_TEXCOORD1.x - (0.5 * _99);
    float _109 = in_var_TEXCOORD1.y - (0.5 * _101);
    float _110 = _105 + _99;
    float _111 = _109 + _101;
    float _112 = _99 * _101;
    uvec4 _128 = texelFetch(SPIRV_Cross_CombinedIndexTextureSPIRV_Cross_DummySampler, ivec3(int(in_var_TEXCOORD3.x & 4095u), int(in_var_TEXCOORD3.x >> 12u), 0).xy, 0);
    uint _129 = _128.w;
    uvec4 _164;
    float _165;
    float _166;
    float _167;
    if (_129 != 65535u)
    {
        float _133 = in_var_TEXCOORD2.z * 0.125;
        uint _138 = uint(clamp(floor((in_var_TEXCOORD1.x - in_var_TEXCOORD2.x) / _133), 0.0, 7.0));
        uint _143 = uint(clamp(floor((in_var_TEXCOORD1.y - in_var_TEXCOORD2.y) / _133), 0.0, 7.0));
        uint _149 = ((in_var_TEXCOORD3.y + _129) + (_143 * 8u)) + _138;
        _164 = texelFetch(SPIRV_Cross_CombinedIndexTextureSPIRV_Cross_DummySampler, ivec3(int(_149 & 4095u), int(_149 >> 12u), 0).xy, 0);
        _165 = _133;
        _166 = in_var_TEXCOORD2.y + (float(_143) * _133);
        _167 = in_var_TEXCOORD2.x + (float(_138) * _133);
    }
    else
    {
        _164 = _128;
        _165 = in_var_TEXCOORD2.z;
        _166 = in_var_TEXCOORD2.y;
        _167 = in_var_TEXCOORD2.x;
    }
    int _169 = int(_164.y);
    int _174;
    if (_169 >= 32768)
    {
        _174 = _169 - 65536;
    }
    else
    {
        _174 = _169;
    }
    float _175 = _166 + _165;
    uint _184 = in_var_TEXCOORD3.w + _164.x;
    uint _186 = _164.z & 63u;
    float _188;
    _188 = (float(_174) * 0.0009765625) * _112;
    float _189;
    SPIRV_CROSS_LOOP
    for (uint _191 = 0u; _191 < _186; _188 = _189, _191++)
    {
        uint _196 = _184 + _191;
        uvec4 _94 = texelFetch(SPIRV_Cross_CombinedIndexTextureSPIRV_Cross_DummySampler, ivec3(int((_196 >> 2u) & 4095u), int(_196 >> 14u), 0).xy, 0);
        uint _210 = in_var_TEXCOORD3.z + (2u * _94[_196 & 3u]);
        vec4 _218 = texelFetch(SPIRV_Cross_CombinedTexture0SPIRV_Cross_DummySampler, ivec3(int(_210 & 4095u), int(_210 >> 12u), 0).xy, 0);
        uint _219 = _210 + 1u;
        vec4 _227 = texelFetch(SPIRV_Cross_CombinedTexture0SPIRV_Cross_DummySampler, ivec3(int(_219 & 4095u), int(_219 >> 12u), 0).xy, 0);
        float _228 = _218.x;
        float _229 = _227.x;
        float _230 = isnan(_229) ? _228 : (isnan(_228) ? _229 : min(_228, _229));
        if (_230 >= _110)
        {
            break;
        }
        float _234 = isnan(_229) ? _228 : (isnan(_228) ? _229 : max(_228, _229));
        bool _239;
        if (_230 < _167)
        {
            _239 = _234 > _167;
        }
        else
        {
            _239 = false;
        }
        float _240 = _218.y;
        float _241 = _227.y;
        float _590;
        float _591;
        if (_240 == _241)
        {
            _590 = _188;
            _591 = _240;
        }
        else
        {
            float _250;
            float _251;
            float _246 = _218.z;
            float _247 = _218.w;
            float _523;
            do
            {
                _250 = isnan(_241) ? _240 : (isnan(_240) ? _241 : min(_240, _241));
                _251 = isnan(_241) ? _240 : (isnan(_240) ? _241 : max(_240, _241));
                bool _257;
                if (!(_251 <= _109))
                {
                    _257 = _250 >= _111;
                }
                else
                {
                    _257 = true;
                }
                if (_257)
                {
                    _523 = 0.0;
                    break;
                }
                float _260 = _229 - _228;
                float _261 = _241 - _240;
                if (_228 == _229)
                {
                    float _268 = _110 - _228;
                    _523 = -((!(_228 < _110)) ? 0.0 : ((float(int(sign(_261))) * (isnan(_268) ? _99 : (isnan(_99) ? _268 : min(_99, _268)))) * ((isnan(_111) ? _251 : (isnan(_251) ? _111 : min(_251, _111))) - (isnan(_109) ? _250 : (isnan(_250) ? _109 : max(_250, _109))))));
                    break;
                }
                float _283 = 2.0 * (_247 - _240);
                float _284 = _283 * _283;
                float _285 = 4.0 * ((_240 + _241) - (2.0 * _247));
                float _288 = _284 - (_285 * (_240 - _109));
                float _291 = float(int(sign(_261)));
                float _295 = _283 + (_291 * sqrt(isnan(0.0) ? _288 : (isnan(_288) ? 0.0 : max(_288, 0.0))));
                float _303;
                if (_295 != 0.0)
                {
                    _303 = (2.0 * (_109 - _240)) / _295;
                }
                else
                {
                    _303 = 0.0;
                }
                float _306 = _284 - (_285 * (_240 - _111));
                float _310 = _283 + (_291 * sqrt(isnan(0.0) ? _306 : (isnan(_306) ? 0.0 : max(_306, 0.0))));
                float _318;
                if (_310 != 0.0)
                {
                    _318 = (2.0 * (_111 - _240)) / _310;
                }
                else
                {
                    _318 = 0.0;
                }
                bool _319 = _261 > 0.0;
                float _320 = _319 ? _303 : _318;
                float _321 = _319 ? _318 : _303;
                float _322 = clamp(_320, 0.0, 1.0);
                float _325 = mix(mix(_228, _246, _322), mix(_246, _229, _322), _322);
                float _328 = mix(mix(_240, _247, _322), mix(_247, _241, _322), _322);
                float _329 = clamp(_321, 0.0, 1.0);
                float _332 = mix(mix(_228, _246, _329), mix(_246, _229, _329), _329);
                float _335 = mix(mix(_240, _247, _329), mix(_247, _241, _329), _329);
                if ((isnan(_332) ? _325 : (isnan(_325) ? _332 : max(_325, _332))) <= _105)
                {
                    _523 = -((_335 - _328) * _99);
                    break;
                }
                bool _348 = _260 > 0.0;
                float _349 = _348 ? 0.0 : 1.0;
                float _350 = _348 ? _229 : _228;
                float _351 = _348 ? _228 : _229;
                float _352 = _348 ? _110 : _105;
                float _353 = _348 ? _105 : _110;
                float _355 = 2.0 * (_246 - _228);
                float _356 = _355 * _355;
                float _357 = 4.0 * ((_228 + _229) - (2.0 * _246));
                float _360 = _356 - (_357 * (_228 - _353));
                float _363 = float(int(sign(_260)));
                float _367 = _355 + (_363 * sqrt(isnan(0.0) ? _360 : (isnan(_360) ? 0.0 : max(_360, 0.0))));
                float _375;
                if (_367 != 0.0)
                {
                    _375 = (2.0 * (_353 - _228)) / _367;
                }
                else
                {
                    _375 = 0.0;
                }
                float _378 = _356 - (_357 * (_228 - _352));
                float _382 = _355 + (_363 * sqrt(isnan(0.0) ? _378 : (isnan(_378) ? 0.0 : max(_378, 0.0))));
                float _390;
                if (_382 != 0.0)
                {
                    _390 = (2.0 * (_352 - _228)) / _382;
                }
                else
                {
                    _390 = 0.0;
                }
                float _401;
                if (_351 >= _353)
                {
                    _401 = _349;
                }
                else
                {
                    float _400;
                    if (_350 <= _353)
                    {
                        _400 = 1.0 - _349;
                    }
                    else
                    {
                        _400 = _375;
                    }
                    _401 = _400;
                }
                float _412;
                if (_351 >= _352)
                {
                    _412 = _349;
                }
                else
                {
                    float _411;
                    if (_350 <= _352)
                    {
                        _411 = 1.0 - _349;
                    }
                    else
                    {
                        _411 = _390;
                    }
                    _412 = _411;
                }
                float _414 = clamp(isnan(_401) ? _320 : (isnan(_320) ? _401 : max(_320, _401)), 0.0, 1.0);
                float _416 = clamp(isnan(_412) ? _321 : (isnan(_321) ? _412 : min(_321, _412)), 0.0, 1.0);
                bool _417 = _320 >= _401;
                bool _418 = _321 <= _412;
                float _425;
                if (_417)
                {
                    _425 = _325;
                }
                else
                {
                    _425 = mix(mix(_228, _246, _414), mix(_246, _229, _414), _414);
                }
                float _432;
                if (_417)
                {
                    _432 = _328;
                }
                else
                {
                    _432 = mix(mix(_240, _247, _414), mix(_247, _241, _414), _414);
                }
                float _439;
                if (_418)
                {
                    _439 = _332;
                }
                else
                {
                    _439 = mix(mix(_228, _246, _416), mix(_246, _229, _416), _416);
                }
                float _446;
                if (_418)
                {
                    _446 = _335;
                }
                else
                {
                    _446 = mix(mix(_240, _247, _416), mix(_247, _241, _416), _416);
                }
                float _478;
                if (_348)
                {
                    float _463;
                    if (_414 > 0.0)
                    {
                        float _460;
                        if (_319)
                        {
                            _460 = _432 - (isnan(_240) ? _109 : (isnan(_109) ? _240 : max(_109, _240)));
                        }
                        else
                        {
                            _460 = (isnan(_240) ? _111 : (isnan(_111) ? _240 : min(_111, _240))) - _432;
                        }
                        _463 = (_291 * _460) * _99;
                    }
                    else
                    {
                        _463 = 0.0;
                    }
                    _478 = _463;
                }
                else
                {
                    float _477;
                    if (_416 < 1.0)
                    {
                        float _474;
                        if (_319)
                        {
                            _474 = (isnan(_241) ? _111 : (isnan(_111) ? _241 : min(_111, _241))) - _446;
                        }
                        else
                        {
                            _474 = _446 - (isnan(_241) ? _109 : (isnan(_109) ? _241 : max(_109, _241)));
                        }
                        _477 = (_291 * _474) * _99;
                    }
                    else
                    {
                        _477 = 0.0;
                    }
                    _478 = _477;
                }
                float _481 = 0.5 * (_425 + _439);
                float _485 = 0.5 * (_414 + _416);
                float _488 = mix(mix(_228, _246, _485), mix(_246, _229, _485), _485);
                float _491 = mix(mix(_240, _247, _485), mix(_247, _241, _485), _485);
                float _492 = _488 - _481;
                float _495 = _491 - (0.5 * (_432 + _446));
                bool _505;
                if (sqrt((_492 * _492) + (_495 * _495)) > (_99 * 0.03125))
                {
                    _505 = _416 > _414;
                }
                else
                {
                    _505 = false;
                }
                float _519;
                if (_505)
                {
                    _519 = ((_110 - (0.5 * (_425 + _488))) * (_491 - _432)) + ((_110 - (0.5 * (_488 + _439))) * (_446 - _491));
                }
                else
                {
                    _519 = (_110 - _481) * (_446 - _432);
                }
                _523 = -(((isnan(_332) ? _325 : (isnan(_325) ? _332 : min(_325, _332))) >= _110) ? 0.0 : (_478 + _519));
                break;
            } while(false);
            float _527 = isnan(_250) ? _109 : (isnan(_109) ? _250 : max(_109, _250));
            float _528 = isnan(_251) ? _111 : (isnan(_111) ? _251 : min(_111, _251));
            float _529 = _528 - _527;
            float _530 = isnan(0.0) ? _529 : (isnan(_529) ? 0.0 : max(_529, 0.0));
            float _585;
            float _586;
            if (_234 <= _167)
            {
                _585 = 0.0;
                _586 = _530;
            }
            else
            {
                float _583;
                float _584;
                if (!_239)
                {
                    _583 = 0.0;
                    _584 = 0.0;
                }
                else
                {
                    float _543 = 2.0 * (_246 - _228);
                    float _548 = (_543 * _543) - ((4.0 * ((_228 + _229) - (2.0 * _246))) * (_228 - _167));
                    int _551 = int(sign(_229 - _228));
                    float _556 = _543 + (float(_551) * sqrt(isnan(0.0) ? _548 : (isnan(_548) ? 0.0 : max(_548, 0.0))));
                    float _564;
                    if (_556 != 0.0)
                    {
                        _564 = (2.0 * (_167 - _228)) / _556;
                    }
                    else
                    {
                        _564 = 0.0;
                    }
                    float _565 = clamp(_564, 0.0, 1.0);
                    float _568 = mix(mix(_240, _247, _565), mix(_247, _241, _565), _565);
                    float _582;
                    if (float(_551 * int(sign(_241 - _240))) > 0.0)
                    {
                        _582 = clamp(_568 - _527, 0.0, _530);
                    }
                    else
                    {
                        _582 = clamp(_528 - _568, 0.0, _530);
                    }
                    _583 = _568;
                    _584 = _582;
                }
                _585 = _583;
                _586 = _584;
            }
            _590 = (_188 + _523) - ((((_241 < _240) ? 1.0 : (-1.0)) * _99) * _586);
            _591 = _585;
        }
        if (_239)
        {
            _189 = _590 + ((float(int(sign(_229 - _228))) * _99) * (clamp(_111 - _591, 0.0, _101) - (_101 * clamp((_175 - _591) / _165, 0.0, 1.0))));
        }
        else
        {
            _189 = _590;
        }
    }
    float _625;
    do
    {
        float _613 = abs(_188 / _112);
        if (in_var_TEXCOORD2.w > 0.5)
        {
            float _617 = _613 * 0.5;
            _625 = 1.0 - abs(1.0 - ((_617 - floor(_617)) * 2.0));
            break;
        }
        _625 = isnan(1.0) ? _613 : (isnan(_613) ? 1.0 : min(_613, 1.0));
        break;
    } while(false);
    vec4 _628;
    _628 = in_var_COLOR0 * _625;
    vec4 _629;
    for (uint _631 = 0u; _631 < uint(Uniforms.ClipData.x); _628 = _629, _631++)
    {
        vec2 _648 = vec4(_92, _92, spvWorkaroundRowMajor(Uniforms.Clip[_631])[2].x, spvWorkaroundRowMajor(Uniforms.Clip[_631])[3].x).zw;
        vec4 _653 = vec4(spvWorkaroundRowMajor(Uniforms.Clip[_631])[0].y, spvWorkaroundRowMajor(Uniforms.Clip[_631])[1].y, spvWorkaroundRowMajor(Uniforms.Clip[_631])[2].y, spvWorkaroundRowMajor(Uniforms.Clip[_631])[3].y);
        vec4 _655 = floor(_653 * vec4(1.52587890625e-05));
        vec4 _658 = floor(_653 - (_655 * 65536.0));
        bool _660 = spvWorkaroundRowMajor(Uniforms.Clip[_631])[2].w != 0.0;
        vec2 _681 = (((vec4(spvWorkaroundRowMajor(Uniforms.Clip[_631])[0].z, spvWorkaroundRowMajor(Uniforms.Clip[_631])[1].z, _92, _92).xy * in_var_TEXCOORD0.x) + (vec4(_92, _92, spvWorkaroundRowMajor(Uniforms.Clip[_631])[2].z, spvWorkaroundRowMajor(Uniforms.Clip[_631])[3].z).zw * in_var_TEXCOORD0.y)) + vec4(spvWorkaroundRowMajor(Uniforms.Clip[_631])[0].w, spvWorkaroundRowMajor(Uniforms.Clip[_631])[1].w, _92, _92).xy) - vec4(spvWorkaroundRowMajor(Uniforms.Clip[_631])[0].x, spvWorkaroundRowMajor(Uniforms.Clip[_631])[1].x, _92, _92).xy;
        float _1331;
        if (any(greaterThan(_655 * _658, vec4(0.0))))
        {
            float _1300;
            do
            {
                vec2 _690 = _648 * 0.5;
                float _691 = _690.x;
                float _692 = -_691;
                float _693 = _655.x;
                float _694 = _692 + _693;
                float _695 = _690.y;
                float _696 = -_695;
                float _697 = _658.x;
                float _698 = _696 + _697;
                vec2 _700 = _681 - vec2(_694, _698);
                bool _707;
                if ((_693 * _697) > 0.0)
                {
                    _707 = _681.x < _694;
                }
                else
                {
                    _707 = false;
                }
                bool _712;
                if (_707)
                {
                    _712 = _681.y <= _698;
                }
                else
                {
                    _712 = false;
                }
                if (_712)
                {
                    vec2 _715 = vec2(_693, _697);
                    float _843;
                    do
                    {
                        if (abs(_693 - _697) < 0.100000001490116119384765625)
                        {
                            _843 = length(_700) - _693;
                            break;
                        }
                        vec2 _725 = abs(_700);
                        vec2 _733;
                        vec2 _734;
                        if (_725.x > _725.y)
                        {
                            _733 = _725.yx;
                            _734 = _715.yx;
                        }
                        else
                        {
                            _733 = _725;
                            _734 = _715;
                        }
                        float _739 = (_734.y * _734.y) - (_734.x * _734.x);
                        float _742 = (_734.x * _733.x) / _739;
                        float _745 = (_734.y * _733.y) / _739;
                        float _746 = _742 * _742;
                        float _747 = _745 * _745;
                        float _749 = (_746 + _747) - 1.0;
                        float _750 = _749 * 0.3333333432674407958984375;
                        float _752 = (_750 * _750) * _750;
                        float _753 = _746 * _747;
                        float _755 = _752 + (_753 * 2.0);
                        float _756 = _752 + _753;
                        float _758 = _742 + (_742 * _747);
                        float _829;
                        if (_756 < 0.0)
                        {
                            float _765 = acos(_755 / _752) * 0.3333333432674407958984375;
                            float _766 = cos(_765);
                            float _768 = sin(_765) * 1.73205077648162841796875;
                            float _769 = _749 * (-0.3333333432674407958984375);
                            float _774 = sqrt((_769 * ((_766 + _768) + 2.0)) + _746);
                            float _779 = sqrt((_769 * ((_766 - _768) + 2.0)) + _746);
                            _829 = (((_779 + (float(int(sign(_739))) * _774)) + (abs(_758) / (_774 * _779))) - _742) * 0.5;
                        }
                        else
                        {
                            float _794 = ((2.0 * _742) * _745) * sqrt(_756);
                            float _795 = _755 + _794;
                            float _801 = float(int(sign(_795))) * pow(abs(_795), 0.3333333432674407958984375);
                            float _802 = _755 - _794;
                            float _808 = float(int(sign(_802))) * pow(abs(_802), 0.3333333432674407958984375);
                            float _814 = (((-_801) - _808) - (_749 * 1.33333337306976318359375)) + (2.0 * _746);
                            float _816 = (_801 - _808) * 1.73205077648162841796875;
                            float _820 = sqrt((_814 * _814) + (_816 * _816));
                            _829 = (((_816 / sqrt(_820 - _814)) + ((2.0 * _758) / _820)) - _742) * 0.5;
                        }
                        float _834 = _734.y * sqrt(1.0 - (_829 * _829));
                        _843 = length(vec2(_734.x * _829, _834) - _733) * float(int(sign(_733.y - _834)));
                        break;
                    } while(false);
                    _1300 = _843;
                    break;
                }
                float _844 = _655.y;
                float _845 = _691 - _844;
                float _846 = _658.y;
                float _847 = _696 + _846;
                vec2 _849 = _681 - vec2(_845, _847);
                bool _856;
                if ((_844 * _846) > 0.0)
                {
                    _856 = _681.x >= _845;
                }
                else
                {
                    _856 = false;
                }
                bool _861;
                if (_856)
                {
                    _861 = _681.y <= _847;
                }
                else
                {
                    _861 = false;
                }
                if (_861)
                {
                    vec2 _864 = vec2(_844, _846);
                    float _992;
                    do
                    {
                        if (abs(_844 - _846) < 0.100000001490116119384765625)
                        {
                            _992 = length(_849) - _844;
                            break;
                        }
                        vec2 _874 = abs(_849);
                        vec2 _882;
                        vec2 _883;
                        if (_874.x > _874.y)
                        {
                            _882 = _874.yx;
                            _883 = _864.yx;
                        }
                        else
                        {
                            _882 = _874;
                            _883 = _864;
                        }
                        float _888 = (_883.y * _883.y) - (_883.x * _883.x);
                        float _891 = (_883.x * _882.x) / _888;
                        float _894 = (_883.y * _882.y) / _888;
                        float _895 = _891 * _891;
                        float _896 = _894 * _894;
                        float _898 = (_895 + _896) - 1.0;
                        float _899 = _898 * 0.3333333432674407958984375;
                        float _901 = (_899 * _899) * _899;
                        float _902 = _895 * _896;
                        float _904 = _901 + (_902 * 2.0);
                        float _905 = _901 + _902;
                        float _907 = _891 + (_891 * _896);
                        float _978;
                        if (_905 < 0.0)
                        {
                            float _914 = acos(_904 / _901) * 0.3333333432674407958984375;
                            float _915 = cos(_914);
                            float _917 = sin(_914) * 1.73205077648162841796875;
                            float _918 = _898 * (-0.3333333432674407958984375);
                            float _923 = sqrt((_918 * ((_915 + _917) + 2.0)) + _895);
                            float _928 = sqrt((_918 * ((_915 - _917) + 2.0)) + _895);
                            _978 = (((_928 + (float(int(sign(_888))) * _923)) + (abs(_907) / (_923 * _928))) - _891) * 0.5;
                        }
                        else
                        {
                            float _943 = ((2.0 * _891) * _894) * sqrt(_905);
                            float _944 = _904 + _943;
                            float _950 = float(int(sign(_944))) * pow(abs(_944), 0.3333333432674407958984375);
                            float _951 = _904 - _943;
                            float _957 = float(int(sign(_951))) * pow(abs(_951), 0.3333333432674407958984375);
                            float _963 = (((-_950) - _957) - (_898 * 1.33333337306976318359375)) + (2.0 * _895);
                            float _965 = (_950 - _957) * 1.73205077648162841796875;
                            float _969 = sqrt((_963 * _963) + (_965 * _965));
                            _978 = (((_965 / sqrt(_969 - _963)) + ((2.0 * _907) / _969)) - _891) * 0.5;
                        }
                        float _983 = _883.y * sqrt(1.0 - (_978 * _978));
                        _992 = length(vec2(_883.x * _978, _983) - _882) * float(int(sign(_882.y - _983)));
                        break;
                    } while(false);
                    _1300 = _992;
                    break;
                }
                float _993 = _655.z;
                float _994 = _691 - _993;
                float _995 = _658.z;
                float _996 = _695 - _995;
                vec2 _998 = _681 - vec2(_994, _996);
                bool _1005;
                if ((_993 * _995) > 0.0)
                {
                    _1005 = _681.x >= _994;
                }
                else
                {
                    _1005 = false;
                }
                bool _1010;
                if (_1005)
                {
                    _1010 = _681.y >= _996;
                }
                else
                {
                    _1010 = false;
                }
                if (_1010)
                {
                    vec2 _1013 = vec2(_993, _995);
                    float _1141;
                    do
                    {
                        if (abs(_993 - _995) < 0.100000001490116119384765625)
                        {
                            _1141 = length(_998) - _993;
                            break;
                        }
                        vec2 _1023 = abs(_998);
                        vec2 _1031;
                        vec2 _1032;
                        if (_1023.x > _1023.y)
                        {
                            _1031 = _1023.yx;
                            _1032 = _1013.yx;
                        }
                        else
                        {
                            _1031 = _1023;
                            _1032 = _1013;
                        }
                        float _1037 = (_1032.y * _1032.y) - (_1032.x * _1032.x);
                        float _1040 = (_1032.x * _1031.x) / _1037;
                        float _1043 = (_1032.y * _1031.y) / _1037;
                        float _1044 = _1040 * _1040;
                        float _1045 = _1043 * _1043;
                        float _1047 = (_1044 + _1045) - 1.0;
                        float _1048 = _1047 * 0.3333333432674407958984375;
                        float _1050 = (_1048 * _1048) * _1048;
                        float _1051 = _1044 * _1045;
                        float _1053 = _1050 + (_1051 * 2.0);
                        float _1054 = _1050 + _1051;
                        float _1056 = _1040 + (_1040 * _1045);
                        float _1127;
                        if (_1054 < 0.0)
                        {
                            float _1063 = acos(_1053 / _1050) * 0.3333333432674407958984375;
                            float _1064 = cos(_1063);
                            float _1066 = sin(_1063) * 1.73205077648162841796875;
                            float _1067 = _1047 * (-0.3333333432674407958984375);
                            float _1072 = sqrt((_1067 * ((_1064 + _1066) + 2.0)) + _1044);
                            float _1077 = sqrt((_1067 * ((_1064 - _1066) + 2.0)) + _1044);
                            _1127 = (((_1077 + (float(int(sign(_1037))) * _1072)) + (abs(_1056) / (_1072 * _1077))) - _1040) * 0.5;
                        }
                        else
                        {
                            float _1092 = ((2.0 * _1040) * _1043) * sqrt(_1054);
                            float _1093 = _1053 + _1092;
                            float _1099 = float(int(sign(_1093))) * pow(abs(_1093), 0.3333333432674407958984375);
                            float _1100 = _1053 - _1092;
                            float _1106 = float(int(sign(_1100))) * pow(abs(_1100), 0.3333333432674407958984375);
                            float _1112 = (((-_1099) - _1106) - (_1047 * 1.33333337306976318359375)) + (2.0 * _1044);
                            float _1114 = (_1099 - _1106) * 1.73205077648162841796875;
                            float _1118 = sqrt((_1112 * _1112) + (_1114 * _1114));
                            _1127 = (((_1114 / sqrt(_1118 - _1112)) + ((2.0 * _1056) / _1118)) - _1040) * 0.5;
                        }
                        float _1132 = _1032.y * sqrt(1.0 - (_1127 * _1127));
                        _1141 = length(vec2(_1032.x * _1127, _1132) - _1031) * float(int(sign(_1031.y - _1132)));
                        break;
                    } while(false);
                    _1300 = _1141;
                    break;
                }
                float _1142 = _655.w;
                float _1143 = _692 + _1142;
                float _1144 = _658.w;
                float _1145 = _695 - _1144;
                vec2 _1147 = _681 - vec2(_1143, _1145);
                bool _1154;
                if ((_1142 * _1144) > 0.0)
                {
                    _1154 = _681.x < _1143;
                }
                else
                {
                    _1154 = false;
                }
                bool _1159;
                if (_1154)
                {
                    _1159 = _681.y > _1145;
                }
                else
                {
                    _1159 = false;
                }
                if (_1159)
                {
                    vec2 _1162 = vec2(_1142, _1144);
                    float _1290;
                    do
                    {
                        if (abs(_1142 - _1144) < 0.100000001490116119384765625)
                        {
                            _1290 = length(_1147) - _1142;
                            break;
                        }
                        vec2 _1172 = abs(_1147);
                        vec2 _1180;
                        vec2 _1181;
                        if (_1172.x > _1172.y)
                        {
                            _1180 = _1172.yx;
                            _1181 = _1162.yx;
                        }
                        else
                        {
                            _1180 = _1172;
                            _1181 = _1162;
                        }
                        float _1186 = (_1181.y * _1181.y) - (_1181.x * _1181.x);
                        float _1189 = (_1181.x * _1180.x) / _1186;
                        float _1192 = (_1181.y * _1180.y) / _1186;
                        float _1193 = _1189 * _1189;
                        float _1194 = _1192 * _1192;
                        float _1196 = (_1193 + _1194) - 1.0;
                        float _1197 = _1196 * 0.3333333432674407958984375;
                        float _1199 = (_1197 * _1197) * _1197;
                        float _1200 = _1193 * _1194;
                        float _1202 = _1199 + (_1200 * 2.0);
                        float _1203 = _1199 + _1200;
                        float _1205 = _1189 + (_1189 * _1194);
                        float _1276;
                        if (_1203 < 0.0)
                        {
                            float _1212 = acos(_1202 / _1199) * 0.3333333432674407958984375;
                            float _1213 = cos(_1212);
                            float _1215 = sin(_1212) * 1.73205077648162841796875;
                            float _1216 = _1196 * (-0.3333333432674407958984375);
                            float _1221 = sqrt((_1216 * ((_1213 + _1215) + 2.0)) + _1193);
                            float _1226 = sqrt((_1216 * ((_1213 - _1215) + 2.0)) + _1193);
                            _1276 = (((_1226 + (float(int(sign(_1186))) * _1221)) + (abs(_1205) / (_1221 * _1226))) - _1189) * 0.5;
                        }
                        else
                        {
                            float _1241 = ((2.0 * _1189) * _1192) * sqrt(_1203);
                            float _1242 = _1202 + _1241;
                            float _1248 = float(int(sign(_1242))) * pow(abs(_1242), 0.3333333432674407958984375);
                            float _1249 = _1202 - _1241;
                            float _1255 = float(int(sign(_1249))) * pow(abs(_1249), 0.3333333432674407958984375);
                            float _1261 = (((-_1248) - _1255) - (_1196 * 1.33333337306976318359375)) + (2.0 * _1193);
                            float _1263 = (_1248 - _1255) * 1.73205077648162841796875;
                            float _1267 = sqrt((_1261 * _1261) + (_1263 * _1263));
                            _1276 = (((_1263 / sqrt(_1267 - _1261)) + ((2.0 * _1205) / _1267)) - _1189) * 0.5;
                        }
                        float _1281 = _1181.y * sqrt(1.0 - (_1276 * _1276));
                        _1290 = length(vec2(_1181.x * _1276, _1281) - _1180) * float(int(sign(_1180.y - _1281)));
                        break;
                    } while(false);
                    _1300 = _1290;
                    break;
                }
                vec2 _1292 = abs(_681) - _690;
                float _1293 = _1292.x;
                float _1294 = _1292.y;
                float _1295 = isnan(_1294) ? _1293 : (isnan(_1293) ? _1294 : max(_1293, _1294));
                bvec2 _1489 = isnan(_1292);
                bvec2 _1490 = isnan(vec2(0.0));
                vec2 _1491 = max(_1292, vec2(0.0));
                vec2 _1492 = vec2(_1489.x ? vec2(0.0).x : _1491.x, _1489.y ? vec2(0.0).y : _1491.y);
                _1300 = (isnan(0.0) ? _1295 : (isnan(_1295) ? 0.0 : min(_1295, 0.0))) + length(vec2(_1490.x ? _1292.x : _1492.x, _1490.y ? _1292.y : _1492.y));
                break;
            } while(false);
            float _1302 = _1300 * (_660 ? (-1.0) : 1.0);
            _1331 = clamp(0.5 - (_1302 / fwidth(_1302)), 0.0, 1.0);
        }
        else
        {
            vec2 _1307 = dFdx(_681);
            vec2 _1308 = dFdy(_681);
            vec2 _1311 = (_1307 * _1307) + (_1308 * _1308);
            bvec2 _1494 = isnan(_1311);
            bvec2 _1495 = isnan(vec2(9.9999996826552253889678874634872e-21));
            vec2 _1496 = max(_1311, vec2(9.9999996826552253889678874634872e-21));
            vec2 _1497 = vec2(_1494.x ? vec2(9.9999996826552253889678874634872e-21).x : _1496.x, _1494.y ? vec2(9.9999996826552253889678874634872e-21).y : _1496.y);
            vec2 _1313 = inversesqrt(vec2(_1495.x ? _1311.x : _1497.x, _1495.y ? _1311.y : _1497.y));
            vec2 _1314 = _681 * _1313;
            vec2 _1316 = (_648 * 0.5) * _1313;
            vec2 _1317 = _1314 + vec2(0.5);
            bvec2 _1499 = isnan(_1317);
            bvec2 _1500 = isnan(_1316);
            vec2 _1501 = min(_1317, _1316);
            vec2 _1502 = vec2(_1499.x ? _1316.x : _1501.x, _1499.y ? _1316.y : _1501.y);
            vec2 _1319 = _1314 - vec2(0.5);
            vec2 _1320 = -_1316;
            bvec2 _1504 = isnan(_1319);
            bvec2 _1505 = isnan(_1320);
            vec2 _1506 = max(_1319, _1320);
            vec2 _1507 = vec2(_1504.x ? _1320.x : _1506.x, _1504.y ? _1320.y : _1506.y);
            vec2 _1323 = clamp(vec2(_1500.x ? _1317.x : _1502.x, _1500.y ? _1317.y : _1502.y) - vec2(_1505.x ? _1319.x : _1507.x, _1505.y ? _1319.y : _1507.y), vec2(0.0), vec2(1.0));
            float _1326 = _1323.x * _1323.y;
            float _1330;
            if (_660)
            {
                _1330 = 1.0 - _1326;
            }
            else
            {
                _1330 = _1326;
            }
            _1331 = _1330;
        }
        _629 = vec4(_628.xyz * _1331, _628.w * _1331);
    }
    out_var_SV_Target = _628;
}

)GLSL";