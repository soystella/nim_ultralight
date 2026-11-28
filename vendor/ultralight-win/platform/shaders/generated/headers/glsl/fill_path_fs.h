// Generated shader header for fill_path_fs
// Generated from: fill_path.glsl

#pragma once

static const char* fill_path_fs_source = R"GLSL(#version 420

float _59;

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

layout(location = 0) in vec4 in_var_COLOR0;
layout(location = 2) in vec2 in_var_TEXCOORD1;
layout(location = 0) out vec4 out_var_SV_Target;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    vec4 _63;
    _63 = in_var_COLOR0;
    vec4 _64;
    for (uint _66 = 0u; _66 < uint(Uniforms.ClipData.x); _63 = _64, _66++)
    {
        vec2 _83 = vec4(_59, _59, spvWorkaroundRowMajor(Uniforms.Clip[_66])[2].x, spvWorkaroundRowMajor(Uniforms.Clip[_66])[3].x).zw;
        vec4 _88 = vec4(spvWorkaroundRowMajor(Uniforms.Clip[_66])[0].y, spvWorkaroundRowMajor(Uniforms.Clip[_66])[1].y, spvWorkaroundRowMajor(Uniforms.Clip[_66])[2].y, spvWorkaroundRowMajor(Uniforms.Clip[_66])[3].y);
        vec4 _90 = floor(_88 * vec4(1.52587890625e-05));
        vec4 _93 = floor(_88 - (_90 * 65536.0));
        bool _95 = spvWorkaroundRowMajor(Uniforms.Clip[_66])[2].w != 0.0;
        vec2 _116 = (((vec4(spvWorkaroundRowMajor(Uniforms.Clip[_66])[0].z, spvWorkaroundRowMajor(Uniforms.Clip[_66])[1].z, _59, _59).xy * in_var_TEXCOORD1.x) + (vec4(_59, _59, spvWorkaroundRowMajor(Uniforms.Clip[_66])[2].z, spvWorkaroundRowMajor(Uniforms.Clip[_66])[3].z).zw * in_var_TEXCOORD1.y)) + vec4(spvWorkaroundRowMajor(Uniforms.Clip[_66])[0].w, spvWorkaroundRowMajor(Uniforms.Clip[_66])[1].w, _59, _59).xy) - vec4(spvWorkaroundRowMajor(Uniforms.Clip[_66])[0].x, spvWorkaroundRowMajor(Uniforms.Clip[_66])[1].x, _59, _59).xy;
        float _766;
        if (any(greaterThan(_90 * _93, vec4(0.0))))
        {
            float _735;
            do
            {
                vec2 _125 = _83 * 0.5;
                float _126 = _125.x;
                float _127 = -_126;
                float _128 = _90.x;
                float _129 = _127 + _128;
                float _130 = _125.y;
                float _131 = -_130;
                float _132 = _93.x;
                float _133 = _131 + _132;
                vec2 _135 = _116 - vec2(_129, _133);
                bool _142;
                if ((_128 * _132) > 0.0)
                {
                    _142 = _116.x < _129;
                }
                else
                {
                    _142 = false;
                }
                bool _147;
                if (_142)
                {
                    _147 = _116.y <= _133;
                }
                else
                {
                    _147 = false;
                }
                if (_147)
                {
                    vec2 _150 = vec2(_128, _132);
                    float _278;
                    do
                    {
                        if (abs(_128 - _132) < 0.100000001490116119384765625)
                        {
                            _278 = length(_135) - _128;
                            break;
                        }
                        vec2 _160 = abs(_135);
                        vec2 _168;
                        vec2 _169;
                        if (_160.x > _160.y)
                        {
                            _168 = _160.yx;
                            _169 = _150.yx;
                        }
                        else
                        {
                            _168 = _160;
                            _169 = _150;
                        }
                        float _174 = (_169.y * _169.y) - (_169.x * _169.x);
                        float _177 = (_169.x * _168.x) / _174;
                        float _180 = (_169.y * _168.y) / _174;
                        float _181 = _177 * _177;
                        float _182 = _180 * _180;
                        float _184 = (_181 + _182) - 1.0;
                        float _185 = _184 * 0.3333333432674407958984375;
                        float _187 = (_185 * _185) * _185;
                        float _188 = _181 * _182;
                        float _190 = _187 + (_188 * 2.0);
                        float _191 = _187 + _188;
                        float _193 = _177 + (_177 * _182);
                        float _264;
                        if (_191 < 0.0)
                        {
                            float _200 = acos(_190 / _187) * 0.3333333432674407958984375;
                            float _201 = cos(_200);
                            float _203 = sin(_200) * 1.73205077648162841796875;
                            float _204 = _184 * (-0.3333333432674407958984375);
                            float _209 = sqrt((_204 * ((_201 + _203) + 2.0)) + _181);
                            float _214 = sqrt((_204 * ((_201 - _203) + 2.0)) + _181);
                            _264 = (((_214 + (float(int(sign(_174))) * _209)) + (abs(_193) / (_209 * _214))) - _177) * 0.5;
                        }
                        else
                        {
                            float _229 = ((2.0 * _177) * _180) * sqrt(_191);
                            float _230 = _190 + _229;
                            float _236 = float(int(sign(_230))) * pow(abs(_230), 0.3333333432674407958984375);
                            float _237 = _190 - _229;
                            float _243 = float(int(sign(_237))) * pow(abs(_237), 0.3333333432674407958984375);
                            float _249 = (((-_236) - _243) - (_184 * 1.33333337306976318359375)) + (2.0 * _181);
                            float _251 = (_236 - _243) * 1.73205077648162841796875;
                            float _255 = sqrt((_249 * _249) + (_251 * _251));
                            _264 = (((_251 / sqrt(_255 - _249)) + ((2.0 * _193) / _255)) - _177) * 0.5;
                        }
                        float _269 = _169.y * sqrt(1.0 - (_264 * _264));
                        _278 = length(vec2(_169.x * _264, _269) - _168) * float(int(sign(_168.y - _269)));
                        break;
                    } while(false);
                    _735 = _278;
                    break;
                }
                float _279 = _90.y;
                float _280 = _126 - _279;
                float _281 = _93.y;
                float _282 = _131 + _281;
                vec2 _284 = _116 - vec2(_280, _282);
                bool _291;
                if ((_279 * _281) > 0.0)
                {
                    _291 = _116.x >= _280;
                }
                else
                {
                    _291 = false;
                }
                bool _296;
                if (_291)
                {
                    _296 = _116.y <= _282;
                }
                else
                {
                    _296 = false;
                }
                if (_296)
                {
                    vec2 _299 = vec2(_279, _281);
                    float _427;
                    do
                    {
                        if (abs(_279 - _281) < 0.100000001490116119384765625)
                        {
                            _427 = length(_284) - _279;
                            break;
                        }
                        vec2 _309 = abs(_284);
                        vec2 _317;
                        vec2 _318;
                        if (_309.x > _309.y)
                        {
                            _317 = _309.yx;
                            _318 = _299.yx;
                        }
                        else
                        {
                            _317 = _309;
                            _318 = _299;
                        }
                        float _323 = (_318.y * _318.y) - (_318.x * _318.x);
                        float _326 = (_318.x * _317.x) / _323;
                        float _329 = (_318.y * _317.y) / _323;
                        float _330 = _326 * _326;
                        float _331 = _329 * _329;
                        float _333 = (_330 + _331) - 1.0;
                        float _334 = _333 * 0.3333333432674407958984375;
                        float _336 = (_334 * _334) * _334;
                        float _337 = _330 * _331;
                        float _339 = _336 + (_337 * 2.0);
                        float _340 = _336 + _337;
                        float _342 = _326 + (_326 * _331);
                        float _413;
                        if (_340 < 0.0)
                        {
                            float _349 = acos(_339 / _336) * 0.3333333432674407958984375;
                            float _350 = cos(_349);
                            float _352 = sin(_349) * 1.73205077648162841796875;
                            float _353 = _333 * (-0.3333333432674407958984375);
                            float _358 = sqrt((_353 * ((_350 + _352) + 2.0)) + _330);
                            float _363 = sqrt((_353 * ((_350 - _352) + 2.0)) + _330);
                            _413 = (((_363 + (float(int(sign(_323))) * _358)) + (abs(_342) / (_358 * _363))) - _326) * 0.5;
                        }
                        else
                        {
                            float _378 = ((2.0 * _326) * _329) * sqrt(_340);
                            float _379 = _339 + _378;
                            float _385 = float(int(sign(_379))) * pow(abs(_379), 0.3333333432674407958984375);
                            float _386 = _339 - _378;
                            float _392 = float(int(sign(_386))) * pow(abs(_386), 0.3333333432674407958984375);
                            float _398 = (((-_385) - _392) - (_333 * 1.33333337306976318359375)) + (2.0 * _330);
                            float _400 = (_385 - _392) * 1.73205077648162841796875;
                            float _404 = sqrt((_398 * _398) + (_400 * _400));
                            _413 = (((_400 / sqrt(_404 - _398)) + ((2.0 * _342) / _404)) - _326) * 0.5;
                        }
                        float _418 = _318.y * sqrt(1.0 - (_413 * _413));
                        _427 = length(vec2(_318.x * _413, _418) - _317) * float(int(sign(_317.y - _418)));
                        break;
                    } while(false);
                    _735 = _427;
                    break;
                }
                float _428 = _90.z;
                float _429 = _126 - _428;
                float _430 = _93.z;
                float _431 = _130 - _430;
                vec2 _433 = _116 - vec2(_429, _431);
                bool _440;
                if ((_428 * _430) > 0.0)
                {
                    _440 = _116.x >= _429;
                }
                else
                {
                    _440 = false;
                }
                bool _445;
                if (_440)
                {
                    _445 = _116.y >= _431;
                }
                else
                {
                    _445 = false;
                }
                if (_445)
                {
                    vec2 _448 = vec2(_428, _430);
                    float _576;
                    do
                    {
                        if (abs(_428 - _430) < 0.100000001490116119384765625)
                        {
                            _576 = length(_433) - _428;
                            break;
                        }
                        vec2 _458 = abs(_433);
                        vec2 _466;
                        vec2 _467;
                        if (_458.x > _458.y)
                        {
                            _466 = _458.yx;
                            _467 = _448.yx;
                        }
                        else
                        {
                            _466 = _458;
                            _467 = _448;
                        }
                        float _472 = (_467.y * _467.y) - (_467.x * _467.x);
                        float _475 = (_467.x * _466.x) / _472;
                        float _478 = (_467.y * _466.y) / _472;
                        float _479 = _475 * _475;
                        float _480 = _478 * _478;
                        float _482 = (_479 + _480) - 1.0;
                        float _483 = _482 * 0.3333333432674407958984375;
                        float _485 = (_483 * _483) * _483;
                        float _486 = _479 * _480;
                        float _488 = _485 + (_486 * 2.0);
                        float _489 = _485 + _486;
                        float _491 = _475 + (_475 * _480);
                        float _562;
                        if (_489 < 0.0)
                        {
                            float _498 = acos(_488 / _485) * 0.3333333432674407958984375;
                            float _499 = cos(_498);
                            float _501 = sin(_498) * 1.73205077648162841796875;
                            float _502 = _482 * (-0.3333333432674407958984375);
                            float _507 = sqrt((_502 * ((_499 + _501) + 2.0)) + _479);
                            float _512 = sqrt((_502 * ((_499 - _501) + 2.0)) + _479);
                            _562 = (((_512 + (float(int(sign(_472))) * _507)) + (abs(_491) / (_507 * _512))) - _475) * 0.5;
                        }
                        else
                        {
                            float _527 = ((2.0 * _475) * _478) * sqrt(_489);
                            float _528 = _488 + _527;
                            float _534 = float(int(sign(_528))) * pow(abs(_528), 0.3333333432674407958984375);
                            float _535 = _488 - _527;
                            float _541 = float(int(sign(_535))) * pow(abs(_535), 0.3333333432674407958984375);
                            float _547 = (((-_534) - _541) - (_482 * 1.33333337306976318359375)) + (2.0 * _479);
                            float _549 = (_534 - _541) * 1.73205077648162841796875;
                            float _553 = sqrt((_547 * _547) + (_549 * _549));
                            _562 = (((_549 / sqrt(_553 - _547)) + ((2.0 * _491) / _553)) - _475) * 0.5;
                        }
                        float _567 = _467.y * sqrt(1.0 - (_562 * _562));
                        _576 = length(vec2(_467.x * _562, _567) - _466) * float(int(sign(_466.y - _567)));
                        break;
                    } while(false);
                    _735 = _576;
                    break;
                }
                float _577 = _90.w;
                float _578 = _127 + _577;
                float _579 = _93.w;
                float _580 = _130 - _579;
                vec2 _582 = _116 - vec2(_578, _580);
                bool _589;
                if ((_577 * _579) > 0.0)
                {
                    _589 = _116.x < _578;
                }
                else
                {
                    _589 = false;
                }
                bool _594;
                if (_589)
                {
                    _594 = _116.y > _580;
                }
                else
                {
                    _594 = false;
                }
                if (_594)
                {
                    vec2 _597 = vec2(_577, _579);
                    float _725;
                    do
                    {
                        if (abs(_577 - _579) < 0.100000001490116119384765625)
                        {
                            _725 = length(_582) - _577;
                            break;
                        }
                        vec2 _607 = abs(_582);
                        vec2 _615;
                        vec2 _616;
                        if (_607.x > _607.y)
                        {
                            _615 = _607.yx;
                            _616 = _597.yx;
                        }
                        else
                        {
                            _615 = _607;
                            _616 = _597;
                        }
                        float _621 = (_616.y * _616.y) - (_616.x * _616.x);
                        float _624 = (_616.x * _615.x) / _621;
                        float _627 = (_616.y * _615.y) / _621;
                        float _628 = _624 * _624;
                        float _629 = _627 * _627;
                        float _631 = (_628 + _629) - 1.0;
                        float _632 = _631 * 0.3333333432674407958984375;
                        float _634 = (_632 * _632) * _632;
                        float _635 = _628 * _629;
                        float _637 = _634 + (_635 * 2.0);
                        float _638 = _634 + _635;
                        float _640 = _624 + (_624 * _629);
                        float _711;
                        if (_638 < 0.0)
                        {
                            float _647 = acos(_637 / _634) * 0.3333333432674407958984375;
                            float _648 = cos(_647);
                            float _650 = sin(_647) * 1.73205077648162841796875;
                            float _651 = _631 * (-0.3333333432674407958984375);
                            float _656 = sqrt((_651 * ((_648 + _650) + 2.0)) + _628);
                            float _661 = sqrt((_651 * ((_648 - _650) + 2.0)) + _628);
                            _711 = (((_661 + (float(int(sign(_621))) * _656)) + (abs(_640) / (_656 * _661))) - _624) * 0.5;
                        }
                        else
                        {
                            float _676 = ((2.0 * _624) * _627) * sqrt(_638);
                            float _677 = _637 + _676;
                            float _683 = float(int(sign(_677))) * pow(abs(_677), 0.3333333432674407958984375);
                            float _684 = _637 - _676;
                            float _690 = float(int(sign(_684))) * pow(abs(_684), 0.3333333432674407958984375);
                            float _696 = (((-_683) - _690) - (_631 * 1.33333337306976318359375)) + (2.0 * _628);
                            float _698 = (_683 - _690) * 1.73205077648162841796875;
                            float _702 = sqrt((_696 * _696) + (_698 * _698));
                            _711 = (((_698 / sqrt(_702 - _696)) + ((2.0 * _640) / _702)) - _624) * 0.5;
                        }
                        float _716 = _616.y * sqrt(1.0 - (_711 * _711));
                        _725 = length(vec2(_616.x * _711, _716) - _615) * float(int(sign(_615.y - _716)));
                        break;
                    } while(false);
                    _735 = _725;
                    break;
                }
                vec2 _727 = abs(_116) - _125;
                float _728 = _727.x;
                float _729 = _727.y;
                float _730 = isnan(_729) ? _728 : (isnan(_728) ? _729 : max(_728, _729));
                bvec2 _785 = isnan(_727);
                bvec2 _786 = isnan(vec2(0.0));
                vec2 _787 = max(_727, vec2(0.0));
                vec2 _788 = vec2(_785.x ? vec2(0.0).x : _787.x, _785.y ? vec2(0.0).y : _787.y);
                _735 = (isnan(0.0) ? _730 : (isnan(_730) ? 0.0 : min(_730, 0.0))) + length(vec2(_786.x ? _727.x : _788.x, _786.y ? _727.y : _788.y));
                break;
            } while(false);
            float _737 = _735 * (_95 ? (-1.0) : 1.0);
            _766 = clamp(0.5 - (_737 / fwidth(_737)), 0.0, 1.0);
        }
        else
        {
            vec2 _742 = dFdx(_116);
            vec2 _743 = dFdy(_116);
            vec2 _746 = (_742 * _742) + (_743 * _743);
            bvec2 _790 = isnan(_746);
            bvec2 _791 = isnan(vec2(9.9999996826552253889678874634872e-21));
            vec2 _792 = max(_746, vec2(9.9999996826552253889678874634872e-21));
            vec2 _793 = vec2(_790.x ? vec2(9.9999996826552253889678874634872e-21).x : _792.x, _790.y ? vec2(9.9999996826552253889678874634872e-21).y : _792.y);
            vec2 _748 = inversesqrt(vec2(_791.x ? _746.x : _793.x, _791.y ? _746.y : _793.y));
            vec2 _749 = _116 * _748;
            vec2 _751 = (_83 * 0.5) * _748;
            vec2 _752 = _749 + vec2(0.5);
            bvec2 _795 = isnan(_752);
            bvec2 _796 = isnan(_751);
            vec2 _797 = min(_752, _751);
            vec2 _798 = vec2(_795.x ? _751.x : _797.x, _795.y ? _751.y : _797.y);
            vec2 _754 = _749 - vec2(0.5);
            vec2 _755 = -_751;
            bvec2 _800 = isnan(_754);
            bvec2 _801 = isnan(_755);
            vec2 _802 = max(_754, _755);
            vec2 _803 = vec2(_800.x ? _755.x : _802.x, _800.y ? _755.y : _802.y);
            vec2 _758 = clamp(vec2(_796.x ? _752.x : _798.x, _796.y ? _752.y : _798.y) - vec2(_801.x ? _754.x : _803.x, _801.y ? _754.y : _803.y), vec2(0.0), vec2(1.0));
            float _761 = _758.x * _758.y;
            float _765;
            if (_95)
            {
                _765 = 1.0 - _761;
            }
            else
            {
                _765 = _761;
            }
            _766 = _765;
        }
        _64 = vec4(_63.xyz * _766, _63.w * _766);
    }
    out_var_SV_Target = _63;
}

)GLSL";