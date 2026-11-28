#pragma clang diagnostic ignored "-Wmissing-prototypes"
#pragma clang diagnostic ignored "-Wmissing-braces"

#include <metal_stdlib>
#include <simd/simd.h>

using namespace metal;

template<typename T, size_t Num>
struct spvUnsafeArray
{
    T elements[Num ? Num : 1];
    
    thread T& operator [] (size_t pos) thread
    {
        return elements[pos];
    }
    constexpr const thread T& operator [] (size_t pos) const thread
    {
        return elements[pos];
    }
    
    device T& operator [] (size_t pos) device
    {
        return elements[pos];
    }
    constexpr const device T& operator [] (size_t pos) const device
    {
        return elements[pos];
    }
    
    constexpr const constant T& operator [] (size_t pos) const constant
    {
        return elements[pos];
    }
    
    threadgroup T& operator [] (size_t pos) threadgroup
    {
        return elements[pos];
    }
    constexpr const threadgroup T& operator [] (size_t pos) const threadgroup
    {
        return elements[pos];
    }
};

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

constant float _203 = {};

struct main0_out
{
    float4 out_var_SV_Target [[color(0)]];
};

struct main0_in
{
    float4 in_var_COLOR0 [[user(locn0)]];
    float2 in_var_TEXCOORD1 [[user(locn2)]];
    float4 in_var_COLOR1 [[user(locn3)]];
    float4 in_var_COLOR2 [[user(locn4)]];
    float4 in_var_COLOR3 [[user(locn5)]];
    float4 in_var_COLOR4 [[user(locn6)]];
    float4 in_var_COLOR5 [[user(locn7)]];
    float4 in_var_COLOR6 [[user(locn8)]];
    float4 in_var_COLOR7 [[user(locn9)]];
};

fragment main0_out main0(main0_in in [[stage_in]], constant type_Uniforms& Uniforms [[buffer(0)]], texture2d<float> Texture0 [[texture(0)]], texture2d<float> Texture2 [[texture(2)]], texture2d<uint> IndexTexture [[texture(3)]])
{
    main0_out out = {};
    uint _227 = uint(in.in_var_COLOR1.x + 0.5);
    float4 _7286;
    if (_227 == 255u)
    {
        uint4 _7240 = IndexTexture.read(uint2(int2(0)), 0);
        float4 _7244 = Texture2.read(uint2(int2(0)), 0);
        uint _7246 = min(_7240.x, 8u);
        float _7248;
        _7248 = 0.0;
        for (uint _7251 = 0u; _7251 < _7246; )
        {
            _7248 += Texture0.read(uint2(int3(int(1u + _7251), 0, 0).xy), 0).x;
            _7251++;
            continue;
        }
        float2 _7269 = floor(in.in_var_TEXCOORD1 * float2(0.125));
        float _7276 = float((uint(_7269.x) + uint(_7269.y)) & 1u);
        _7286 = float4(mix(Texture0.read(uint2(int2(0)), 0).x, _7244.x, _7276), mix(_7248, _7244.y, _7276), mix((float(_7240.z) * 0.0009765625) * float(_7240.w == 65535u), _7244.z, _7276), 1.0);
    }
    else
    {
        float4 _7238;
        if (_227 == 6u)
        {
            float4 _7237;
            do
            {
                uint _7113 = uint(in.in_var_COLOR1.y + 0.5);
                float2 _7117 = (in.in_var_TEXCOORD1 * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                int2 _7121 = int2(in.in_var_COLOR3.xy);
                float2 _7122 = _7117 - float2(0.5);
                int2 _7124 = int2(floor(_7122));
                float2 _7126 = _7122 - float2(_7124);
                int2 _7127 = int2(in.in_var_COLOR3.zw) - int2(1);
                float4 _7150 = float4(_7126.x);
                float4 _7169 = mix(mix(Texture0.read(uint2(int3(clamp(_7124, int2(0), _7127) + _7121, 0).xy), 0), Texture0.read(uint2(int3(clamp(_7124 + int2(1, 0), int2(0), _7127) + _7121, 0).xy), 0), _7150), mix(Texture0.read(uint2(int3(clamp(_7124 + int2(0, 1), int2(0), _7127) + _7121, 0).xy), 0), Texture0.read(uint2(int3(clamp(_7124 + int2(1), int2(0), _7127) + _7121, 0).xy), 0), _7150), float4(_7126.y));
                bool _7173 = _7113 == 2u;
                float _7189;
                float _7190;
                if (_7173)
                {
                    float4 _7185 = Texture0.read(uint2(int3(clamp(int2(floor(_7117)), int2(0), _7127) + _7121, 0).xy), 0);
                    _7189 = _7185.y;
                    _7190 = -_7185.x;
                }
                else
                {
                    _7189 = _7169.y;
                    _7190 = -_7169.x;
                }
                if (_7113 == 1u)
                {
                    _7237 = float4(_7189, _7189, _7189, 1.0);
                    break;
                }
                if (_7173)
                {
                    float _7203 = floor((fast::clamp((_7190 + in.in_var_COLOR1.z) / (2.0 * in.in_var_COLOR1.z), 0.0, 1.0) * 65535.0) + 0.5);
                    float _7205 = floor(_7203 * 0.00390625);
                    _7237 = float4(_7205 * 0.0039215688593685626983642578125, (_7203 - (_7205 * 256.0)) * 0.0039215688593685626983642578125, _7189, 1.0);
                    break;
                }
                float _7212 = precise::max(fwidth(_7190), 9.9999997473787516355514526367188e-05);
                float _7217 = abs(_7190);
                _7237 = float4(mix((mix(float3(0.64999997615814208984375, 0.85000002384185791015625, 1.0), float3(0.89999997615814208984375, 0.60000002384185791015625, 0.300000011920928955078125), float3(smoothstep(-_7212, _7212, _7190))) * (1.0 - exp((-0.25) * _7217))) * (0.800000011920928955078125 + (0.20000000298023223876953125 * cos(1.57079601287841796875 * _7190))), float3(1.0), float3(1.0 - smoothstep(0.75 - _7212, 0.75 + _7212, _7217))), 1.0);
                break;
            } while(false);
            _7238 = _7237;
        }
        else
        {
            float4 _7105;
            if (_227 == 5u)
            {
                float4 _7104;
                do
                {
                    if (in.in_var_COLOR1.y < (-0.5))
                    {
                        _7104 = float4(-in.in_var_COLOR4.x, 0.0, 0.0, 0.0);
                        break;
                    }
                    bool _5097 = in.in_var_COLOR4.w > 0.5;
                    float2 _5101 = (in.in_var_TEXCOORD1 * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                    float2 _5102 = float2(1.0) / in.in_var_COLOR2.xy;
                    float _5105 = abs(in.in_var_COLOR2.x);
                    float _5108 = abs(in.in_var_COLOR2.y);
                    float _5109 = _5101.x;
                    float _5110 = 0.5 * _5105;
                    float _5111 = _5109 - _5110;
                    float _5112 = _5101.y;
                    float _5114 = _5112 - (0.5 * _5108);
                    float _5115 = _5105 * in.in_var_COLOR4.x;
                    float _5116 = _5108 * in.in_var_COLOR4.x;
                    uint _5119 = uint(in.in_var_COLOR1.z);
                    uint _5122 = uint(in.in_var_COLOR1.w);
                    uint _5127 = uint(in.in_var_COLOR3.w);
                    float _5135 = in.in_var_COLOR3.z - 1.0;
                    uint _5137 = uint(fast::clamp(floor((_5112 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                    uint _5143 = uint(fast::clamp(floor(((_5112 - _5116) - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                    uint _5149 = uint(fast::clamp(floor(((_5112 + _5116) - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                    float2 _5151;
                    float2 _5154;
                    float2 _5156;
                    float2 _5158;
                    float _5160;
                    int _5162;
                    float2 _5164;
                    float2 _5166;
                    float _5168;
                    float2 _5170;
                    float2 _5172;
                    float2 _5174;
                    float _5176;
                    float _5178;
                    _5151 = float2(0.0);
                    _5154 = float2(0.0);
                    _5156 = float2(0.0);
                    _5158 = float2(0.0);
                    _5160 = 0.0;
                    _5162 = 0;
                    _5164 = float2(0.0);
                    _5166 = float2(0.0);
                    _5168 = 0.0;
                    _5170 = float2(0.0);
                    _5172 = float2(0.0);
                    _5174 = float2(0.0);
                    _5176 = 1000000015047466219876688855040.0;
                    _5178 = 1000000015047466219876688855040.0;
                    float2 _5152;
                    float2 _5155;
                    float2 _5157;
                    float2 _5159;
                    float _5161;
                    int _5163;
                    float2 _5165;
                    float2 _5167;
                    float _5169;
                    float2 _5171;
                    float2 _5173;
                    float2 _5175;
                    float _5177;
                    float _5179;
                    for (uint _5180 = _5143; _5180 <= _5149; _5151 = _5152, _5154 = _5155, _5156 = _5157, _5158 = _5159, _5160 = _5161, _5162 = _5163, _5164 = _5165, _5166 = _5167, _5168 = _5169, _5170 = _5171, _5172 = _5173, _5174 = _5175, _5176 = _5177, _5178 = _5179, _5180++)
                    {
                        uint _5185 = _5127 + _5180;
                        uint4 _5193 = IndexTexture.read(uint2(int3(int(_5185 & 4095u), int(_5185 >> 12u), 0).xy), 0);
                        uint _5194 = _5193.x;
                        uint _5195 = _5193.y;
                        bool _5196 = _5180 == _5137;
                        float _5199 = (_5109 + _5115) + (_5196 ? _5110 : 0.0);
                        _5152 = _5151;
                        _5155 = _5154;
                        _5179 = _5178;
                        _5157 = _5156;
                        _5177 = _5176;
                        _5159 = _5158;
                        _5163 = _5162;
                        _5161 = _5160;
                        _5165 = _5164;
                        _5167 = _5166;
                        _5169 = _5168;
                        _5171 = _5170;
                        _5173 = _5172;
                        _5175 = _5174;
                        float2 _5201;
                        float2 _5203;
                        float _5204;
                        float2 _5205;
                        float _5206;
                        float2 _5207;
                        int _5208;
                        float _5209;
                        float2 _5212;
                        float2 _5213;
                        float _5214;
                        float2 _5215;
                        float2 _5216;
                        float2 _5217;
                        for (uint _5210 = 0u; _5210 < _5195; _5152 = _5201, _5155 = _5203, _5179 = _5204, _5157 = _5205, _5177 = _5206, _5159 = _5207, _5163 = _5208, _5161 = _5209, _5210++, _5165 = _5212, _5167 = _5213, _5169 = _5214, _5171 = _5215, _5173 = _5216, _5175 = _5217)
                        {
                            uint _5222 = (_5122 + _5194) + _5210;
                            uint4 _214 = IndexTexture.read(uint2(int3(int((_5222 >> 2u) & 4095u), int(_5222 >> 14u), 0).xy), 0);
                            uint _5236 = _5119 + (2u * _214[_5222 & 3u]);
                            float4 _5244 = Texture0.read(uint2(int3(int(_5236 & 4095u), int(_5236 >> 12u), 0).xy), 0);
                            uint _5245 = _5236 + 1u;
                            float4 _5253 = Texture0.read(uint2(int3(int(_5245 & 4095u), int(_5245 >> 12u), 0).xy), 0);
                            float _5254 = _5244.x;
                            float _5255 = _5253.x;
                            if (precise::min(_5254, _5255) >= _5199)
                            {
                                break;
                            }
                            bool _5265;
                            if (_5196)
                            {
                                _5265 = _5244.y != _5253.y;
                            }
                            else
                            {
                                _5265 = false;
                            }
                            if (_5265)
                            {
                                float _5276;
                                float _5277;
                                float _5268 = _5244.y;
                                float _5269 = _5244.z;
                                float _5270 = _5244.w;
                                float _5271 = _5253.y;
                                float _5549;
                                do
                                {
                                    float _5274 = _5111 + _5105;
                                    float _5275 = _5114 + _5108;
                                    _5276 = precise::min(_5268, _5271);
                                    _5277 = precise::max(_5268, _5271);
                                    bool _5283;
                                    if (!(_5277 <= _5114))
                                    {
                                        _5283 = _5276 >= _5275;
                                    }
                                    else
                                    {
                                        _5283 = true;
                                    }
                                    if (_5283)
                                    {
                                        _5549 = 0.0;
                                        break;
                                    }
                                    float _5286 = _5255 - _5254;
                                    float _5287 = _5271 - _5268;
                                    if (_5254 == _5255)
                                    {
                                        _5549 = -((!(_5254 < _5274)) ? 0.0 : ((float(int(sign(_5287))) * precise::min(_5105, _5274 - _5254)) * (precise::min(_5277, _5275) - precise::max(_5276, _5114))));
                                        break;
                                    }
                                    float _5309 = 2.0 * (_5270 - _5268);
                                    float _5310 = _5309 * _5309;
                                    float _5311 = 4.0 * ((_5268 + _5271) - (2.0 * _5270));
                                    float _5317 = float(int(sign(_5287)));
                                    float _5321 = _5309 + (_5317 * sqrt(precise::max(_5310 - (_5311 * (_5268 - _5114)), 0.0)));
                                    float _5329;
                                    if (_5321 != 0.0)
                                    {
                                        _5329 = (2.0 * (_5114 - _5268)) / _5321;
                                    }
                                    else
                                    {
                                        _5329 = 0.0;
                                    }
                                    float _5336 = _5309 + (_5317 * sqrt(precise::max(_5310 - (_5311 * (_5268 - _5275)), 0.0)));
                                    float _5344;
                                    if (_5336 != 0.0)
                                    {
                                        _5344 = (2.0 * (_5275 - _5268)) / _5336;
                                    }
                                    else
                                    {
                                        _5344 = 0.0;
                                    }
                                    bool _5345 = _5287 > 0.0;
                                    float _5346 = _5345 ? _5329 : _5344;
                                    float _5347 = _5345 ? _5344 : _5329;
                                    float _5348 = fast::clamp(_5346, 0.0, 1.0);
                                    float _5351 = mix(mix(_5254, _5269, _5348), mix(_5269, _5255, _5348), _5348);
                                    float _5354 = mix(mix(_5268, _5270, _5348), mix(_5270, _5271, _5348), _5348);
                                    float _5355 = fast::clamp(_5347, 0.0, 1.0);
                                    float _5358 = mix(mix(_5254, _5269, _5355), mix(_5269, _5255, _5355), _5355);
                                    float _5361 = mix(mix(_5268, _5270, _5355), mix(_5270, _5271, _5355), _5355);
                                    if (precise::max(_5351, _5358) <= _5111)
                                    {
                                        _5549 = -((_5361 - _5354) * _5105);
                                        break;
                                    }
                                    bool _5374 = _5286 > 0.0;
                                    float _5375 = _5374 ? 0.0 : 1.0;
                                    float _5376 = _5374 ? _5255 : _5254;
                                    float _5377 = _5374 ? _5254 : _5255;
                                    float _5378 = _5374 ? _5274 : _5111;
                                    float _5379 = _5374 ? _5111 : _5274;
                                    float _5381 = 2.0 * (_5269 - _5254);
                                    float _5382 = _5381 * _5381;
                                    float _5383 = 4.0 * ((_5254 + _5255) - (2.0 * _5269));
                                    float _5389 = float(int(sign(_5286)));
                                    float _5393 = _5381 + (_5389 * sqrt(precise::max(_5382 - (_5383 * (_5254 - _5379)), 0.0)));
                                    float _5401;
                                    if (_5393 != 0.0)
                                    {
                                        _5401 = (2.0 * (_5379 - _5254)) / _5393;
                                    }
                                    else
                                    {
                                        _5401 = 0.0;
                                    }
                                    float _5408 = _5381 + (_5389 * sqrt(precise::max(_5382 - (_5383 * (_5254 - _5378)), 0.0)));
                                    float _5416;
                                    if (_5408 != 0.0)
                                    {
                                        _5416 = (2.0 * (_5378 - _5254)) / _5408;
                                    }
                                    else
                                    {
                                        _5416 = 0.0;
                                    }
                                    float _5427;
                                    if (_5377 >= _5379)
                                    {
                                        _5427 = _5375;
                                    }
                                    else
                                    {
                                        float _5426;
                                        if (_5376 <= _5379)
                                        {
                                            _5426 = 1.0 - _5375;
                                        }
                                        else
                                        {
                                            _5426 = _5401;
                                        }
                                        _5427 = _5426;
                                    }
                                    float _5438;
                                    if (_5377 >= _5378)
                                    {
                                        _5438 = _5375;
                                    }
                                    else
                                    {
                                        float _5437;
                                        if (_5376 <= _5378)
                                        {
                                            _5437 = 1.0 - _5375;
                                        }
                                        else
                                        {
                                            _5437 = _5416;
                                        }
                                        _5438 = _5437;
                                    }
                                    float _5440 = fast::clamp(precise::max(_5346, _5427), 0.0, 1.0);
                                    float _5442 = fast::clamp(precise::min(_5347, _5438), 0.0, 1.0);
                                    bool _5443 = _5346 >= _5427;
                                    bool _5444 = _5347 <= _5438;
                                    float _5451;
                                    if (_5443)
                                    {
                                        _5451 = _5351;
                                    }
                                    else
                                    {
                                        _5451 = mix(mix(_5254, _5269, _5440), mix(_5269, _5255, _5440), _5440);
                                    }
                                    float _5458;
                                    if (_5443)
                                    {
                                        _5458 = _5354;
                                    }
                                    else
                                    {
                                        _5458 = mix(mix(_5268, _5270, _5440), mix(_5270, _5271, _5440), _5440);
                                    }
                                    float _5465;
                                    if (_5444)
                                    {
                                        _5465 = _5358;
                                    }
                                    else
                                    {
                                        _5465 = mix(mix(_5254, _5269, _5442), mix(_5269, _5255, _5442), _5442);
                                    }
                                    float _5472;
                                    if (_5444)
                                    {
                                        _5472 = _5361;
                                    }
                                    else
                                    {
                                        _5472 = mix(mix(_5268, _5270, _5442), mix(_5270, _5271, _5442), _5442);
                                    }
                                    float _5504;
                                    if (_5374)
                                    {
                                        float _5503;
                                        if (_5440 > 0.0)
                                        {
                                            float _5500;
                                            if (_5345)
                                            {
                                                _5500 = _5458 - precise::max(_5114, _5268);
                                            }
                                            else
                                            {
                                                _5500 = precise::min(_5275, _5268) - _5458;
                                            }
                                            _5503 = (_5317 * _5500) * _5105;
                                        }
                                        else
                                        {
                                            _5503 = 0.0;
                                        }
                                        _5504 = _5503;
                                    }
                                    else
                                    {
                                        float _5489;
                                        if (_5442 < 1.0)
                                        {
                                            float _5486;
                                            if (_5345)
                                            {
                                                _5486 = precise::min(_5275, _5271) - _5472;
                                            }
                                            else
                                            {
                                                _5486 = _5472 - precise::max(_5114, _5271);
                                            }
                                            _5489 = (_5317 * _5486) * _5105;
                                        }
                                        else
                                        {
                                            _5489 = 0.0;
                                        }
                                        _5504 = _5489;
                                    }
                                    float _5507 = 0.5 * (_5451 + _5465);
                                    float _5511 = 0.5 * (_5440 + _5442);
                                    float _5514 = mix(mix(_5254, _5269, _5511), mix(_5269, _5255, _5511), _5511);
                                    float _5517 = mix(mix(_5268, _5270, _5511), mix(_5270, _5271, _5511), _5511);
                                    float _5518 = _5514 - _5507;
                                    float _5521 = _5517 - (0.5 * (_5458 + _5472));
                                    bool _5531;
                                    if (sqrt((_5518 * _5518) + (_5521 * _5521)) > (_5105 * 0.03125))
                                    {
                                        _5531 = _5442 > _5440;
                                    }
                                    else
                                    {
                                        _5531 = false;
                                    }
                                    float _5545;
                                    if (_5531)
                                    {
                                        _5545 = ((_5274 - (0.5 * (_5451 + _5514))) * (_5517 - _5458)) + ((_5274 - (0.5 * (_5514 + _5465))) * (_5472 - _5517));
                                    }
                                    else
                                    {
                                        _5545 = (_5274 - _5507) * (_5472 - _5458);
                                    }
                                    _5549 = -((precise::min(_5351, _5358) >= _5274) ? 0.0 : (_5504 + _5545));
                                    break;
                                } while(false);
                                bool _5555;
                                if (_5112 >= _5276)
                                {
                                    _5555 = _5112 < _5277;
                                }
                                else
                                {
                                    _5555 = false;
                                }
                                int _5596;
                                if (_5555)
                                {
                                    float _5562 = 2.0 * (_5270 - _5268);
                                    float _5575 = _5562 + (float(int(sign(_5271 - _5268))) * sqrt(precise::max((_5562 * _5562) - ((4.0 * ((_5268 + _5271) - (2.0 * _5270))) * (_5268 - _5112)), 0.0)));
                                    float _5583;
                                    if (_5575 != 0.0)
                                    {
                                        _5583 = (2.0 * (_5112 - _5268)) / _5575;
                                    }
                                    else
                                    {
                                        _5583 = 0.0;
                                    }
                                    float _5584 = fast::clamp(_5583, 0.0, 1.0);
                                    int _5595;
                                    if (mix(mix(_5254, _5269, _5584), mix(_5269, _5255, _5584), _5584) < _5109)
                                    {
                                        _5595 = _5163 + ((_5271 > _5268) ? 1 : (-1));
                                    }
                                    else
                                    {
                                        _5595 = _5163;
                                    }
                                    _5596 = _5595;
                                }
                                else
                                {
                                    _5596 = _5163;
                                }
                                _5208 = _5596;
                                _5209 = _5161 + _5549;
                            }
                            else
                            {
                                _5208 = _5163;
                                _5209 = _5161;
                            }
                            if (precise::max(_5254, _5255) < (_5109 - _5115))
                            {
                                _5201 = _5152;
                                _5203 = _5155;
                                _5204 = _5179;
                                _5205 = _5157;
                                _5206 = _5177;
                                _5207 = _5159;
                                _5212 = _5165;
                                _5213 = _5167;
                                _5214 = _5169;
                                _5215 = _5171;
                                _5216 = _5173;
                                _5217 = _5175;
                                continue;
                            }
                            float2 _5604 = (_5244.xy - in.in_var_COLOR2.zw) * _5102;
                            float2 _5607 = (_5244.zw - in.in_var_COLOR2.zw) * _5102;
                            float2 _5610 = (_5253.xy - in.in_var_COLOR2.zw) * _5102;
                            float2 _5611 = _5607 - _5604;
                            float2 _5614 = (_5604 - (_5607 * 2.0)) + _5610;
                            float2 _5615 = _5604 - in.in_var_TEXCOORD1;
                            float _5616 = dot(_5614, _5614);
                            float _5617 = dot(_5611, _5611);
                            float _5772;
                            if (_5616 <= (9.999999717180685365747194737196e-10 * _5617))
                            {
                                float2 _5765 = _5610 - _5604;
                                _5772 = fast::clamp(dot(in.in_var_TEXCOORD1 - _5604, _5765) / precise::max(dot(_5765, _5765), 1.0000000031710768509710513471353e-30), 0.0, 1.0);
                            }
                            else
                            {
                                float _5623 = 1.0 / _5616;
                                float _5626 = (3.0 * dot(_5611, _5614)) * _5623;
                                float _5630 = ((2.0 * _5617) + dot(_5615, _5614)) * _5623;
                                float _5633 = _5626 * (-0.3333333432674407958984375);
                                float _5636 = _5630 - ((_5626 * _5626) * 0.3333333432674407958984375);
                                float _5643 = ((_5626 * (((2.0 * _5626) * _5626) - (9.0 * _5630))) * 0.037037037312984466552734375) + (dot(_5615, _5611) * _5623);
                                float _5648 = (_5643 * _5643) + (((_5636 * _5636) * _5636) * 0.1481481492519378662109375);
                                float _5708;
                                float _5709;
                                if (_5648 >= 0.0)
                                {
                                    float _5685 = sqrt(_5648);
                                    float _5691;
                                    if (_5643 >= 0.0)
                                    {
                                        _5691 = _5685;
                                    }
                                    else
                                    {
                                        _5691 = -_5685;
                                    }
                                    float _5693 = (-0.5) * (_5643 + _5691);
                                    float _5698 = ((_5693 < 0.0) ? (-1.0) : 1.0) * powr(abs(_5693), 0.3333333432674407958984375);
                                    float _5707;
                                    if (_5698 == 0.0)
                                    {
                                        _5707 = _5633;
                                    }
                                    else
                                    {
                                        _5707 = (_5698 - (_5636 / (3.0 * _5698))) + _5633;
                                    }
                                    _5708 = _5707;
                                    _5709 = _5707;
                                }
                                else
                                {
                                    float _5654 = sqrt(_5636 * (-0.3333333432674407958984375));
                                    float _5659 = fast::clamp(((-0.5) * _5643) / ((_5654 * _5654) * _5654), -1.0, 1.0);
                                    float _5661 = sqrt(1.0 + _5659);
                                    float _5663 = sqrt(1.0 - _5659);
                                    _5708 = ((-_5654) * (((((((((-0.004137463867664337158203125) * _5663) + 0.02655626647174358367919921875) * _5663) - 0.10604290664196014404296875) * _5663) + 0.815664112567901611328125) * _5663) + 1.0)) + _5633;
                                    _5709 = (_5654 * (((((((((-0.004137463867664337158203125) * _5661) + 0.02655626647174358367919921875) * _5661) - 0.10604290664196014404296875) * _5661) + 0.815664112567901611328125) * _5661) + 1.0)) + _5633;
                                }
                                float _5710 = fast::clamp(_5709, 0.0, 1.0);
                                float _5711 = fast::clamp(_5708, 0.0, 1.0);
                                float2 _5713 = _5611 * 2.0;
                                float2 _5716 = (((_5614 * _5710) + _5713) * _5710) + _5615;
                                float2 _5720 = (((_5614 * _5711) + _5713) * _5711) + _5615;
                                float _5724 = (dot(_5720, _5720) < dot(_5716, _5716)) ? _5711 : _5710;
                                float2 _5725 = _5614 * _5724;
                                float2 _5728 = ((_5725 + _5713) * _5724) + _5615;
                                float2 _5729 = _5725 + _5611;
                                float _5734 = (2.0 * dot(_5729, _5729)) + dot(_5728, _5614);
                                float _5742;
                                if (_5734 > 0.0)
                                {
                                    _5742 = fast::clamp((-dot(_5728, _5729)) / _5734, -0.25, 0.25);
                                }
                                else
                                {
                                    _5742 = 0.0;
                                }
                                float _5744 = fast::clamp(_5724 + _5742, 0.0, 1.0);
                                float2 _5745 = _5614 * _5744;
                                float2 _5748 = ((_5745 + _5713) * _5744) + _5615;
                                float2 _5749 = _5745 + _5611;
                                float _5754 = (2.0 * dot(_5749, _5749)) + dot(_5748, _5614);
                                float _5762;
                                if (_5754 > 0.0)
                                {
                                    _5762 = fast::clamp((-dot(_5748, _5749)) / _5754, -0.25, 0.25);
                                }
                                else
                                {
                                    _5762 = 0.0;
                                }
                                _5772 = fast::clamp(_5744 + _5762, 0.0, 1.0);
                            }
                            float2 _5773 = _5614 * _5772;
                            float2 _5777 = ((_5773 + (_5611 * 2.0)) * _5772) + _5615;
                            float2 _5778 = in.in_var_TEXCOORD1 + _5777;
                            float2 _5779 = _5611 + _5773;
                            float _5780 = dot(_5779, _5779);
                            float2 _5787;
                            if (_5780 > 1.0000000195414813782625560981111e-24)
                            {
                                _5787 = _5779 * rsqrt(_5780);
                            }
                            else
                            {
                                _5787 = float2(1.0, 0.0);
                            }
                            float2 _5791 = float2(-_5787.y, _5787.x);
                            float _5792 = length(_5777);
                            float2 _5800;
                            if (_5792 > 9.9999997473787516355514526367188e-05)
                            {
                                _5800 = (in.in_var_TEXCOORD1 - _5778) / float2(_5792);
                            }
                            else
                            {
                                _5800 = _5791;
                            }
                            float2 _5854;
                            float2 _5855;
                            float _5856;
                            float2 _5857;
                            float _5858;
                            float2 _5859;
                            float2 _5860;
                            float2 _5861;
                            float _5862;
                            float2 _5863;
                            float2 _5864;
                            float2 _5865;
                            if (dot(_5800, _5159) > 0.906300008296966552734375)
                            {
                                bool _5844 = _5792 < _5177;
                                bool2 _5845 = bool2(_5844);
                                _5854 = select(_5152, _5791, _5845);
                                _5855 = select(_5155, _5778, _5845);
                                _5856 = _5179;
                                _5857 = _5157;
                                _5858 = _5844 ? _5792 : _5177;
                                _5859 = select(_5159, _5800, _5845);
                                _5860 = _5165;
                                _5861 = _5167;
                                _5862 = _5844 ? _5772 : _5169;
                                _5863 = select(_5171, _5610, _5845);
                                _5864 = select(_5173, _5607, _5845);
                                _5865 = select(_5175, _5604, _5845);
                            }
                            else
                            {
                                bool _5806 = _5792 < _5177;
                                float _5831;
                                float2 _5832;
                                float2 _5833;
                                float2 _5834;
                                if (_5806)
                                {
                                    _5831 = _5177;
                                    _5832 = _5159;
                                    _5833 = _5152;
                                    _5834 = _5155;
                                }
                                else
                                {
                                    float _5827;
                                    float2 _5828;
                                    float2 _5829;
                                    float2 _5830;
                                    if (dot(_5800, _5157) > 0.906300008296966552734375)
                                    {
                                        bool _5821 = _5792 < _5179;
                                        bool2 _5823 = bool2(_5821);
                                        _5827 = _5821 ? _5792 : _5179;
                                        _5828 = select(_5157, _5800, _5823);
                                        _5829 = select(_5165, _5791, _5823);
                                        _5830 = select(_5167, _5778, _5823);
                                    }
                                    else
                                    {
                                        bool _5815 = _5792 < _5179;
                                        bool2 _5817 = bool2(_5815);
                                        _5827 = _5815 ? _5792 : _5179;
                                        _5828 = select(_5157, _5800, _5817);
                                        _5829 = select(_5165, _5791, _5817);
                                        _5830 = select(_5167, _5778, _5817);
                                    }
                                    _5831 = _5827;
                                    _5832 = _5828;
                                    _5833 = _5829;
                                    _5834 = _5830;
                                }
                                bool2 _5835 = bool2(_5806);
                                _5854 = select(_5152, _5791, _5835);
                                _5855 = select(_5155, _5778, _5835);
                                _5856 = _5831;
                                _5857 = _5832;
                                _5858 = _5806 ? _5792 : _5177;
                                _5859 = select(_5159, _5800, _5835);
                                _5860 = _5833;
                                _5861 = _5834;
                                _5862 = _5806 ? _5772 : _5169;
                                _5863 = select(_5171, _5610, _5835);
                                _5864 = select(_5173, _5607, _5835);
                                _5865 = select(_5175, _5604, _5835);
                            }
                            _5201 = _5854;
                            _5203 = _5855;
                            _5204 = _5856;
                            _5205 = _5857;
                            _5206 = _5858;
                            _5207 = _5859;
                            _5212 = _5860;
                            _5213 = _5861;
                            _5214 = _5862;
                            _5215 = _5863;
                            _5216 = _5864;
                            _5217 = _5865;
                        }
                    }
                    bool _5866 = _5178 < 100000001504746621987668885504.0;
                    bool _5870;
                    if (_5097)
                    {
                        _5870 = _5176 < 100000001504746621987668885504.0;
                    }
                    else
                    {
                        _5870 = false;
                    }
                    bool _6161;
                    if (_5870)
                    {
                        float2 _5873 = float2(_5168);
                        float2 _5876 = mix(mix(_5174, _5172, _5873), mix(_5172, _5170, _5873), _5873);
                        float2 _5879 = mix(_5172 - _5174, _5170 - _5172, _5873);
                        float _5880 = dot(_5879, _5879);
                        float2 _5887;
                        if (_5880 > 1.0000000195414813782625560981111e-24)
                        {
                            _5887 = _5879 * rsqrt(_5880);
                        }
                        else
                        {
                            _5887 = float2(1.0, 0.0);
                        }
                        float2 _5892 = float2(-_5887.y, _5887.x) * 0.3499999940395355224609375;
                        float2 _5895 = ((_5876 + _5892) * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                        float2 _5898 = ((_5876 - _5892) * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                        float _5899 = _5895.y;
                        uint _5905 = _5127 + uint(fast::clamp(floor((_5899 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                        uint4 _5913 = IndexTexture.read(uint2(int3(int(_5905 & 4095u), int(_5905 >> 12u), 0).xy), 0);
                        uint _5914 = _5913.x;
                        uint _5915 = _5913.y;
                        int _5917;
                        _5917 = 0;
                        int _5918;
                        for (uint _5920 = 0u; _5920 < _5915; _5917 = _5918, _5920++)
                        {
                            uint _5926 = (_5122 + _5914) + _5920;
                            uint4 _213 = IndexTexture.read(uint2(int3(int((_5926 >> 2u) & 4095u), int(_5926 >> 14u), 0).xy), 0);
                            uint _5940 = _5119 + (2u * _213[_5926 & 3u]);
                            float4 _5948 = Texture0.read(uint2(int3(int(_5940 & 4095u), int(_5940 >> 12u), 0).xy), 0);
                            uint _5949 = _5940 + 1u;
                            float4 _5957 = Texture0.read(uint2(int3(int(_5949 & 4095u), int(_5949 >> 12u), 0).xy), 0);
                            float _5958 = _5948.x;
                            float _5959 = _5957.x;
                            float _5961 = _5895.x;
                            if (precise::min(_5958, _5959) >= _5961)
                            {
                                break;
                            }
                            float _5965 = _5948.y;
                            float _5966 = _5957.y;
                            if (_5965 == _5966)
                            {
                                _5918 = _5917;
                                continue;
                            }
                            bool _5976;
                            if (_5899 >= precise::min(_5965, _5966))
                            {
                                _5976 = _5899 < precise::max(_5965, _5966);
                            }
                            else
                            {
                                _5976 = false;
                            }
                            int _6019;
                            if (_5976)
                            {
                                float _5980 = _5948.w;
                                float _5984 = 2.0 * (_5980 - _5965);
                                float _5997 = _5984 + (float(int(sign(_5966 - _5965))) * sqrt(precise::max((_5984 * _5984) - ((4.0 * ((_5965 + _5966) - (2.0 * _5980))) * (_5965 - _5899)), 0.0)));
                                float _6005;
                                if (_5997 != 0.0)
                                {
                                    _6005 = (2.0 * (_5899 - _5965)) / _5997;
                                }
                                else
                                {
                                    _6005 = 0.0;
                                }
                                float _6006 = fast::clamp(_6005, 0.0, 1.0);
                                float _6007 = _5948.z;
                                int _6018;
                                if (mix(mix(_5958, _6007, _6006), mix(_6007, _5959, _6006), _6006) < _5961)
                                {
                                    _6018 = _5917 + ((_5966 > _5965) ? 1 : (-1));
                                }
                                else
                                {
                                    _6018 = _5917;
                                }
                                _6019 = _6018;
                            }
                            else
                            {
                                _6019 = _5917;
                            }
                            _5918 = _6019;
                        }
                        bool _6020 = in.in_var_COLOR1.y > 0.5;
                        bool _6029;
                        if (_6020)
                        {
                            _6029 = (uint(abs(_5917)) & 1u) != 0u;
                        }
                        else
                        {
                            _6029 = _5917 != 0;
                        }
                        float _6030 = _5898.y;
                        uint _6036 = _5127 + uint(fast::clamp(floor((_6030 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                        uint4 _6044 = IndexTexture.read(uint2(int3(int(_6036 & 4095u), int(_6036 >> 12u), 0).xy), 0);
                        uint _6045 = _6044.x;
                        uint _6046 = _6044.y;
                        int _6048;
                        _6048 = 0;
                        int _6049;
                        for (uint _6051 = 0u; _6051 < _6046; _6048 = _6049, _6051++)
                        {
                            uint _6057 = (_5122 + _6045) + _6051;
                            uint4 _212 = IndexTexture.read(uint2(int3(int((_6057 >> 2u) & 4095u), int(_6057 >> 14u), 0).xy), 0);
                            uint _6071 = _5119 + (2u * _212[_6057 & 3u]);
                            float4 _6079 = Texture0.read(uint2(int3(int(_6071 & 4095u), int(_6071 >> 12u), 0).xy), 0);
                            uint _6080 = _6071 + 1u;
                            float4 _6088 = Texture0.read(uint2(int3(int(_6080 & 4095u), int(_6080 >> 12u), 0).xy), 0);
                            float _6089 = _6079.x;
                            float _6090 = _6088.x;
                            float _6092 = _5898.x;
                            if (precise::min(_6089, _6090) >= _6092)
                            {
                                break;
                            }
                            float _6096 = _6079.y;
                            float _6097 = _6088.y;
                            if (_6096 == _6097)
                            {
                                _6049 = _6048;
                                continue;
                            }
                            bool _6107;
                            if (_6030 >= precise::min(_6096, _6097))
                            {
                                _6107 = _6030 < precise::max(_6096, _6097);
                            }
                            else
                            {
                                _6107 = false;
                            }
                            int _6150;
                            if (_6107)
                            {
                                float _6111 = _6079.w;
                                float _6115 = 2.0 * (_6111 - _6096);
                                float _6128 = _6115 + (float(int(sign(_6097 - _6096))) * sqrt(precise::max((_6115 * _6115) - ((4.0 * ((_6096 + _6097) - (2.0 * _6111))) * (_6096 - _6030)), 0.0)));
                                float _6136;
                                if (_6128 != 0.0)
                                {
                                    _6136 = (2.0 * (_6030 - _6096)) / _6128;
                                }
                                else
                                {
                                    _6136 = 0.0;
                                }
                                float _6137 = fast::clamp(_6136, 0.0, 1.0);
                                float _6138 = _6079.z;
                                int _6149;
                                if (mix(mix(_6089, _6138, _6137), mix(_6138, _6090, _6137), _6137) < _6092)
                                {
                                    _6149 = _6048 + ((_6097 > _6096) ? 1 : (-1));
                                }
                                else
                                {
                                    _6149 = _6048;
                                }
                                _6150 = _6149;
                            }
                            else
                            {
                                _6150 = _6048;
                            }
                            _6049 = _6150;
                        }
                        bool _6159;
                        if (_6020)
                        {
                            _6159 = (uint(abs(_6048)) & 1u) != 0u;
                        }
                        else
                        {
                            _6159 = _6048 != 0;
                        }
                        _6161 = _6029 ? _6159 : false;
                    }
                    else
                    {
                        _6161 = false;
                    }
                    float _6780;
                    bool _6781;
                    bool _6782;
                    if (_6161)
                    {
                        float _6165;
                        _6165 = 1000000015047466219876688855040.0;
                        float _6166;
                        for (uint _6168 = 0u; _6168 < 2u; _6165 = _6166, _6168++)
                        {
                            float _6174 = (_6168 == 0u) ? 0.0 : 1.0;
                            float2 _6175 = float2(_6174);
                            float2 _6178 = mix(mix(_5174, _5172, _6175), mix(_5172, _5170, _6175), _6175);
                            float2 _6179 = _5172 - _5174;
                            float2 _6180 = _5170 - _5172;
                            float2 _6181 = mix(_6179, _6180, _6175);
                            float _6182 = dot(_6181, _6181);
                            float2 _6189;
                            if (_6182 > 1.0000000195414813782625560981111e-24)
                            {
                                _6189 = _6181 * rsqrt(_6182);
                            }
                            else
                            {
                                _6189 = float2(1.0, 0.0);
                            }
                            float2 _6194 = float2(-_6189.y, _6189.x) * 0.3499999940395355224609375;
                            float2 _6197 = ((_6178 + _6194) * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                            float2 _6200 = ((_6178 - _6194) * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                            float _6201 = _6197.y;
                            uint _6207 = _5127 + uint(fast::clamp(floor((_6201 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                            uint4 _6215 = IndexTexture.read(uint2(int3(int(_6207 & 4095u), int(_6207 >> 12u), 0).xy), 0);
                            uint _6216 = _6215.x;
                            uint _6217 = _6215.y;
                            int _6219;
                            _6219 = 0;
                            int _6220;
                            for (uint _6222 = 0u; _6222 < _6217; _6219 = _6220, _6222++)
                            {
                                uint _6228 = (_5122 + _6216) + _6222;
                                uint4 _211 = IndexTexture.read(uint2(int3(int((_6228 >> 2u) & 4095u), int(_6228 >> 14u), 0).xy), 0);
                                uint _6242 = _5119 + (2u * _211[_6228 & 3u]);
                                float4 _6250 = Texture0.read(uint2(int3(int(_6242 & 4095u), int(_6242 >> 12u), 0).xy), 0);
                                uint _6251 = _6242 + 1u;
                                float4 _6259 = Texture0.read(uint2(int3(int(_6251 & 4095u), int(_6251 >> 12u), 0).xy), 0);
                                float _6260 = _6250.x;
                                float _6261 = _6259.x;
                                float _6263 = _6197.x;
                                if (precise::min(_6260, _6261) >= _6263)
                                {
                                    break;
                                }
                                float _6267 = _6250.y;
                                float _6268 = _6259.y;
                                if (_6267 == _6268)
                                {
                                    _6220 = _6219;
                                    continue;
                                }
                                bool _6278;
                                if (_6201 >= precise::min(_6267, _6268))
                                {
                                    _6278 = _6201 < precise::max(_6267, _6268);
                                }
                                else
                                {
                                    _6278 = false;
                                }
                                int _6321;
                                if (_6278)
                                {
                                    float _6282 = _6250.w;
                                    float _6286 = 2.0 * (_6282 - _6267);
                                    float _6299 = _6286 + (float(int(sign(_6268 - _6267))) * sqrt(precise::max((_6286 * _6286) - ((4.0 * ((_6267 + _6268) - (2.0 * _6282))) * (_6267 - _6201)), 0.0)));
                                    float _6307;
                                    if (_6299 != 0.0)
                                    {
                                        _6307 = (2.0 * (_6201 - _6267)) / _6299;
                                    }
                                    else
                                    {
                                        _6307 = 0.0;
                                    }
                                    float _6308 = fast::clamp(_6307, 0.0, 1.0);
                                    float _6309 = _6250.z;
                                    int _6320;
                                    if (mix(mix(_6260, _6309, _6308), mix(_6309, _6261, _6308), _6308) < _6263)
                                    {
                                        _6320 = _6219 + ((_6268 > _6267) ? 1 : (-1));
                                    }
                                    else
                                    {
                                        _6320 = _6219;
                                    }
                                    _6321 = _6320;
                                }
                                else
                                {
                                    _6321 = _6219;
                                }
                                _6220 = _6321;
                            }
                            bool _6322 = in.in_var_COLOR1.y > 0.5;
                            bool _6331;
                            if (_6322)
                            {
                                _6331 = (uint(abs(_6219)) & 1u) != 0u;
                            }
                            else
                            {
                                _6331 = _6219 != 0;
                            }
                            float _6332 = _6200.y;
                            uint _6338 = _5127 + uint(fast::clamp(floor((_6332 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                            uint4 _6346 = IndexTexture.read(uint2(int3(int(_6338 & 4095u), int(_6338 >> 12u), 0).xy), 0);
                            uint _6347 = _6346.x;
                            uint _6348 = _6346.y;
                            int _6350;
                            _6350 = 0;
                            int _6351;
                            for (uint _6353 = 0u; _6353 < _6348; _6350 = _6351, _6353++)
                            {
                                uint _6359 = (_5122 + _6347) + _6353;
                                uint4 _210 = IndexTexture.read(uint2(int3(int((_6359 >> 2u) & 4095u), int(_6359 >> 14u), 0).xy), 0);
                                uint _6373 = _5119 + (2u * _210[_6359 & 3u]);
                                float4 _6381 = Texture0.read(uint2(int3(int(_6373 & 4095u), int(_6373 >> 12u), 0).xy), 0);
                                uint _6382 = _6373 + 1u;
                                float4 _6390 = Texture0.read(uint2(int3(int(_6382 & 4095u), int(_6382 >> 12u), 0).xy), 0);
                                float _6391 = _6381.x;
                                float _6392 = _6390.x;
                                float _6394 = _6200.x;
                                if (precise::min(_6391, _6392) >= _6394)
                                {
                                    break;
                                }
                                float _6398 = _6381.y;
                                float _6399 = _6390.y;
                                if (_6398 == _6399)
                                {
                                    _6351 = _6350;
                                    continue;
                                }
                                bool _6409;
                                if (_6332 >= precise::min(_6398, _6399))
                                {
                                    _6409 = _6332 < precise::max(_6398, _6399);
                                }
                                else
                                {
                                    _6409 = false;
                                }
                                int _6452;
                                if (_6409)
                                {
                                    float _6413 = _6381.w;
                                    float _6417 = 2.0 * (_6413 - _6398);
                                    float _6430 = _6417 + (float(int(sign(_6399 - _6398))) * sqrt(precise::max((_6417 * _6417) - ((4.0 * ((_6398 + _6399) - (2.0 * _6413))) * (_6398 - _6332)), 0.0)));
                                    float _6438;
                                    if (_6430 != 0.0)
                                    {
                                        _6438 = (2.0 * (_6332 - _6398)) / _6430;
                                    }
                                    else
                                    {
                                        _6438 = 0.0;
                                    }
                                    float _6439 = fast::clamp(_6438, 0.0, 1.0);
                                    float _6440 = _6381.z;
                                    int _6451;
                                    if (mix(mix(_6391, _6440, _6439), mix(_6440, _6392, _6439), _6439) < _6394)
                                    {
                                        _6451 = _6350 + ((_6399 > _6398) ? 1 : (-1));
                                    }
                                    else
                                    {
                                        _6451 = _6350;
                                    }
                                    _6452 = _6451;
                                }
                                else
                                {
                                    _6452 = _6350;
                                }
                                _6351 = _6452;
                            }
                            bool _6461;
                            if (_6322)
                            {
                                _6461 = (uint(abs(_6350)) & 1u) != 0u;
                            }
                            else
                            {
                                _6461 = _6350 != 0;
                            }
                            if (!(_6331 ? _6461 : false))
                            {
                                float _6470;
                                _6470 = _6174;
                                float _6468;
                                float _6471;
                                float _6467 = _5168;
                                uint _6472 = 0u;
                                for (; _6472 < 8u; _6467 = _6468, _6470 = _6471, _6472++)
                                {
                                    float _6478 = 0.5 * (_6467 + _6470);
                                    float2 _6479 = float2(_6478);
                                    float2 _6482 = mix(mix(_5174, _5172, _6479), mix(_5172, _5170, _6479), _6479);
                                    float2 _6483 = mix(_6179, _6180, _6479);
                                    float _6484 = dot(_6483, _6483);
                                    float2 _6491;
                                    if (_6484 > 1.0000000195414813782625560981111e-24)
                                    {
                                        _6491 = _6483 * rsqrt(_6484);
                                    }
                                    else
                                    {
                                        _6491 = float2(1.0, 0.0);
                                    }
                                    float2 _6496 = float2(-_6491.y, _6491.x) * 0.3499999940395355224609375;
                                    float2 _6499 = ((_6482 + _6496) * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                                    float2 _6502 = ((_6482 - _6496) * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                                    float _6503 = _6499.y;
                                    uint _6509 = _5127 + uint(fast::clamp(floor((_6503 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                                    uint4 _6517 = IndexTexture.read(uint2(int3(int(_6509 & 4095u), int(_6509 >> 12u), 0).xy), 0);
                                    uint _6518 = _6517.x;
                                    uint _6519 = _6517.y;
                                    int _6521;
                                    _6521 = 0;
                                    int _6522;
                                    for (uint _6524 = 0u; _6524 < _6519; _6521 = _6522, _6524++)
                                    {
                                        uint _6530 = (_5122 + _6518) + _6524;
                                        uint4 _209 = IndexTexture.read(uint2(int3(int((_6530 >> 2u) & 4095u), int(_6530 >> 14u), 0).xy), 0);
                                        uint _6544 = _5119 + (2u * _209[_6530 & 3u]);
                                        float4 _6552 = Texture0.read(uint2(int3(int(_6544 & 4095u), int(_6544 >> 12u), 0).xy), 0);
                                        uint _6553 = _6544 + 1u;
                                        float4 _6561 = Texture0.read(uint2(int3(int(_6553 & 4095u), int(_6553 >> 12u), 0).xy), 0);
                                        float _6562 = _6552.x;
                                        float _6563 = _6561.x;
                                        float _6565 = _6499.x;
                                        if (precise::min(_6562, _6563) >= _6565)
                                        {
                                            break;
                                        }
                                        float _6569 = _6552.y;
                                        float _6570 = _6561.y;
                                        if (_6569 == _6570)
                                        {
                                            _6522 = _6521;
                                            continue;
                                        }
                                        bool _6580;
                                        if (_6503 >= precise::min(_6569, _6570))
                                        {
                                            _6580 = _6503 < precise::max(_6569, _6570);
                                        }
                                        else
                                        {
                                            _6580 = false;
                                        }
                                        int _6623;
                                        if (_6580)
                                        {
                                            float _6584 = _6552.w;
                                            float _6588 = 2.0 * (_6584 - _6569);
                                            float _6601 = _6588 + (float(int(sign(_6570 - _6569))) * sqrt(precise::max((_6588 * _6588) - ((4.0 * ((_6569 + _6570) - (2.0 * _6584))) * (_6569 - _6503)), 0.0)));
                                            float _6609;
                                            if (_6601 != 0.0)
                                            {
                                                _6609 = (2.0 * (_6503 - _6569)) / _6601;
                                            }
                                            else
                                            {
                                                _6609 = 0.0;
                                            }
                                            float _6610 = fast::clamp(_6609, 0.0, 1.0);
                                            float _6611 = _6552.z;
                                            int _6622;
                                            if (mix(mix(_6562, _6611, _6610), mix(_6611, _6563, _6610), _6610) < _6565)
                                            {
                                                _6622 = _6521 + ((_6570 > _6569) ? 1 : (-1));
                                            }
                                            else
                                            {
                                                _6622 = _6521;
                                            }
                                            _6623 = _6622;
                                        }
                                        else
                                        {
                                            _6623 = _6521;
                                        }
                                        _6522 = _6623;
                                    }
                                    bool _6632;
                                    if (_6322)
                                    {
                                        _6632 = (uint(abs(_6521)) & 1u) != 0u;
                                    }
                                    else
                                    {
                                        _6632 = _6521 != 0;
                                    }
                                    float _6633 = _6502.y;
                                    uint _6639 = _5127 + uint(fast::clamp(floor((_6633 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                                    uint4 _6647 = IndexTexture.read(uint2(int3(int(_6639 & 4095u), int(_6639 >> 12u), 0).xy), 0);
                                    uint _6648 = _6647.x;
                                    uint _6649 = _6647.y;
                                    int _6651;
                                    _6651 = 0;
                                    int _6652;
                                    for (uint _6654 = 0u; _6654 < _6649; _6651 = _6652, _6654++)
                                    {
                                        uint _6660 = (_5122 + _6648) + _6654;
                                        uint4 _208 = IndexTexture.read(uint2(int3(int((_6660 >> 2u) & 4095u), int(_6660 >> 14u), 0).xy), 0);
                                        uint _6674 = _5119 + (2u * _208[_6660 & 3u]);
                                        float4 _6682 = Texture0.read(uint2(int3(int(_6674 & 4095u), int(_6674 >> 12u), 0).xy), 0);
                                        uint _6683 = _6674 + 1u;
                                        float4 _6691 = Texture0.read(uint2(int3(int(_6683 & 4095u), int(_6683 >> 12u), 0).xy), 0);
                                        float _6692 = _6682.x;
                                        float _6693 = _6691.x;
                                        float _6695 = _6502.x;
                                        if (precise::min(_6692, _6693) >= _6695)
                                        {
                                            break;
                                        }
                                        float _6699 = _6682.y;
                                        float _6700 = _6691.y;
                                        if (_6699 == _6700)
                                        {
                                            _6652 = _6651;
                                            continue;
                                        }
                                        bool _6710;
                                        if (_6633 >= precise::min(_6699, _6700))
                                        {
                                            _6710 = _6633 < precise::max(_6699, _6700);
                                        }
                                        else
                                        {
                                            _6710 = false;
                                        }
                                        int _6753;
                                        if (_6710)
                                        {
                                            float _6714 = _6682.w;
                                            float _6718 = 2.0 * (_6714 - _6699);
                                            float _6731 = _6718 + (float(int(sign(_6700 - _6699))) * sqrt(precise::max((_6718 * _6718) - ((4.0 * ((_6699 + _6700) - (2.0 * _6714))) * (_6699 - _6633)), 0.0)));
                                            float _6739;
                                            if (_6731 != 0.0)
                                            {
                                                _6739 = (2.0 * (_6633 - _6699)) / _6731;
                                            }
                                            else
                                            {
                                                _6739 = 0.0;
                                            }
                                            float _6740 = fast::clamp(_6739, 0.0, 1.0);
                                            float _6741 = _6682.z;
                                            int _6752;
                                            if (mix(mix(_6692, _6741, _6740), mix(_6741, _6693, _6740), _6740) < _6695)
                                            {
                                                _6752 = _6651 + ((_6700 > _6699) ? 1 : (-1));
                                            }
                                            else
                                            {
                                                _6752 = _6651;
                                            }
                                            _6753 = _6752;
                                        }
                                        else
                                        {
                                            _6753 = _6651;
                                        }
                                        _6652 = _6753;
                                    }
                                    bool _6762;
                                    if (_6322)
                                    {
                                        _6762 = (uint(abs(_6651)) & 1u) != 0u;
                                    }
                                    else
                                    {
                                        _6762 = _6651 != 0;
                                    }
                                    bool _6763 = _6632 ? _6762 : false;
                                    _6468 = _6763 ? _6478 : _6467;
                                    _6471 = _6763 ? _6470 : _6478;
                                }
                                float2 _6764 = float2(_6470);
                                _6166 = precise::min(_6165, length(in.in_var_TEXCOORD1 - mix(mix(_5174, _5172, _6764), mix(_5172, _5170, _6764), _6764)));
                            }
                            else
                            {
                                _6166 = _6165;
                            }
                        }
                        bool _6771 = _6165 < 100000001504746621987668885504.0;
                        float _6777;
                        bool _6778;
                        if (_6771)
                        {
                            _6777 = _6165;
                            _6778 = false;
                        }
                        else
                        {
                            _6777 = _5866 ? _5178 : _5176;
                            _6778 = _5866 ? true : false;
                        }
                        _6780 = _6777;
                        _6781 = _6771 ? true : false;
                        _6782 = _6778;
                    }
                    else
                    {
                        _6780 = _5176;
                        _6781 = false;
                        _6782 = false;
                    }
                    bool _6787;
                    if (_5097 ? _5866 : false)
                    {
                        _6787 = !_6782;
                    }
                    else
                    {
                        _6787 = false;
                    }
                    bool _6792;
                    if (_6787 ? _6781 : false)
                    {
                        _6792 = _5178 < _6780;
                    }
                    else
                    {
                        _6792 = false;
                    }
                    bool _7065;
                    if (_6792)
                    {
                        float2 _6795 = _5164 * 0.3499999940395355224609375;
                        float2 _6798 = ((_5166 + _6795) * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                        float2 _6801 = ((_5166 - _6795) * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                        float _6802 = _6798.y;
                        uint _6808 = _5127 + uint(fast::clamp(floor((_6802 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                        uint4 _6816 = IndexTexture.read(uint2(int3(int(_6808 & 4095u), int(_6808 >> 12u), 0).xy), 0);
                        uint _6817 = _6816.x;
                        uint _6818 = _6816.y;
                        int _6820;
                        _6820 = 0;
                        int _6821;
                        for (uint _6823 = 0u; _6823 < _6818; _6820 = _6821, _6823++)
                        {
                            uint _6829 = (_5122 + _6817) + _6823;
                            uint4 _207 = IndexTexture.read(uint2(int3(int((_6829 >> 2u) & 4095u), int(_6829 >> 14u), 0).xy), 0);
                            uint _6843 = _5119 + (2u * _207[_6829 & 3u]);
                            float4 _6851 = Texture0.read(uint2(int3(int(_6843 & 4095u), int(_6843 >> 12u), 0).xy), 0);
                            uint _6852 = _6843 + 1u;
                            float4 _6860 = Texture0.read(uint2(int3(int(_6852 & 4095u), int(_6852 >> 12u), 0).xy), 0);
                            float _6861 = _6851.x;
                            float _6862 = _6860.x;
                            float _6864 = _6798.x;
                            if (precise::min(_6861, _6862) >= _6864)
                            {
                                break;
                            }
                            float _6868 = _6851.y;
                            float _6869 = _6860.y;
                            if (_6868 == _6869)
                            {
                                _6821 = _6820;
                                continue;
                            }
                            bool _6879;
                            if (_6802 >= precise::min(_6868, _6869))
                            {
                                _6879 = _6802 < precise::max(_6868, _6869);
                            }
                            else
                            {
                                _6879 = false;
                            }
                            int _6922;
                            if (_6879)
                            {
                                float _6883 = _6851.w;
                                float _6887 = 2.0 * (_6883 - _6868);
                                float _6900 = _6887 + (float(int(sign(_6869 - _6868))) * sqrt(precise::max((_6887 * _6887) - ((4.0 * ((_6868 + _6869) - (2.0 * _6883))) * (_6868 - _6802)), 0.0)));
                                float _6908;
                                if (_6900 != 0.0)
                                {
                                    _6908 = (2.0 * (_6802 - _6868)) / _6900;
                                }
                                else
                                {
                                    _6908 = 0.0;
                                }
                                float _6909 = fast::clamp(_6908, 0.0, 1.0);
                                float _6910 = _6851.z;
                                int _6921;
                                if (mix(mix(_6861, _6910, _6909), mix(_6910, _6862, _6909), _6909) < _6864)
                                {
                                    _6921 = _6820 + ((_6869 > _6868) ? 1 : (-1));
                                }
                                else
                                {
                                    _6921 = _6820;
                                }
                                _6922 = _6921;
                            }
                            else
                            {
                                _6922 = _6820;
                            }
                            _6821 = _6922;
                        }
                        bool _6923 = in.in_var_COLOR1.y > 0.5;
                        bool _6932;
                        if (_6923)
                        {
                            _6932 = (uint(abs(_6820)) & 1u) != 0u;
                        }
                        else
                        {
                            _6932 = _6820 != 0;
                        }
                        float _6933 = _6801.y;
                        uint _6939 = _5127 + uint(fast::clamp(floor((_6933 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _5135));
                        uint4 _6947 = IndexTexture.read(uint2(int3(int(_6939 & 4095u), int(_6939 >> 12u), 0).xy), 0);
                        uint _6948 = _6947.x;
                        uint _6949 = _6947.y;
                        int _6951;
                        _6951 = 0;
                        int _6952;
                        for (uint _6954 = 0u; _6954 < _6949; _6951 = _6952, _6954++)
                        {
                            uint _6960 = (_5122 + _6948) + _6954;
                            uint4 _206 = IndexTexture.read(uint2(int3(int((_6960 >> 2u) & 4095u), int(_6960 >> 14u), 0).xy), 0);
                            uint _6974 = _5119 + (2u * _206[_6960 & 3u]);
                            float4 _6982 = Texture0.read(uint2(int3(int(_6974 & 4095u), int(_6974 >> 12u), 0).xy), 0);
                            uint _6983 = _6974 + 1u;
                            float4 _6991 = Texture0.read(uint2(int3(int(_6983 & 4095u), int(_6983 >> 12u), 0).xy), 0);
                            float _6992 = _6982.x;
                            float _6993 = _6991.x;
                            float _6995 = _6801.x;
                            if (precise::min(_6992, _6993) >= _6995)
                            {
                                break;
                            }
                            float _6999 = _6982.y;
                            float _7000 = _6991.y;
                            if (_6999 == _7000)
                            {
                                _6952 = _6951;
                                continue;
                            }
                            bool _7010;
                            if (_6933 >= precise::min(_6999, _7000))
                            {
                                _7010 = _6933 < precise::max(_6999, _7000);
                            }
                            else
                            {
                                _7010 = false;
                            }
                            int _7053;
                            if (_7010)
                            {
                                float _7014 = _6982.w;
                                float _7018 = 2.0 * (_7014 - _6999);
                                float _7031 = _7018 + (float(int(sign(_7000 - _6999))) * sqrt(precise::max((_7018 * _7018) - ((4.0 * ((_6999 + _7000) - (2.0 * _7014))) * (_6999 - _6933)), 0.0)));
                                float _7039;
                                if (_7031 != 0.0)
                                {
                                    _7039 = (2.0 * (_6933 - _6999)) / _7031;
                                }
                                else
                                {
                                    _7039 = 0.0;
                                }
                                float _7040 = fast::clamp(_7039, 0.0, 1.0);
                                float _7041 = _6982.z;
                                int _7052;
                                if (mix(mix(_6992, _7041, _7040), mix(_7041, _6993, _7040), _7040) < _6995)
                                {
                                    _7052 = _6951 + ((_7000 > _6999) ? 1 : (-1));
                                }
                                else
                                {
                                    _7052 = _6951;
                                }
                                _7053 = _7052;
                            }
                            else
                            {
                                _7053 = _6951;
                            }
                            _6952 = _7053;
                        }
                        bool _7062;
                        if (_6923)
                        {
                            _7062 = (uint(abs(_6951)) & 1u) != 0u;
                        }
                        else
                        {
                            _7062 = _6951 != 0;
                        }
                        _7065 = (_6932 ? _7062 : false) ? false : _5866;
                    }
                    else
                    {
                        _7065 = _5866;
                    }
                    bool _7075;
                    if (in.in_var_COLOR1.y > 0.5)
                    {
                        _7075 = (uint(abs(_5162)) & 1u) != 0u;
                    }
                    else
                    {
                        _7075 = _5162 != 0;
                    }
                    float _7080;
                    if (_7065)
                    {
                        _7080 = precise::min(_6780, _5178);
                    }
                    else
                    {
                        _7080 = _6780;
                    }
                    float _7101;
                    do
                    {
                        float _7089 = abs(_5160 / (_5105 * _5108));
                        if (precise::max(in.in_var_COLOR1.y, 0.0) > 0.5)
                        {
                            float _7093 = _7089 * 0.5;
                            _7101 = 1.0 - abs(1.0 - ((_7093 - floor(_7093)) * 2.0));
                            break;
                        }
                        _7101 = precise::min(_7089, 1.0);
                        break;
                    } while(false);
                    _7104 = float4(-((_7075 ? (-1.0) : 1.0) * fast::clamp(_7080, 0.0, in.in_var_COLOR4.x)), _7101, 0.0, 0.0);
                    break;
                } while(false);
                _7105 = _7104;
            }
            else
            {
                float4 _5083;
                if (_227 == 3u)
                {
                    float2 _3578 = (in.in_var_TEXCOORD1 * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                    float2 _3579 = fwidth(_3578);
                    float _3581 = precise::max(_3579.x, 9.9999999747524270787835121154785e-07);
                    float _3583 = precise::max(_3579.y, 9.9999999747524270787835121154785e-07);
                    uint _3586 = uint(in.in_var_COLOR1.z);
                    uint _3589 = uint(in.in_var_COLOR1.w);
                    float _3590 = _3578.x;
                    float _3592 = _3590 - (0.5 * _3581);
                    float _3593 = _3578.y;
                    float _3595 = _3593 - (0.5 * _3583);
                    float _3596 = _3592 + _3581;
                    float _3599 = in.in_var_COLOR3.z - 1.0;
                    float _3607 = fast::clamp(floor((_3593 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _3599);
                    bool _3609 = _3583 > (0.5 * in.in_var_COLOR3.y);
                    float _3617;
                    if (_3609)
                    {
                        _3617 = fast::clamp(floor((_3595 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _3599);
                    }
                    else
                    {
                        _3617 = _3607;
                    }
                    float _3626;
                    if (_3609)
                    {
                        _3626 = fast::clamp(floor(((_3595 + _3583) - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _3599);
                    }
                    else
                    {
                        _3626 = _3607;
                    }
                    uint _3627 = uint(_3617);
                    float4 _3629;
                    float4 _3632;
                    float4 _3634;
                    float4 _3636;
                    float4 _3638;
                    float4 _3640;
                    float _3642;
                    _3629 = float4(0.0);
                    _3632 = float4(0.0);
                    _3634 = float4(0.0);
                    _3636 = float4(0.0);
                    _3638 = float4(0.0);
                    _3640 = float4(0.0);
                    _3642 = 0.0;
                    float4 _3630;
                    float4 _3633;
                    float4 _3635;
                    float4 _3637;
                    float4 _3639;
                    float4 _3641;
                    float _3643;
                    for (uint _3644 = _3627; _3644 <= uint(_3626); _3629 = _3630, _3632 = _3633, _3634 = _3635, _3636 = _3637, _3638 = _3639, _3640 = _3641, _3642 = _3643, _3644++)
                    {
                        uint _3653 = uint(in.in_var_COLOR3.w) + _3644;
                        uint4 _3661 = IndexTexture.read(uint2(int3(int(_3653 & 4095u), int(_3653 >> 12u), 0).xy), 0);
                        uint _3662 = _3661.x;
                        uint _3663 = _3661.y;
                        float4 _3667;
                        float4 _3669;
                        float4 _3671;
                        float4 _3673;
                        float4 _3675;
                        float4 _3677;
                        _3643 = _3642;
                        _3667 = _3629;
                        _3669 = _3632;
                        _3671 = _3634;
                        _3673 = _3636;
                        _3675 = _3638;
                        _3677 = _3640;
                        float _3665;
                        float4 _3668;
                        float4 _3670;
                        float4 _3672;
                        float4 _3674;
                        float4 _3676;
                        float4 _3678;
                        uint _3679 = 0u;
                        for (;;)
                        {
                            if (_3679 < _3663)
                            {
                                float4 _3839;
                                float4 _3840;
                                if ((_3679 & 3u) == 0u)
                                {
                                    uint _3690 = (_3589 + _3662) + _3679;
                                    uint _3692 = min((_3663 - _3679), 4u);
                                    uint _3694 = (_3690 + _3692) - 1u;
                                    uint4 _3703 = IndexTexture.read(uint2(int3(int((_3690 >> 2u) & 4095u), int(_3690 >> 14u), 0).xy), 0);
                                    uint4 _3712 = IndexTexture.read(uint2(int3(int((_3694 >> 2u) & 4095u), int(_3694 >> 14u), 0).xy), 0);
                                    uint _3713 = _3690 & 3u;
                                    uint4 _3743;
                                    if (_3713 == 0u)
                                    {
                                        _3743 = _3703;
                                    }
                                    else
                                    {
                                        uint4 _3742;
                                        if (_3713 == 1u)
                                        {
                                            _3742 = uint4(_3703.yzw, _3712.x);
                                        }
                                        else
                                        {
                                            uint4 _3736;
                                            if (_3713 == 2u)
                                            {
                                                _3736 = uint4(_3703.zw, _3712.xy);
                                            }
                                            else
                                            {
                                                _3736 = uint4(_3703.w, _3712.xyz);
                                            }
                                            _3742 = _3736;
                                        }
                                        _3743 = _3742;
                                    }
                                    uint _3750;
                                    if (_3692 > 1u)
                                    {
                                        _3750 = _3743.y;
                                    }
                                    else
                                    {
                                        _3750 = _3743.x;
                                    }
                                    uint _3756;
                                    if (_3692 > 2u)
                                    {
                                        _3756 = _3743.z;
                                    }
                                    else
                                    {
                                        _3756 = _3743.x;
                                    }
                                    uint _3762;
                                    if (_3692 > 3u)
                                    {
                                        _3762 = _3743.w;
                                    }
                                    else
                                    {
                                        _3762 = _3743.x;
                                    }
                                    uint4 _3766 = uint4(_3586) + (uint4(2u) * uint4(_3743.x, _3750, _3756, _3762));
                                    uint _3767 = _3766.x;
                                    uint _3776 = _3767 + 1u;
                                    uint _3785 = _3766.y;
                                    uint _3794 = _3785 + 1u;
                                    uint _3803 = _3766.z;
                                    uint _3812 = _3803 + 1u;
                                    uint _3821 = _3766.w;
                                    uint _3830 = _3821 + 1u;
                                    _3668 = Texture0.read(uint2(int3(int(_3830 & 4095u), int(_3830 >> 12u), 0).xy), 0);
                                    _3670 = Texture0.read(uint2(int3(int(_3821 & 4095u), int(_3821 >> 12u), 0).xy), 0);
                                    _3672 = Texture0.read(uint2(int3(int(_3812 & 4095u), int(_3812 >> 12u), 0).xy), 0);
                                    _3674 = Texture0.read(uint2(int3(int(_3803 & 4095u), int(_3803 >> 12u), 0).xy), 0);
                                    _3676 = Texture0.read(uint2(int3(int(_3794 & 4095u), int(_3794 >> 12u), 0).xy), 0);
                                    _3678 = Texture0.read(uint2(int3(int(_3785 & 4095u), int(_3785 >> 12u), 0).xy), 0);
                                    _3839 = Texture0.read(uint2(int3(int(_3767 & 4095u), int(_3767 >> 12u), 0).xy), 0);
                                    _3840 = Texture0.read(uint2(int3(int(_3776 & 4095u), int(_3776 >> 12u), 0).xy), 0);
                                }
                                else
                                {
                                    _3668 = _3667;
                                    _3670 = _3669;
                                    _3672 = _3667;
                                    _3674 = _3669;
                                    _3676 = _3671;
                                    _3678 = _3673;
                                    _3839 = _3677;
                                    _3840 = _3675;
                                }
                                if (precise::min(_3839.x, _3840.x) >= _3596)
                                {
                                    _3630 = _3668;
                                    _3633 = _3670;
                                    _3635 = _3672;
                                    _3637 = _3674;
                                    _3639 = _3676;
                                    _3641 = _3678;
                                    break;
                                }
                                if (_3839.y == _3840.y)
                                {
                                    _3665 = _3643;
                                    uint _3680 = _3679 + 1u;
                                    _3643 = _3665;
                                    _3667 = _3668;
                                    _3669 = _3670;
                                    _3671 = _3672;
                                    _3673 = _3674;
                                    _3675 = _3676;
                                    _3677 = _3678;
                                    _3679 = _3680;
                                    continue;
                                }
                                if (_3609)
                                {
                                    if (uint(fast::clamp(floor((precise::min(_3839.y, _3840.y) - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), _3617, _3626)) != _3644)
                                    {
                                        _3665 = _3643;
                                        uint _3680 = _3679 + 1u;
                                        _3643 = _3665;
                                        _3667 = _3668;
                                        _3669 = _3670;
                                        _3671 = _3672;
                                        _3673 = _3674;
                                        _3675 = _3676;
                                        _3677 = _3678;
                                        _3679 = _3680;
                                        continue;
                                    }
                                }
                                float _4141;
                                do
                                {
                                    float _3867 = _3595 + _3583;
                                    float _3868 = precise::min(_3839.y, _3840.y);
                                    float _3869 = precise::max(_3839.y, _3840.y);
                                    bool _3875;
                                    if (!(_3869 <= _3595))
                                    {
                                        _3875 = _3868 >= _3867;
                                    }
                                    else
                                    {
                                        _3875 = true;
                                    }
                                    if (_3875)
                                    {
                                        _4141 = 0.0;
                                        break;
                                    }
                                    float _3878 = _3840.x - _3839.x;
                                    float _3879 = _3840.y - _3839.y;
                                    if (_3839.x == _3840.x)
                                    {
                                        _4141 = -((!(_3839.x < _3596)) ? 0.0 : ((float(int(sign(_3879))) * precise::min(_3581, _3596 - _3839.x)) * (precise::min(_3869, _3867) - precise::max(_3868, _3595))));
                                        break;
                                    }
                                    float _3901 = 2.0 * (_3839.w - _3839.y);
                                    float _3902 = _3901 * _3901;
                                    float _3903 = 4.0 * ((_3839.y + _3840.y) - (2.0 * _3839.w));
                                    float _3909 = float(int(sign(_3879)));
                                    float _3913 = _3901 + (_3909 * sqrt(precise::max(_3902 - (_3903 * (_3839.y - _3595)), 0.0)));
                                    float _3921;
                                    if (_3913 != 0.0)
                                    {
                                        _3921 = (2.0 * (_3595 - _3839.y)) / _3913;
                                    }
                                    else
                                    {
                                        _3921 = 0.0;
                                    }
                                    float _3928 = _3901 + (_3909 * sqrt(precise::max(_3902 - (_3903 * (_3839.y - _3867)), 0.0)));
                                    float _3936;
                                    if (_3928 != 0.0)
                                    {
                                        _3936 = (2.0 * (_3867 - _3839.y)) / _3928;
                                    }
                                    else
                                    {
                                        _3936 = 0.0;
                                    }
                                    bool _3937 = _3879 > 0.0;
                                    float _3938 = _3937 ? _3921 : _3936;
                                    float _3939 = _3937 ? _3936 : _3921;
                                    float _3940 = fast::clamp(_3938, 0.0, 1.0);
                                    float _3943 = mix(mix(_3839.x, _3839.z, _3940), mix(_3839.z, _3840.x, _3940), _3940);
                                    float _3946 = mix(mix(_3839.y, _3839.w, _3940), mix(_3839.w, _3840.y, _3940), _3940);
                                    float _3947 = fast::clamp(_3939, 0.0, 1.0);
                                    float _3950 = mix(mix(_3839.x, _3839.z, _3947), mix(_3839.z, _3840.x, _3947), _3947);
                                    float _3953 = mix(mix(_3839.y, _3839.w, _3947), mix(_3839.w, _3840.y, _3947), _3947);
                                    if (precise::max(_3943, _3950) <= _3592)
                                    {
                                        _4141 = -((_3953 - _3946) * _3581);
                                        break;
                                    }
                                    bool _3966 = _3878 > 0.0;
                                    float _3967 = _3966 ? 0.0 : 1.0;
                                    float _3968 = _3966 ? _3840.x : _3839.x;
                                    float _3969 = _3966 ? _3839.x : _3840.x;
                                    float _3970 = _3966 ? _3596 : _3592;
                                    float _3971 = _3966 ? _3592 : _3596;
                                    float _3973 = 2.0 * (_3839.z - _3839.x);
                                    float _3974 = _3973 * _3973;
                                    float _3975 = 4.0 * ((_3839.x + _3840.x) - (2.0 * _3839.z));
                                    float _3981 = float(int(sign(_3878)));
                                    float _3985 = _3973 + (_3981 * sqrt(precise::max(_3974 - (_3975 * (_3839.x - _3971)), 0.0)));
                                    float _3993;
                                    if (_3985 != 0.0)
                                    {
                                        _3993 = (2.0 * (_3971 - _3839.x)) / _3985;
                                    }
                                    else
                                    {
                                        _3993 = 0.0;
                                    }
                                    float _4000 = _3973 + (_3981 * sqrt(precise::max(_3974 - (_3975 * (_3839.x - _3970)), 0.0)));
                                    float _4008;
                                    if (_4000 != 0.0)
                                    {
                                        _4008 = (2.0 * (_3970 - _3839.x)) / _4000;
                                    }
                                    else
                                    {
                                        _4008 = 0.0;
                                    }
                                    float _4019;
                                    if (_3969 >= _3971)
                                    {
                                        _4019 = _3967;
                                    }
                                    else
                                    {
                                        float _4018;
                                        if (_3968 <= _3971)
                                        {
                                            _4018 = 1.0 - _3967;
                                        }
                                        else
                                        {
                                            _4018 = _3993;
                                        }
                                        _4019 = _4018;
                                    }
                                    float _4030;
                                    if (_3969 >= _3970)
                                    {
                                        _4030 = _3967;
                                    }
                                    else
                                    {
                                        float _4029;
                                        if (_3968 <= _3970)
                                        {
                                            _4029 = 1.0 - _3967;
                                        }
                                        else
                                        {
                                            _4029 = _4008;
                                        }
                                        _4030 = _4029;
                                    }
                                    float _4032 = fast::clamp(precise::max(_3938, _4019), 0.0, 1.0);
                                    float _4034 = fast::clamp(precise::min(_3939, _4030), 0.0, 1.0);
                                    bool _4035 = _3938 >= _4019;
                                    bool _4036 = _3939 <= _4030;
                                    float _4043;
                                    if (_4035)
                                    {
                                        _4043 = _3943;
                                    }
                                    else
                                    {
                                        _4043 = mix(mix(_3839.x, _3839.z, _4032), mix(_3839.z, _3840.x, _4032), _4032);
                                    }
                                    float _4050;
                                    if (_4035)
                                    {
                                        _4050 = _3946;
                                    }
                                    else
                                    {
                                        _4050 = mix(mix(_3839.y, _3839.w, _4032), mix(_3839.w, _3840.y, _4032), _4032);
                                    }
                                    float _4057;
                                    if (_4036)
                                    {
                                        _4057 = _3950;
                                    }
                                    else
                                    {
                                        _4057 = mix(mix(_3839.x, _3839.z, _4034), mix(_3839.z, _3840.x, _4034), _4034);
                                    }
                                    float _4064;
                                    if (_4036)
                                    {
                                        _4064 = _3953;
                                    }
                                    else
                                    {
                                        _4064 = mix(mix(_3839.y, _3839.w, _4034), mix(_3839.w, _3840.y, _4034), _4034);
                                    }
                                    float _4096;
                                    if (_3966)
                                    {
                                        float _4095;
                                        if (_4032 > 0.0)
                                        {
                                            float _4092;
                                            if (_3937)
                                            {
                                                _4092 = _4050 - precise::max(_3595, _3839.y);
                                            }
                                            else
                                            {
                                                _4092 = precise::min(_3867, _3839.y) - _4050;
                                            }
                                            _4095 = (_3909 * _4092) * _3581;
                                        }
                                        else
                                        {
                                            _4095 = 0.0;
                                        }
                                        _4096 = _4095;
                                    }
                                    else
                                    {
                                        float _4081;
                                        if (_4034 < 1.0)
                                        {
                                            float _4078;
                                            if (_3937)
                                            {
                                                _4078 = precise::min(_3867, _3840.y) - _4064;
                                            }
                                            else
                                            {
                                                _4078 = _4064 - precise::max(_3595, _3840.y);
                                            }
                                            _4081 = (_3909 * _4078) * _3581;
                                        }
                                        else
                                        {
                                            _4081 = 0.0;
                                        }
                                        _4096 = _4081;
                                    }
                                    float _4099 = 0.5 * (_4043 + _4057);
                                    float _4103 = 0.5 * (_4032 + _4034);
                                    float _4106 = mix(mix(_3839.x, _3839.z, _4103), mix(_3839.z, _3840.x, _4103), _4103);
                                    float _4109 = mix(mix(_3839.y, _3839.w, _4103), mix(_3839.w, _3840.y, _4103), _4103);
                                    float _4110 = _4106 - _4099;
                                    float _4113 = _4109 - (0.5 * (_4050 + _4064));
                                    bool _4123;
                                    if (sqrt((_4110 * _4110) + (_4113 * _4113)) > (_3581 * 0.03125))
                                    {
                                        _4123 = _4034 > _4032;
                                    }
                                    else
                                    {
                                        _4123 = false;
                                    }
                                    float _4137;
                                    if (_4123)
                                    {
                                        _4137 = ((_3596 - (0.5 * (_4043 + _4106))) * (_4109 - _4050)) + ((_3596 - (0.5 * (_4106 + _4057))) * (_4064 - _4109));
                                    }
                                    else
                                    {
                                        _4137 = (_3596 - _4099) * (_4064 - _4050);
                                    }
                                    _4141 = -((precise::min(_3943, _3950) >= _3596) ? 0.0 : (_4096 + _4137));
                                    break;
                                } while(false);
                                _3665 = _3643 + _4141;
                                uint _3680 = _3679 + 1u;
                                _3643 = _3665;
                                _3667 = _3668;
                                _3669 = _3670;
                                _3671 = _3672;
                                _3673 = _3674;
                                _3675 = _3676;
                                _3677 = _3678;
                                _3679 = _3680;
                                continue;
                            }
                            else
                            {
                                _3630 = _3667;
                                _3633 = _3669;
                                _3635 = _3671;
                                _3637 = _3673;
                                _3639 = _3675;
                                _3641 = _3677;
                                break;
                            }
                        }
                    }
                    float _4161;
                    do
                    {
                        float _4149 = abs(_3642 / (_3581 * _3583));
                        if (in.in_var_COLOR1.y > 0.5)
                        {
                            float _4153 = _4149 * 0.5;
                            _4161 = 1.0 - abs(1.0 - ((_4153 - floor(_4153)) * 2.0));
                            break;
                        }
                        _4161 = precise::min(_4149, 1.0);
                        break;
                    } while(false);
                    uint _4166 = uint(in.in_var_COLOR4.x);
                    uint _4169 = uint(in.in_var_COLOR4.y);
                    float2 _4170 = dfdx(_3578);
                    float2 _4171 = dfdy(_3578);
                    float2 _4174 = abs(_4170) + abs(_4171);
                    float _4175 = _4174.x;
                    float _4178 = precise::max(precise::max(_4175, _4174.y), 9.9999999747524270787835121154785e-07);
                    uint _4194 = uint(in.in_var_COLOR5.w) + uint(fast::clamp(floor((_3593 - in.in_var_COLOR5.x) / in.in_var_COLOR5.y), 0.0, in.in_var_COLOR5.z - 1.0));
                    uint4 _4202 = IndexTexture.read(uint2(int3(int(_4194 & 4095u), int(_4194 >> 12u), 0).xy), 0);
                    uint _4203 = _4202.x;
                    uint _4205 = min(_4202.y, 4096u);
                    float _4209 = (_3590 + (0.5 * _4175)) + (1.5 * _4178);
                    float _4211 = (in.in_var_COLOR4.z + _4178) + 6.103515625e-05;
                    float _4212 = _4211 * _4211;
                    float _4213 = _4170.x;
                    float _4214 = _4171.y;
                    float _4216 = _4170.y;
                    float _4217 = _4171.x;
                    float _4219 = (_4213 * _4214) - (_4216 * _4217);
                    float _4226;
                    if (abs(_4219) > 1.0000000031710768509710513471353e-30)
                    {
                        _4226 = 1.0 / _4219;
                    }
                    else
                    {
                        _4226 = 0.0;
                    }
                    float2 _4229 = float2(_4214, -_4216) * _4226;
                    float2 _4232 = float2(-_4217, _4213) * _4226;
                    float4 _4234;
                    uint3 _4237;
                    float _4239;
                    float4 _4241;
                    float4 _4243;
                    float4 _4245;
                    float4 _4247;
                    float4 _4249;
                    float4 _4251;
                    float4 _4253;
                    _4234 = float4(0.0);
                    _4237 = uint3(0u);
                    _4239 = 0.0;
                    _4241 = float4(-1.0);
                    _4243 = float4(0.0);
                    _4245 = float4(0.0);
                    _4247 = float4(0.0);
                    _4249 = float4(0.0);
                    _4251 = float4(0.0);
                    _4253 = float4(0.0);
                    spvUnsafeArray<float2, 10> _215;
                    float4 _4235;
                    uint3 _4238;
                    float _4240;
                    float4 _4242;
                    float4 _4244;
                    float4 _4246;
                    float4 _4248;
                    float4 _4250;
                    float4 _4252;
                    float4 _4254;
                    for (uint _4255 = 0u; _4255 < _4205; _4234 = _4235, _4237 = _4238, _4239 = _4240, _4241 = _4242, _4243 = _4244, _4245 = _4246, _4247 = _4248, _4249 = _4250, _4251 = _4252, _4253 = _4254, _4255++)
                    {
                        uint _4418;
                        float4 _4419;
                        float4 _4420;
                        if ((_4255 & 3u) == 0u)
                        {
                            uint _4268 = (_4169 + _4203) + _4255;
                            uint _4270 = min((_4205 - _4255), 4u);
                            uint _4272 = (_4268 + _4270) - 1u;
                            uint4 _4281 = IndexTexture.read(uint2(int3(int((_4268 >> 2u) & 4095u), int(_4268 >> 14u), 0).xy), 0);
                            uint4 _4290 = IndexTexture.read(uint2(int3(int((_4272 >> 2u) & 4095u), int(_4272 >> 14u), 0).xy), 0);
                            uint _4291 = _4268 & 3u;
                            uint4 _4321;
                            if (_4291 == 0u)
                            {
                                _4321 = _4281;
                            }
                            else
                            {
                                uint4 _4320;
                                if (_4291 == 1u)
                                {
                                    _4320 = uint4(_4281.yzw, _4290.x);
                                }
                                else
                                {
                                    uint4 _4314;
                                    if (_4291 == 2u)
                                    {
                                        _4314 = uint4(_4281.zw, _4290.xy);
                                    }
                                    else
                                    {
                                        _4314 = uint4(_4281.w, _4290.xyz);
                                    }
                                    _4320 = _4314;
                                }
                                _4321 = _4320;
                            }
                            uint _4328;
                            if (_4270 > 1u)
                            {
                                _4328 = _4321.y;
                            }
                            else
                            {
                                _4328 = _4321.x;
                            }
                            uint _4334;
                            if (_4270 > 2u)
                            {
                                _4334 = _4321.z;
                            }
                            else
                            {
                                _4334 = _4321.x;
                            }
                            uint _4340;
                            if (_4270 > 3u)
                            {
                                _4340 = _4321.w;
                            }
                            else
                            {
                                _4340 = _4321.x;
                            }
                            uint4 _4341 = uint4(_4321.x, _4328, _4334, _4340);
                            uint4 _4344 = uint4(_4166) + (_4341 & uint4(16383u));
                            uint _4345 = _4344.x;
                            uint _4354 = _4345 + 1u;
                            uint _4364 = _4344.y;
                            uint _4373 = _4364 + 1u;
                            uint _4382 = _4344.z;
                            uint _4391 = _4382 + 1u;
                            uint _4400 = _4344.w;
                            uint _4409 = _4400 + 1u;
                            _4238 = _4341.yzw;
                            _4244 = Texture0.read(uint2(int3(int(_4409 & 4095u), int(_4409 >> 12u), 0).xy), 0);
                            _4246 = Texture0.read(uint2(int3(int(_4400 & 4095u), int(_4400 >> 12u), 0).xy), 0);
                            _4248 = Texture0.read(uint2(int3(int(_4391 & 4095u), int(_4391 >> 12u), 0).xy), 0);
                            _4250 = Texture0.read(uint2(int3(int(_4382 & 4095u), int(_4382 >> 12u), 0).xy), 0);
                            _4252 = Texture0.read(uint2(int3(int(_4373 & 4095u), int(_4373 >> 12u), 0).xy), 0);
                            _4254 = Texture0.read(uint2(int3(int(_4364 & 4095u), int(_4364 >> 12u), 0).xy), 0);
                            _4418 = _4321.x;
                            _4419 = Texture0.read(uint2(int3(int(_4345 & 4095u), int(_4345 >> 12u), 0).xy), 0);
                            _4420 = Texture0.read(uint2(int3(int(_4354 & 4095u), int(_4354 >> 12u), 0).xy), 0);
                        }
                        else
                        {
                            _4238 = _4237.yzx;
                            _4244 = _4243;
                            _4246 = _4245;
                            _4248 = _4243;
                            _4250 = _4245;
                            _4252 = _4247;
                            _4254 = _4249;
                            _4418 = _4237.x;
                            _4419 = _4253;
                            _4420 = _4251;
                        }
                        uint _4422 = _4166 + (_4418 & 16383u);
                        float _4980;
                        float _4981;
                        if ((_4418 >> 14u) == 0u)
                        {
                            if ((precise::min(_4419.x, _4420.x) - in.in_var_COLOR4.z) >= _4209)
                            {
                                break;
                            }
                            float2 _4600 = precise::max(precise::max(precise::min(precise::min(_4419.xy, _4419.zw), _4420.xy) - _3578, _3578 - precise::max(precise::max(_4419.xy, _4419.zw), _4420.xy)), float2(0.0));
                            if (dot(_4600, _4600) >= _4212)
                            {
                                _4235 = _4234;
                                _4240 = _4239;
                                _4242 = _4241;
                                continue;
                            }
                            float2 _4833;
                            float _4834;
                            do
                            {
                                float2 _4607 = _4419.zw - _4419.xy;
                                float2 _4610 = (_4419.xy - (_4419.zw * 2.0)) + _4420.xy;
                                float2 _4611 = _4419.xy - _3578;
                                float _4612 = dot(_4610, _4610);
                                float _4613 = dot(_4607, _4607);
                                if (_4612 <= (9.999999717180685365747194737196e-10 * _4613))
                                {
                                    float2 _4618 = _4420.xy - _4419.xy;
                                    float _4621 = dot(_4618, _4618);
                                    float _4624 = fast::clamp(dot(_3578 - _4419.xy, _4618) / precise::max(_4621, 1.0000000031710768509710513471353e-30), 0.0, 1.0);
                                    float2 _4626 = _4611 + (_4618 * _4624);
                                    float _4627 = dot(_4626, _4626);
                                    bool _4633;
                                    if (!(_4624 <= 0.0))
                                    {
                                        _4633 = _4624 >= 1.0;
                                    }
                                    else
                                    {
                                        _4633 = true;
                                    }
                                    bool _4637;
                                    if (_4633)
                                    {
                                        _4637 = _4627 > 9.9999999600419720025001879548654e-13;
                                    }
                                    else
                                    {
                                        _4637 = false;
                                    }
                                    float2 _4645;
                                    if (_4637)
                                    {
                                        _4645 = _4626;
                                    }
                                    else
                                    {
                                        _4645 = float2(-_4618.y, _4618.x);
                                    }
                                    float _4646 = _4637 ? _4627 : _4621;
                                    float2 _4653;
                                    if (_4646 > 1.0000000195414813782625560981111e-24)
                                    {
                                        _4653 = _4645 * rsqrt(_4646);
                                    }
                                    else
                                    {
                                        _4653 = float2(1.0, 0.0);
                                    }
                                    _4833 = _4653;
                                    _4834 = length(_4626);
                                    break;
                                }
                                float _4655 = 1.0 / _4612;
                                float _4658 = (3.0 * dot(_4607, _4610)) * _4655;
                                float _4662 = ((2.0 * _4613) + dot(_4611, _4610)) * _4655;
                                float _4665 = _4658 * (-0.3333333432674407958984375);
                                float _4668 = _4662 - ((_4658 * _4658) * 0.3333333432674407958984375);
                                float _4675 = ((_4658 * (((2.0 * _4658) * _4658) - (9.0 * _4662))) * 0.037037037312984466552734375) + (dot(_4611, _4607) * _4655);
                                float _4680 = (_4675 * _4675) + (((_4668 * _4668) * _4668) * 0.1481481492519378662109375);
                                float _4740;
                                float _4741;
                                if (_4680 >= 0.0)
                                {
                                    float _4717 = sqrt(_4680);
                                    float _4723;
                                    if (_4675 >= 0.0)
                                    {
                                        _4723 = _4717;
                                    }
                                    else
                                    {
                                        _4723 = -_4717;
                                    }
                                    float _4725 = (-0.5) * (_4675 + _4723);
                                    float _4730 = ((_4725 < 0.0) ? (-1.0) : 1.0) * powr(abs(_4725), 0.3333333432674407958984375);
                                    float _4739;
                                    if (_4730 == 0.0)
                                    {
                                        _4739 = _4665;
                                    }
                                    else
                                    {
                                        _4739 = (_4730 - (_4668 / (3.0 * _4730))) + _4665;
                                    }
                                    _4740 = _4739;
                                    _4741 = _4739;
                                }
                                else
                                {
                                    float _4686 = sqrt(_4668 * (-0.3333333432674407958984375));
                                    float _4691 = fast::clamp(((-0.5) * _4675) / ((_4686 * _4686) * _4686), -1.0, 1.0);
                                    float _4693 = sqrt(1.0 + _4691);
                                    float _4695 = sqrt(1.0 - _4691);
                                    _4740 = ((-_4686) * (((((((((-0.004137463867664337158203125) * _4695) + 0.02655626647174358367919921875) * _4695) - 0.10604290664196014404296875) * _4695) + 0.815664112567901611328125) * _4695) + 1.0)) + _4665;
                                    _4741 = (_4686 * (((((((((-0.004137463867664337158203125) * _4693) + 0.02655626647174358367919921875) * _4693) - 0.10604290664196014404296875) * _4693) + 0.815664112567901611328125) * _4693) + 1.0)) + _4665;
                                }
                                float _4742 = fast::clamp(_4741, 0.0, 1.0);
                                float _4743 = fast::clamp(_4740, 0.0, 1.0);
                                float2 _4745 = _4607 * 2.0;
                                float2 _4748 = (((_4610 * _4742) + _4745) * _4742) + _4611;
                                float2 _4752 = (((_4610 * _4743) + _4745) * _4743) + _4611;
                                float _4753 = dot(_4748, _4748);
                                float _4754 = dot(_4752, _4752);
                                float _4757 = (_4754 < _4753) ? _4740 : _4741;
                                float2 _4758 = _4610 * _4757;
                                float2 _4761 = ((_4758 + _4745) * _4757) + _4611;
                                float2 _4762 = _4758 + _4607;
                                float _4767 = (2.0 * dot(_4762, _4762)) + dot(_4761, _4610);
                                float _4775;
                                if (_4767 > 0.0)
                                {
                                    _4775 = fast::clamp((-dot(_4761, _4762)) / _4767, -0.25, 0.25);
                                }
                                else
                                {
                                    _4775 = 0.0;
                                }
                                float _4777 = fast::clamp(_4757 + _4775, 0.0, 1.0);
                                float2 _4778 = _4610 * _4777;
                                float2 _4781 = ((_4778 + _4745) * _4777) + _4611;
                                float2 _4782 = _4778 + _4607;
                                float _4787 = (2.0 * dot(_4782, _4782)) + dot(_4781, _4610);
                                float _4795;
                                if (_4787 > 0.0)
                                {
                                    _4795 = fast::clamp((-dot(_4781, _4782)) / _4787, -0.25, 0.25);
                                }
                                else
                                {
                                    _4795 = 0.0;
                                }
                                float _4797 = fast::clamp(_4777 + _4795, 0.0, 1.0);
                                float2 _4798 = _4610 * _4797;
                                float2 _4801 = ((_4798 + _4745) * _4797) + _4611;
                                float _4802 = dot(_4801, _4801);
                                float2 _4804 = _4798 + _4607;
                                bool _4811;
                                if (!(_4797 <= 0.0))
                                {
                                    _4811 = _4797 >= 1.0;
                                }
                                else
                                {
                                    _4811 = true;
                                }
                                bool _4815;
                                if (_4811)
                                {
                                    _4815 = _4802 > 9.9999999600419720025001879548654e-13;
                                }
                                else
                                {
                                    _4815 = false;
                                }
                                float2 _4823;
                                if (_4815)
                                {
                                    _4823 = _4801;
                                }
                                else
                                {
                                    _4823 = float2(-_4804.y, _4804.x);
                                }
                                float _4824 = _4815 ? _4802 : dot(_4804, _4804);
                                float2 _4831;
                                if (_4824 > 1.0000000195414813782625560981111e-24)
                                {
                                    _4831 = _4823 * rsqrt(_4824);
                                }
                                else
                                {
                                    _4831 = float2(1.0, 0.0);
                                }
                                _4833 = _4831;
                                _4834 = sqrt(precise::min(precise::min(_4753, _4754), _4802));
                                break;
                            } while(false);
                            float _4837 = 0.5 * abs(dot(_4833, _4170));
                            float _4840 = 0.5 * abs(dot(_4833, _4171));
                            float _4842 = precise::max(precise::max(_4837, _4840), 1.0000000116860974230803549289703e-07);
                            float _4843 = precise::min(_4837, _4840);
                            float _4844 = in.in_var_COLOR4.z - _4834;
                            float _4845 = 2.0 * _4842;
                            float _4850 = precise::max((_4844 + _4842) + _4843, 0.0);
                            float _4851 = _4842 + _4843;
                            float _4853 = precise::max(_4851 - _4844, 0.0);
                            float _4858 = 1.0 / ((8.0 * _4842) * precise::max(_4843, 9.9999999747524270787835121154785e-07 * _4842));
                            float _4859 = _4843 - _4842;
                            float _4866;
                            if (_4844 < _4859)
                            {
                                _4866 = (_4850 * _4850) * _4858;
                            }
                            else
                            {
                                _4866 = 0.5 + (_4844 / _4845);
                            }
                            float _4867 = _4842 - _4843;
                            float _4875;
                            if (_4844 > _4867)
                            {
                                _4875 = 1.0 - ((_4853 * _4853) * _4858);
                            }
                            else
                            {
                                _4875 = _4866;
                            }
                            float _4878 = (-in.in_var_COLOR4.z) - _4834;
                            float _4883 = precise::max((_4878 + _4842) + _4843, 0.0);
                            float _4885 = precise::max(_4851 - _4878, 0.0);
                            float _4892;
                            if (_4878 < _4859)
                            {
                                _4892 = (_4883 * _4883) * _4858;
                            }
                            else
                            {
                                _4892 = 0.5 + (_4878 / _4845);
                            }
                            float _4900;
                            if (_4878 > _4867)
                            {
                                _4900 = 1.0 - ((_4885 * _4885) * _4858);
                            }
                            else
                            {
                                _4900 = _4892;
                            }
                            float _4902 = fast::clamp(_4875, 0.0, 1.0) - fast::clamp(_4900, 0.0, 1.0);
                            uint _4905 = uint(_4420.z + 0.5);
                            float _4907;
                            float2 _4910;
                            _4907 = -1000000015047466219876688855040.0;
                            _4910 = float2(1.0, 0.0);
                            for (uint _4912 = 0u; _4912 < _4905; )
                            {
                                uint _4917 = (_4422 + 2u) + _4912;
                                float4 _4925 = Texture0.read(uint2(int3(int(_4917 & 4095u), int(_4917 >> 12u), 0).xy), 0);
                                float2 _4926 = _4925.xy;
                                float _4929 = dot(_3578, _4926) + _4925.z;
                                bool _4930 = _4929 > _4907;
                                _4907 = precise::max(_4907, _4929);
                                _4910 = select(_4910, _4926, bool2(_4930));
                                _4912++;
                                continue;
                            }
                            float _4978;
                            if (_4905 > 0u)
                            {
                                float _4937 = 0.5 * abs(dot(_4910, _4170));
                                float _4940 = 0.5 * abs(dot(_4910, _4171));
                                float _4942 = precise::max(precise::max(_4937, _4940), 1.0000000116860974230803549289703e-07);
                                float _4943 = precise::min(_4937, _4940);
                                float _4944 = -_4907;
                                float _4950 = precise::max((_4944 + _4942) + _4943, 0.0);
                                float _4953 = precise::max((_4942 + _4943) - _4944, 0.0);
                                float _4958 = 1.0 / ((8.0 * _4942) * precise::max(_4943, 9.9999999747524270787835121154785e-07 * _4942));
                                float _4966;
                                if (_4944 < (_4943 - _4942))
                                {
                                    _4966 = (_4950 * _4950) * _4958;
                                }
                                else
                                {
                                    _4966 = 0.5 + (_4944 / (2.0 * _4942));
                                }
                                float _4975;
                                if (_4944 > (_4942 - _4943))
                                {
                                    _4975 = 1.0 - ((_4953 * _4953) * _4958);
                                }
                                else
                                {
                                    _4975 = _4966;
                                }
                                _4978 = _4902 * fast::clamp(_4975, 0.0, 1.0);
                            }
                            else
                            {
                                _4978 = _4902;
                            }
                            _4980 = _4420.w;
                            _4981 = _4978;
                        }
                        else
                        {
                            if (_4419.x >= _4209)
                            {
                                break;
                            }
                            float2 _4433 = _4420.xy - _3578;
                            float _4435 = _4229.x;
                            float _4436 = _4433.x;
                            float _4438 = _4232.x;
                            float _4439 = _4433.y;
                            float _4441 = (_4435 * _4436) + (_4438 * _4439);
                            float _4442 = abs(_4435);
                            float _4443 = abs(_4438);
                            float _4445 = (_4442 + _4443) * _4419.w;
                            float _4453 = 9.9999997473787516355514526367188e-06 * ((_4442 * (abs(_4436) + _4419.w)) + (_4443 * (abs(_4439) + _4419.w)));
                            bool _4463;
                            if (!(((_4441 + _4445) + _4453) <= (-0.5)))
                            {
                                _4463 = ((_4441 - _4445) - _4453) >= 0.5;
                            }
                            else
                            {
                                _4463 = true;
                            }
                            if (_4463)
                            {
                                _4235 = _4234;
                                _4240 = _4239;
                                _4242 = _4241;
                                continue;
                            }
                            uint _4469 = min(uint(_4419.y + 0.5), 9u);
                            uint _4471 = (_4469 + 1u) >> 1u;
                            _215[0] = _4420.xy;
                            _215[1] = _4420.zw;
                            for (uint _4476 = 1u; _4476 < _4471; )
                            {
                                uint _4482 = (_4422 + 1u) + _4476;
                                float4 _4490 = Texture0.read(uint2(int3(int(_4482 & 4095u), int(_4482 >> 12u), 0).xy), 0);
                                uint _4492 = 2u * _4476;
                                _215[_4492] = _4490.xy;
                                _215[_4492 + 1u] = _4490.zw;
                                _4476++;
                                continue;
                            }
                            float2 _4498 = _215[0] - _3578;
                            float2 _4503 = (_4229 * _4498.x) + (_4232 * _4498.y);
                            float2 _4505;
                            float _4508;
                            _4505 = _4503;
                            _4508 = 0.0;
                            float _4509;
                            float2 _4506;
                            for (uint _4510 = 1u; _4510 <= _4469; _4505 = _4506, _4508 = _4509, _4510++)
                            {
                                bool _4515 = _4510 == _4469;
                                float2 _4519 = _215[_4515 ? 0u : _4510] - _3578;
                                if (_4515)
                                {
                                    _4506 = _4503;
                                }
                                else
                                {
                                    _4506 = (_4229 * _4519.x) + (_4232 * _4519.y);
                                }
                                float _4529 = fast::clamp(_4505.x, -0.5, 0.5);
                                float _4531 = fast::clamp(_4506.x, -0.5, 0.5);
                                float _4532 = _4506.x - _4505.x;
                                float _4542;
                                if (abs(_4532) > 9.9999999600419720025001879548654e-13)
                                {
                                    _4542 = (_4506.y - _4505.y) / _4532;
                                }
                                else
                                {
                                    _4542 = 0.0;
                                }
                                float _4546 = _4505.y + ((_4529 - _4505.x) * _4542);
                                float _4549 = _4505.y + ((_4531 - _4505.x) * _4542);
                                float _4550 = precise::min(_4546, _4549);
                                float _4551 = precise::max(_4546, _4549);
                                float _4552 = _4551 - _4550;
                                float _4553 = fast::clamp(_4550, -0.5, 0.5);
                                float _4554 = fast::clamp(_4551, -0.5, 0.5);
                                float _4576;
                                if (_4552 > 9.9999999747524270787835121154785e-07)
                                {
                                    _4576 = (((0.5 * (_4554 - _4553)) * (_4554 + _4553)) + (0.5 * (precise::max(_4551 - precise::max(_4550, 0.5), 0.0) - precise::max(precise::min(_4551, -0.5) - _4550, 0.0)))) / _4552;
                                }
                                else
                                {
                                    _4576 = fast::clamp(0.5 * (_4550 + _4551), -0.5, 0.5);
                                }
                                _4509 = _4508 + ((_4531 - _4529) * (_4576 + 0.5));
                            }
                            _4980 = _4419.z;
                            _4981 = fast::clamp(abs(_4508), 0.0, 1.0);
                        }
                        float4 _5032;
                        float _5033;
                        float4 _5034;
                        if (_4981 > 0.0)
                        {
                            float4 _4987 = float4(_4241 == float4(_4980));
                            float4 _5029;
                            float _5030;
                            float4 _5031;
                            if (any(_4987 != float4(0.0)))
                            {
                                _5029 = precise::max(_4234, _4987 * _4981);
                                _5030 = _4239;
                                _5031 = _4241;
                            }
                            else
                            {
                                float _4999 = precise::min(precise::min(_4234.x, _4234.y), precise::min(_4234.z, _4234.w));
                                float4 _5002 = float4(_4234 == float4(_4999));
                                float _5003 = _5002.x;
                                float _5004 = _5002.y;
                                float _5005 = 1.0 - _5003;
                                float _5007 = _5002.z;
                                float _5009 = 1.0 - _5004;
                                float4 _5016 = float4(_5003, _5004 * _5005, (_5007 * _5005) * _5009, ((_5002.w * _5005) * _5009) * (1.0 - _5007));
                                float4 _5020 = float4(1.0) - _5016;
                                _5029 = (_4234 * _5020) + (_5016 * _4981);
                                _5030 = _4239 + (_4999 * (1.0 - _4239));
                                _5031 = (_4241 * _5020) + (_5016 * _4980);
                            }
                            _5032 = _5029;
                            _5033 = _5030;
                            _5034 = _5031;
                        }
                        else
                        {
                            _5032 = _4234;
                            _5033 = _4239;
                            _5034 = _4241;
                        }
                        _4235 = _5032;
                        _4240 = _5033;
                        _4242 = _5034;
                    }
                    float _5038 = _4239 + (_4234.x * (1.0 - _4239));
                    float _5042 = _5038 + (_4234.y * (1.0 - _5038));
                    float _5046 = _5042 + (_4234.z * (1.0 - _5042));
                    float _5050 = _5046 + (_4234.w * (1.0 - _5046));
                    float _5074;
                    do
                    {
                        if (in.in_var_COLOR4.w == 0.0)
                        {
                            _5074 = _5050;
                            break;
                        }
                        _5074 = mix(_5050, Texture2.read(uint2(int3(int(rint(fast::clamp(_5050, 0.0, 1.0) * 255.0)), int(in.in_var_COLOR7.x + 0.5), 0).xy), 0).w, in.in_var_COLOR7.z);
                        break;
                    } while(false);
                    _5083 = (in.in_var_COLOR6 * _5074) + ((in.in_var_COLOR0 * _4161) * (1.0 - (in.in_var_COLOR6.w * _5074)));
                }
                else
                {
                    float4 _3574;
                    if (_227 == 1u)
                    {
                        float2 _2853 = (in.in_var_TEXCOORD1 * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                        float2 _2854 = fwidth(_2853);
                        float _2856 = precise::max(_2854.x, 9.9999999747524270787835121154785e-07);
                        float _2858 = precise::max(_2854.y, 9.9999999747524270787835121154785e-07);
                        uint _2861 = uint(in.in_var_COLOR1.z);
                        uint _2864 = uint(in.in_var_COLOR1.w);
                        float _2867 = _2853.x - (0.5 * _2856);
                        float _2868 = _2853.y;
                        float _2870 = _2868 - (0.5 * _2858);
                        float _2871 = _2867 + _2856;
                        float _2874 = in.in_var_COLOR3.z - 1.0;
                        float _2882 = fast::clamp(floor((_2868 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _2874);
                        bool _2884 = _2858 > (0.5 * in.in_var_COLOR3.y);
                        float _2892;
                        if (_2884)
                        {
                            _2892 = fast::clamp(floor((_2870 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _2874);
                        }
                        else
                        {
                            _2892 = _2882;
                        }
                        float _2901;
                        if (_2884)
                        {
                            _2901 = fast::clamp(floor(((_2870 + _2858) - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _2874);
                        }
                        else
                        {
                            _2901 = _2882;
                        }
                        uint _2902 = uint(_2892);
                        float4 _2904;
                        float4 _2907;
                        float4 _2909;
                        float4 _2911;
                        float4 _2913;
                        float4 _2915;
                        float _2917;
                        _2904 = float4(0.0);
                        _2907 = float4(0.0);
                        _2909 = float4(0.0);
                        _2911 = float4(0.0);
                        _2913 = float4(0.0);
                        _2915 = float4(0.0);
                        _2917 = 0.0;
                        float4 _2905;
                        float4 _2908;
                        float4 _2910;
                        float4 _2912;
                        float4 _2914;
                        float4 _2916;
                        float _2918;
                        for (uint _2919 = _2902; _2919 <= uint(_2901); _2904 = _2905, _2907 = _2908, _2909 = _2910, _2911 = _2912, _2913 = _2914, _2915 = _2916, _2917 = _2918, _2919++)
                        {
                            uint _2928 = uint(in.in_var_COLOR3.w) + _2919;
                            uint4 _2936 = IndexTexture.read(uint2(int3(int(_2928 & 4095u), int(_2928 >> 12u), 0).xy), 0);
                            uint _2937 = _2936.x;
                            uint _2938 = _2936.y;
                            float4 _2942;
                            float4 _2944;
                            float4 _2946;
                            float4 _2948;
                            float4 _2950;
                            float4 _2952;
                            _2918 = _2917;
                            _2942 = _2904;
                            _2944 = _2907;
                            _2946 = _2909;
                            _2948 = _2911;
                            _2950 = _2913;
                            _2952 = _2915;
                            float _2940;
                            float4 _2943;
                            float4 _2945;
                            float4 _2947;
                            float4 _2949;
                            float4 _2951;
                            float4 _2953;
                            uint _2954 = 0u;
                            for (;;)
                            {
                                if (_2954 < _2938)
                                {
                                    float4 _3114;
                                    float4 _3115;
                                    if ((_2954 & 3u) == 0u)
                                    {
                                        uint _2965 = (_2864 + _2937) + _2954;
                                        uint _2967 = min((_2938 - _2954), 4u);
                                        uint _2969 = (_2965 + _2967) - 1u;
                                        uint4 _2978 = IndexTexture.read(uint2(int3(int((_2965 >> 2u) & 4095u), int(_2965 >> 14u), 0).xy), 0);
                                        uint4 _2987 = IndexTexture.read(uint2(int3(int((_2969 >> 2u) & 4095u), int(_2969 >> 14u), 0).xy), 0);
                                        uint _2988 = _2965 & 3u;
                                        uint4 _3018;
                                        if (_2988 == 0u)
                                        {
                                            _3018 = _2978;
                                        }
                                        else
                                        {
                                            uint4 _3017;
                                            if (_2988 == 1u)
                                            {
                                                _3017 = uint4(_2978.yzw, _2987.x);
                                            }
                                            else
                                            {
                                                uint4 _3011;
                                                if (_2988 == 2u)
                                                {
                                                    _3011 = uint4(_2978.zw, _2987.xy);
                                                }
                                                else
                                                {
                                                    _3011 = uint4(_2978.w, _2987.xyz);
                                                }
                                                _3017 = _3011;
                                            }
                                            _3018 = _3017;
                                        }
                                        uint _3025;
                                        if (_2967 > 1u)
                                        {
                                            _3025 = _3018.y;
                                        }
                                        else
                                        {
                                            _3025 = _3018.x;
                                        }
                                        uint _3031;
                                        if (_2967 > 2u)
                                        {
                                            _3031 = _3018.z;
                                        }
                                        else
                                        {
                                            _3031 = _3018.x;
                                        }
                                        uint _3037;
                                        if (_2967 > 3u)
                                        {
                                            _3037 = _3018.w;
                                        }
                                        else
                                        {
                                            _3037 = _3018.x;
                                        }
                                        uint4 _3041 = uint4(_2861) + (uint4(2u) * uint4(_3018.x, _3025, _3031, _3037));
                                        uint _3042 = _3041.x;
                                        uint _3051 = _3042 + 1u;
                                        uint _3060 = _3041.y;
                                        uint _3069 = _3060 + 1u;
                                        uint _3078 = _3041.z;
                                        uint _3087 = _3078 + 1u;
                                        uint _3096 = _3041.w;
                                        uint _3105 = _3096 + 1u;
                                        _2943 = Texture0.read(uint2(int3(int(_3105 & 4095u), int(_3105 >> 12u), 0).xy), 0);
                                        _2945 = Texture0.read(uint2(int3(int(_3096 & 4095u), int(_3096 >> 12u), 0).xy), 0);
                                        _2947 = Texture0.read(uint2(int3(int(_3087 & 4095u), int(_3087 >> 12u), 0).xy), 0);
                                        _2949 = Texture0.read(uint2(int3(int(_3078 & 4095u), int(_3078 >> 12u), 0).xy), 0);
                                        _2951 = Texture0.read(uint2(int3(int(_3069 & 4095u), int(_3069 >> 12u), 0).xy), 0);
                                        _2953 = Texture0.read(uint2(int3(int(_3060 & 4095u), int(_3060 >> 12u), 0).xy), 0);
                                        _3114 = Texture0.read(uint2(int3(int(_3042 & 4095u), int(_3042 >> 12u), 0).xy), 0);
                                        _3115 = Texture0.read(uint2(int3(int(_3051 & 4095u), int(_3051 >> 12u), 0).xy), 0);
                                    }
                                    else
                                    {
                                        _2943 = _2942;
                                        _2945 = _2944;
                                        _2947 = _2942;
                                        _2949 = _2944;
                                        _2951 = _2946;
                                        _2953 = _2948;
                                        _3114 = _2952;
                                        _3115 = _2950;
                                    }
                                    if (precise::min(_3114.x, _3115.x) >= _2871)
                                    {
                                        _2905 = _2943;
                                        _2908 = _2945;
                                        _2910 = _2947;
                                        _2912 = _2949;
                                        _2914 = _2951;
                                        _2916 = _2953;
                                        break;
                                    }
                                    if (_3114.y == _3115.y)
                                    {
                                        _2940 = _2918;
                                        uint _2955 = _2954 + 1u;
                                        _2918 = _2940;
                                        _2942 = _2943;
                                        _2944 = _2945;
                                        _2946 = _2947;
                                        _2948 = _2949;
                                        _2950 = _2951;
                                        _2952 = _2953;
                                        _2954 = _2955;
                                        continue;
                                    }
                                    if (_2884)
                                    {
                                        if (uint(fast::clamp(floor((precise::min(_3114.y, _3115.y) - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), _2892, _2901)) != _2919)
                                        {
                                            _2940 = _2918;
                                            uint _2955 = _2954 + 1u;
                                            _2918 = _2940;
                                            _2942 = _2943;
                                            _2944 = _2945;
                                            _2946 = _2947;
                                            _2948 = _2949;
                                            _2950 = _2951;
                                            _2952 = _2953;
                                            _2954 = _2955;
                                            continue;
                                        }
                                    }
                                    float _3416;
                                    do
                                    {
                                        float _3142 = _2870 + _2858;
                                        float _3143 = precise::min(_3114.y, _3115.y);
                                        float _3144 = precise::max(_3114.y, _3115.y);
                                        bool _3150;
                                        if (!(_3144 <= _2870))
                                        {
                                            _3150 = _3143 >= _3142;
                                        }
                                        else
                                        {
                                            _3150 = true;
                                        }
                                        if (_3150)
                                        {
                                            _3416 = 0.0;
                                            break;
                                        }
                                        float _3153 = _3115.x - _3114.x;
                                        float _3154 = _3115.y - _3114.y;
                                        if (_3114.x == _3115.x)
                                        {
                                            _3416 = -((!(_3114.x < _2871)) ? 0.0 : ((float(int(sign(_3154))) * precise::min(_2856, _2871 - _3114.x)) * (precise::min(_3144, _3142) - precise::max(_3143, _2870))));
                                            break;
                                        }
                                        float _3176 = 2.0 * (_3114.w - _3114.y);
                                        float _3177 = _3176 * _3176;
                                        float _3178 = 4.0 * ((_3114.y + _3115.y) - (2.0 * _3114.w));
                                        float _3184 = float(int(sign(_3154)));
                                        float _3188 = _3176 + (_3184 * sqrt(precise::max(_3177 - (_3178 * (_3114.y - _2870)), 0.0)));
                                        float _3196;
                                        if (_3188 != 0.0)
                                        {
                                            _3196 = (2.0 * (_2870 - _3114.y)) / _3188;
                                        }
                                        else
                                        {
                                            _3196 = 0.0;
                                        }
                                        float _3203 = _3176 + (_3184 * sqrt(precise::max(_3177 - (_3178 * (_3114.y - _3142)), 0.0)));
                                        float _3211;
                                        if (_3203 != 0.0)
                                        {
                                            _3211 = (2.0 * (_3142 - _3114.y)) / _3203;
                                        }
                                        else
                                        {
                                            _3211 = 0.0;
                                        }
                                        bool _3212 = _3154 > 0.0;
                                        float _3213 = _3212 ? _3196 : _3211;
                                        float _3214 = _3212 ? _3211 : _3196;
                                        float _3215 = fast::clamp(_3213, 0.0, 1.0);
                                        float _3218 = mix(mix(_3114.x, _3114.z, _3215), mix(_3114.z, _3115.x, _3215), _3215);
                                        float _3221 = mix(mix(_3114.y, _3114.w, _3215), mix(_3114.w, _3115.y, _3215), _3215);
                                        float _3222 = fast::clamp(_3214, 0.0, 1.0);
                                        float _3225 = mix(mix(_3114.x, _3114.z, _3222), mix(_3114.z, _3115.x, _3222), _3222);
                                        float _3228 = mix(mix(_3114.y, _3114.w, _3222), mix(_3114.w, _3115.y, _3222), _3222);
                                        if (precise::max(_3218, _3225) <= _2867)
                                        {
                                            _3416 = -((_3228 - _3221) * _2856);
                                            break;
                                        }
                                        bool _3241 = _3153 > 0.0;
                                        float _3242 = _3241 ? 0.0 : 1.0;
                                        float _3243 = _3241 ? _3115.x : _3114.x;
                                        float _3244 = _3241 ? _3114.x : _3115.x;
                                        float _3245 = _3241 ? _2871 : _2867;
                                        float _3246 = _3241 ? _2867 : _2871;
                                        float _3248 = 2.0 * (_3114.z - _3114.x);
                                        float _3249 = _3248 * _3248;
                                        float _3250 = 4.0 * ((_3114.x + _3115.x) - (2.0 * _3114.z));
                                        float _3256 = float(int(sign(_3153)));
                                        float _3260 = _3248 + (_3256 * sqrt(precise::max(_3249 - (_3250 * (_3114.x - _3246)), 0.0)));
                                        float _3268;
                                        if (_3260 != 0.0)
                                        {
                                            _3268 = (2.0 * (_3246 - _3114.x)) / _3260;
                                        }
                                        else
                                        {
                                            _3268 = 0.0;
                                        }
                                        float _3275 = _3248 + (_3256 * sqrt(precise::max(_3249 - (_3250 * (_3114.x - _3245)), 0.0)));
                                        float _3283;
                                        if (_3275 != 0.0)
                                        {
                                            _3283 = (2.0 * (_3245 - _3114.x)) / _3275;
                                        }
                                        else
                                        {
                                            _3283 = 0.0;
                                        }
                                        float _3294;
                                        if (_3244 >= _3246)
                                        {
                                            _3294 = _3242;
                                        }
                                        else
                                        {
                                            float _3293;
                                            if (_3243 <= _3246)
                                            {
                                                _3293 = 1.0 - _3242;
                                            }
                                            else
                                            {
                                                _3293 = _3268;
                                            }
                                            _3294 = _3293;
                                        }
                                        float _3305;
                                        if (_3244 >= _3245)
                                        {
                                            _3305 = _3242;
                                        }
                                        else
                                        {
                                            float _3304;
                                            if (_3243 <= _3245)
                                            {
                                                _3304 = 1.0 - _3242;
                                            }
                                            else
                                            {
                                                _3304 = _3283;
                                            }
                                            _3305 = _3304;
                                        }
                                        float _3307 = fast::clamp(precise::max(_3213, _3294), 0.0, 1.0);
                                        float _3309 = fast::clamp(precise::min(_3214, _3305), 0.0, 1.0);
                                        bool _3310 = _3213 >= _3294;
                                        bool _3311 = _3214 <= _3305;
                                        float _3318;
                                        if (_3310)
                                        {
                                            _3318 = _3218;
                                        }
                                        else
                                        {
                                            _3318 = mix(mix(_3114.x, _3114.z, _3307), mix(_3114.z, _3115.x, _3307), _3307);
                                        }
                                        float _3325;
                                        if (_3310)
                                        {
                                            _3325 = _3221;
                                        }
                                        else
                                        {
                                            _3325 = mix(mix(_3114.y, _3114.w, _3307), mix(_3114.w, _3115.y, _3307), _3307);
                                        }
                                        float _3332;
                                        if (_3311)
                                        {
                                            _3332 = _3225;
                                        }
                                        else
                                        {
                                            _3332 = mix(mix(_3114.x, _3114.z, _3309), mix(_3114.z, _3115.x, _3309), _3309);
                                        }
                                        float _3339;
                                        if (_3311)
                                        {
                                            _3339 = _3228;
                                        }
                                        else
                                        {
                                            _3339 = mix(mix(_3114.y, _3114.w, _3309), mix(_3114.w, _3115.y, _3309), _3309);
                                        }
                                        float _3371;
                                        if (_3241)
                                        {
                                            float _3370;
                                            if (_3307 > 0.0)
                                            {
                                                float _3367;
                                                if (_3212)
                                                {
                                                    _3367 = _3325 - precise::max(_2870, _3114.y);
                                                }
                                                else
                                                {
                                                    _3367 = precise::min(_3142, _3114.y) - _3325;
                                                }
                                                _3370 = (_3184 * _3367) * _2856;
                                            }
                                            else
                                            {
                                                _3370 = 0.0;
                                            }
                                            _3371 = _3370;
                                        }
                                        else
                                        {
                                            float _3356;
                                            if (_3309 < 1.0)
                                            {
                                                float _3353;
                                                if (_3212)
                                                {
                                                    _3353 = precise::min(_3142, _3115.y) - _3339;
                                                }
                                                else
                                                {
                                                    _3353 = _3339 - precise::max(_2870, _3115.y);
                                                }
                                                _3356 = (_3184 * _3353) * _2856;
                                            }
                                            else
                                            {
                                                _3356 = 0.0;
                                            }
                                            _3371 = _3356;
                                        }
                                        float _3374 = 0.5 * (_3318 + _3332);
                                        float _3378 = 0.5 * (_3307 + _3309);
                                        float _3381 = mix(mix(_3114.x, _3114.z, _3378), mix(_3114.z, _3115.x, _3378), _3378);
                                        float _3384 = mix(mix(_3114.y, _3114.w, _3378), mix(_3114.w, _3115.y, _3378), _3378);
                                        float _3385 = _3381 - _3374;
                                        float _3388 = _3384 - (0.5 * (_3325 + _3339));
                                        bool _3398;
                                        if (sqrt((_3385 * _3385) + (_3388 * _3388)) > (_2856 * 0.03125))
                                        {
                                            _3398 = _3309 > _3307;
                                        }
                                        else
                                        {
                                            _3398 = false;
                                        }
                                        float _3412;
                                        if (_3398)
                                        {
                                            _3412 = ((_2871 - (0.5 * (_3318 + _3381))) * (_3384 - _3325)) + ((_2871 - (0.5 * (_3381 + _3332))) * (_3339 - _3384));
                                        }
                                        else
                                        {
                                            _3412 = (_2871 - _3374) * (_3339 - _3325);
                                        }
                                        _3416 = -((precise::min(_3218, _3225) >= _2871) ? 0.0 : (_3371 + _3412));
                                        break;
                                    } while(false);
                                    _2940 = _2918 + _3416;
                                    uint _2955 = _2954 + 1u;
                                    _2918 = _2940;
                                    _2942 = _2943;
                                    _2944 = _2945;
                                    _2946 = _2947;
                                    _2948 = _2949;
                                    _2950 = _2951;
                                    _2952 = _2953;
                                    _2954 = _2955;
                                    continue;
                                }
                                else
                                {
                                    _2905 = _2942;
                                    _2908 = _2944;
                                    _2910 = _2946;
                                    _2912 = _2948;
                                    _2914 = _2950;
                                    _2916 = _2952;
                                    break;
                                }
                            }
                        }
                        float _3421 = precise::min(abs(_2917 / (_2856 * _2858)), 1.0);
                        float _3428 = (_3421 * (1.0 + in.in_var_COLOR4.x)) / (1.0 + (in.in_var_COLOR4.x * _3421));
                        float _3564;
                        do
                        {
                            if (in.in_var_COLOR4.y > 0.5)
                            {
                                _3564 = Texture2.read(uint2(int3(int(rint(_3428 * 255.0)), int(rint(in.in_var_COLOR1.y * 255.0)), 0).xy), 0).w;
                                break;
                            }
                            float _3563;
                            do
                            {
                                if (_3428 < 0.866666972637176513671875)
                                {
                                    float _3500 = _3428 * _3428;
                                    float _3501 = _3500 * _3428;
                                    float _3502 = _3501 * _3428;
                                    float _3503 = in.in_var_COLOR1.y * in.in_var_COLOR1.y;
                                    float _3504 = _3503 * in.in_var_COLOR1.y;
                                    float _3505 = _3504 * in.in_var_COLOR1.y;
                                    float _3562 = fast::clamp(_3428 + ((_3428 * (1.0 - _3428)) * (((((((((((((((((((((-0.529514312744140625) + (0.672933638095855712890625 * in.in_var_COLOR1.y)) - (0.997008144855499267578125 * _3428)) - (6.97618961334228515625 * _3503)) - ((1.241634368896484375 * _3428) * in.in_var_COLOR1.y)) + (8.015369415283203125 * _3500)) + (52.680553436279296875 * _3504)) - ((23.9237995147705078125 * _3428) * _3503)) + ((26.8822956085205078125 * _3500) * in.in_var_COLOR1.y)) - (31.4318714141845703125 * _3501)) - (72.309783935546875 * _3505)) + ((7.179834842681884765625 * _3428) * _3504)) + ((22.1490955352783203125 * _3500) * _3503)) - ((44.219791412353515625 * _3501) * in.in_var_COLOR1.y)) + (45.147449493408203125 * _3502)) + (29.235294342041015625 * powr(in.in_var_COLOR1.y, 5.0))) + ((3.7994887828826904296875 * _3428) * _3505)) - ((5.774257659912109375 * _3500) * _3504)) - ((12.09290027618408203125 * _3501) * _3503)) + ((27.816440582275390625 * _3502) * in.in_var_COLOR1.y)) - (23.56078338623046875 * powr(_3428, 5.0)))), 0.0, 1.0);
                                    _3563 = _3562;
                                    break;
                                }
                                else
                                {
                                    float _3455 = _3428 * _3428;
                                    float _3456 = _3455 * _3428;
                                    float _3458 = in.in_var_COLOR1.y * in.in_var_COLOR1.y;
                                    float _3459 = _3458 * in.in_var_COLOR1.y;
                                    _3563 = fast::clamp(_3428 + ((_3428 * (1.0 - _3428)) * ((((((((((((((359.744049072265625 - (192.8896636962890625 * in.in_var_COLOR1.y)) - (856.576904296875 * _3428)) - (309.42547607421875 * _3458)) + ((1099.493896484375 * _3428) * in.in_var_COLOR1.y)) + (75.8802642822265625 * _3455)) - (82.2700958251953125 * _3459)) + ((837.44329833984375 * _3428) * _3458)) - ((1796.80322265625 * _3455) * in.in_var_COLOR1.y)) + (1033.9127197265625 * _3456)) - (2.5168631076812744140625 * (_3459 * in.in_var_COLOR1.y))) + ((98.20291900634765625 * _3428) * _3459)) - ((559.15911865234375 * _3455) * _3458)) + ((914.3739013671875 * _3456) * in.in_var_COLOR1.y)) - (619.1995849609375 * (_3456 * _3428)))), 0.0, 1.0);
                                    break;
                                }
                                break; // unreachable workaround
                            } while(false);
                            _3564 = _3563;
                            break;
                        } while(false);
                        float _3567 = _3564 * in.in_var_COLOR0.w;
                        _3574 = float4(in.in_var_COLOR0.xyz * _3567, _3567);
                    }
                    else
                    {
                        float _2558;
                        if (_227 == 4u)
                        {
                            float2 _1739 = dfdx(in.in_var_TEXCOORD1);
                            float2 _1740 = dfdy(in.in_var_TEXCOORD1);
                            uint _1744 = uint(in.in_var_COLOR1.y + 0.5);
                            float2 _1748 = in.in_var_TEXCOORD1 - in.in_var_COLOR2.xy;
                            bool _1753;
                            if (_1744 <= 4u)
                            {
                                _1753 = _1744 != 2u;
                            }
                            else
                            {
                                _1753 = false;
                            }
                            float _2557;
                            if (_1753)
                            {
                                float _2166 = _1739.x;
                                float _2167 = _1740.y;
                                float _2169 = _1739.y;
                                float _2170 = _1740.x;
                                float _2172 = (_2166 * _2167) - (_2169 * _2170);
                                float _2179;
                                if (abs(_2172) > 1.0000000031710768509710513471353e-30)
                                {
                                    _2179 = 1.0 / _2172;
                                }
                                else
                                {
                                    _2179 = 0.0;
                                }
                                float2 _2182 = float2(_2167, -_2169) * _2179;
                                float2 _2185 = float2(-_2170, _2166) * _2179;
                                float2 _2188 = in.in_var_COLOR2.zw - float2(in.in_var_COLOR1.z);
                                float _2197 = _2188.x;
                                bool _2203;
                                if (_2197 > 0.0)
                                {
                                    _2203 = _2188.y > 0.0;
                                }
                                else
                                {
                                    _2203 = false;
                                }
                                uint _2204 = _2203 ? 2u : 1u;
                                float2 _2308;
                                float2 _2309;
                                float2 _2310;
                                float _2311;
                                float _2312;
                                uint _2313;
                                if (_1744 <= 1u)
                                {
                                    float2 _2291 = in.in_var_COLOR2.zw - in.in_var_COLOR2.xy;
                                    float2 _2292 = fast::normalize(_2291);
                                    float2 _2301;
                                    if (_1744 == 1u)
                                    {
                                        _2301 = _2292 * in.in_var_COLOR1.z;
                                    }
                                    else
                                    {
                                        _2301 = float2(0.0);
                                    }
                                    _2308 = float2(-_2292.y, _2292.x) * in.in_var_COLOR1.z;
                                    _2309 = (_2291 * 0.5) + _2301;
                                    _2310 = (in.in_var_COLOR2.xy + in.in_var_COLOR2.zw) * 0.5;
                                    _2311 = 1.0;
                                    _2312 = 0.0;
                                    _2313 = 1u;
                                }
                                else
                                {
                                    bool _2209 = _1744 == 4u;
                                    float2 _2286;
                                    float2 _2287;
                                    float _2288;
                                    uint _2289;
                                    if (_2209)
                                    {
                                        float2 _2213 = abs(_1748) - in.in_var_COLOR2.zw;
                                        float _2214 = _2213.x;
                                        bool _2220;
                                        if (_2214 > 0.0)
                                        {
                                            _2220 = _2213.y > 0.0;
                                        }
                                        else
                                        {
                                            _2220 = false;
                                        }
                                        float2 _2233;
                                        if (_2220)
                                        {
                                            _2233 = fast::normalize(_2213 * float2(int2(sign(_1748))));
                                        }
                                        else
                                        {
                                            _2233 = select(float2(0.0, 1.0), float2(1.0, 0.0), bool2(_2214 > _2213.y));
                                        }
                                        float _2236 = 0.5 * abs(dot(_2233, _1739));
                                        float _2239 = 0.5 * abs(dot(_2233, _1740));
                                        float _2241 = precise::max(precise::max(_2236, _2239), 1.0000000116860974230803549289703e-07);
                                        float _2242 = precise::min(_2236, _2239);
                                        float _2249 = in.in_var_COLOR1.z - (precise::min(precise::max(_2214, _2213.y), 0.0) + length(precise::max(_2213, float2(0.0))));
                                        float _2255 = precise::max((_2249 + _2241) + _2242, 0.0);
                                        float _2258 = precise::max((_2241 + _2242) - _2249, 0.0);
                                        float _2263 = 1.0 / ((8.0 * _2241) * precise::max(_2242, 9.9999999747524270787835121154785e-07 * _2241));
                                        float _2271;
                                        if (_2249 < (_2242 - _2241))
                                        {
                                            _2271 = (_2255 * _2255) * _2263;
                                        }
                                        else
                                        {
                                            _2271 = 0.5 + (_2249 / (2.0 * _2241));
                                        }
                                        float _2280;
                                        if (_2249 > (_2241 - _2242))
                                        {
                                            _2280 = 1.0 - ((_2258 * _2258) * _2263);
                                        }
                                        else
                                        {
                                            _2280 = _2271;
                                        }
                                        _2286 = float2(0.0, _2188.y);
                                        _2287 = float2(_2197, 0.0);
                                        _2288 = fast::clamp(_2280, 0.0, 1.0);
                                        _2289 = _2204 - 1u;
                                    }
                                    else
                                    {
                                        _2286 = float2(0.0, in.in_var_COLOR2.w + in.in_var_COLOR1.z);
                                        _2287 = float2(in.in_var_COLOR2.z + in.in_var_COLOR1.z, 0.0);
                                        _2288 = 0.0;
                                        _2289 = _2204;
                                    }
                                    _2308 = _2286;
                                    _2309 = _2287;
                                    _2310 = in.in_var_COLOR2.xy;
                                    _2311 = _2209 ? (-1.0) : 1.0;
                                    _2312 = _2288;
                                    _2313 = _2289;
                                }
                                float2 _2315;
                                float2 _2318;
                                float _2321;
                                _2315 = _2308;
                                _2318 = _2309;
                                _2321 = _2312;
                                float2 _2316;
                                float2 _2319;
                                float _2322;
                                float _2320 = _2311;
                                uint _2323 = 0u;
                                for (; _2323 < _2313; _2315 = _2316, _2318 = _2319, _2320 = -1.0, _2321 = _2322, _2323++)
                                {
                                    float2 _2328 = _2310 - in.in_var_TEXCOORD1;
                                    float2 _2333 = (_2182 * _2328.x) + (_2185 * _2328.y);
                                    float2 _2338 = (_2182 * _2318.x) + (_2185 * _2318.y);
                                    float2 _2343 = (_2182 * _2315.x) + (_2185 * _2315.y);
                                    float2 _2344 = _2333 - _2338;
                                    float2 _2345 = _2344 - _2343;
                                    float2 _2346 = _2333 + _2338;
                                    float2 _2347 = _2346 - _2343;
                                    float2 _2348 = _2346 + _2343;
                                    float2 _2349 = _2344 + _2343;
                                    float _2350 = _2345.x;
                                    float _2351 = fast::clamp(_2350, -0.5, 0.5);
                                    float _2352 = _2347.x;
                                    float _2353 = fast::clamp(_2352, -0.5, 0.5);
                                    float _2354 = _2352 - _2350;
                                    float _2364;
                                    if (abs(_2354) > 9.9999999600419720025001879548654e-13)
                                    {
                                        _2364 = (_2347.y - _2345.y) / _2354;
                                    }
                                    else
                                    {
                                        _2364 = 0.0;
                                    }
                                    float _2365 = _2345.y;
                                    float _2368 = _2365 + ((_2351 - _2350) * _2364);
                                    float _2371 = _2365 + ((_2353 - _2350) * _2364);
                                    float _2372 = precise::min(_2368, _2371);
                                    float _2373 = precise::max(_2368, _2371);
                                    float _2374 = _2373 - _2372;
                                    float _2375 = fast::clamp(_2372, -0.5, 0.5);
                                    float _2376 = fast::clamp(_2373, -0.5, 0.5);
                                    float _2398;
                                    if (_2374 > 9.9999999747524270787835121154785e-07)
                                    {
                                        _2398 = (((0.5 * (_2376 - _2375)) * (_2376 + _2375)) + (0.5 * (precise::max(_2373 - precise::max(_2372, 0.5), 0.0) - precise::max(precise::min(_2373, -0.5) - _2372, 0.0)))) / _2374;
                                    }
                                    else
                                    {
                                        _2398 = fast::clamp(0.5 * (_2372 + _2373), -0.5, 0.5);
                                    }
                                    float _2402 = _2348.x;
                                    float _2403 = fast::clamp(_2402, -0.5, 0.5);
                                    float _2404 = _2402 - _2352;
                                    float _2414;
                                    if (abs(_2404) > 9.9999999600419720025001879548654e-13)
                                    {
                                        _2414 = (_2348.y - _2347.y) / _2404;
                                    }
                                    else
                                    {
                                        _2414 = 0.0;
                                    }
                                    float _2415 = _2347.y;
                                    float _2418 = _2415 + ((_2353 - _2352) * _2414);
                                    float _2421 = _2415 + ((_2403 - _2352) * _2414);
                                    float _2422 = precise::min(_2418, _2421);
                                    float _2423 = precise::max(_2418, _2421);
                                    float _2424 = _2423 - _2422;
                                    float _2425 = fast::clamp(_2422, -0.5, 0.5);
                                    float _2426 = fast::clamp(_2423, -0.5, 0.5);
                                    float _2448;
                                    if (_2424 > 9.9999999747524270787835121154785e-07)
                                    {
                                        _2448 = (((0.5 * (_2426 - _2425)) * (_2426 + _2425)) + (0.5 * (precise::max(_2423 - precise::max(_2422, 0.5), 0.0) - precise::max(precise::min(_2423, -0.5) - _2422, 0.0)))) / _2424;
                                    }
                                    else
                                    {
                                        _2448 = fast::clamp(0.5 * (_2422 + _2423), -0.5, 0.5);
                                    }
                                    float _2453 = _2349.x;
                                    float _2454 = fast::clamp(_2453, -0.5, 0.5);
                                    float _2455 = _2453 - _2402;
                                    float _2465;
                                    if (abs(_2455) > 9.9999999600419720025001879548654e-13)
                                    {
                                        _2465 = (_2349.y - _2348.y) / _2455;
                                    }
                                    else
                                    {
                                        _2465 = 0.0;
                                    }
                                    float _2466 = _2348.y;
                                    float _2469 = _2466 + ((_2403 - _2402) * _2465);
                                    float _2472 = _2466 + ((_2454 - _2402) * _2465);
                                    float _2473 = precise::min(_2469, _2472);
                                    float _2474 = precise::max(_2469, _2472);
                                    float _2475 = _2474 - _2473;
                                    float _2476 = fast::clamp(_2473, -0.5, 0.5);
                                    float _2477 = fast::clamp(_2474, -0.5, 0.5);
                                    float _2499;
                                    if (_2475 > 9.9999999747524270787835121154785e-07)
                                    {
                                        _2499 = (((0.5 * (_2477 - _2476)) * (_2477 + _2476)) + (0.5 * (precise::max(_2474 - precise::max(_2473, 0.5), 0.0) - precise::max(precise::min(_2474, -0.5) - _2473, 0.0)))) / _2475;
                                    }
                                    else
                                    {
                                        _2499 = fast::clamp(0.5 * (_2473 + _2474), -0.5, 0.5);
                                    }
                                    float _2504 = _2350 - _2453;
                                    float _2513;
                                    if (abs(_2504) > 9.9999999600419720025001879548654e-13)
                                    {
                                        _2513 = (_2365 - _2349.y) / _2504;
                                    }
                                    else
                                    {
                                        _2513 = 0.0;
                                    }
                                    float _2514 = _2349.y;
                                    float _2517 = _2514 + ((_2454 - _2453) * _2513);
                                    float _2520 = _2514 + ((_2351 - _2453) * _2513);
                                    float _2521 = precise::min(_2517, _2520);
                                    float _2522 = precise::max(_2517, _2520);
                                    float _2523 = _2522 - _2521;
                                    float _2524 = fast::clamp(_2521, -0.5, 0.5);
                                    float _2525 = fast::clamp(_2522, -0.5, 0.5);
                                    float _2547;
                                    if (_2523 > 9.9999999747524270787835121154785e-07)
                                    {
                                        _2547 = (((0.5 * (_2525 - _2524)) * (_2525 + _2524)) + (0.5 * (precise::max(_2522 - precise::max(_2521, 0.5), 0.0) - precise::max(precise::min(_2522, -0.5) - _2521, 0.0)))) / _2523;
                                    }
                                    else
                                    {
                                        _2547 = fast::clamp(0.5 * (_2521 + _2522), -0.5, 0.5);
                                    }
                                    _2322 = _2321 + (_2320 * fast::clamp(abs(((((_2353 - _2351) * (_2398 + 0.5)) + ((_2403 - _2353) * (_2448 + 0.5))) + ((_2454 - _2403) * (_2499 + 0.5))) + ((_2351 - _2454) * (_2547 + 0.5))), 0.0, 1.0));
                                    _2319 = float2(_2197, 0.0);
                                    _2316 = float2(0.0, _2188.y);
                                }
                                _2557 = fast::clamp(_2321, 0.0, 1.0);
                            }
                            else
                            {
                                float _2165;
                                if (_1744 == 2u)
                                {
                                    float2 _2062 = in.in_var_COLOR2.zw - in.in_var_COLOR2.xy;
                                    float _2064 = dot(_2062, _2062);
                                    float _2066 = fast::clamp(dot(_1748, _2062) / _2064, 0.0, 1.0);
                                    float2 _2068 = (_2062 * _2066) - _1748;
                                    float _2069 = length(_2068);
                                    float _2070 = dot(_2068, _2068);
                                    bool _2076;
                                    if (!(_2066 <= 0.0))
                                    {
                                        _2076 = _2066 >= 1.0;
                                    }
                                    else
                                    {
                                        _2076 = true;
                                    }
                                    bool _2080;
                                    if (_2076)
                                    {
                                        _2080 = _2070 > 9.9999999600419720025001879548654e-13;
                                    }
                                    else
                                    {
                                        _2080 = false;
                                    }
                                    float2 _2088;
                                    if (_2080)
                                    {
                                        _2088 = _2068;
                                    }
                                    else
                                    {
                                        _2088 = float2(-_2062.y, _2062.x);
                                    }
                                    float _2089 = _2080 ? _2070 : _2064;
                                    float2 _2096;
                                    if (_2089 > 1.0000000195414813782625560981111e-24)
                                    {
                                        _2096 = _2088 * rsqrt(_2089);
                                    }
                                    else
                                    {
                                        _2096 = float2(1.0, 0.0);
                                    }
                                    float _2099 = 0.5 * abs(dot(_2096, _1739));
                                    float _2102 = 0.5 * abs(dot(_2096, _1740));
                                    float _2104 = precise::max(precise::max(_2099, _2102), 1.0000000116860974230803549289703e-07);
                                    float _2105 = precise::min(_2099, _2102);
                                    float _2106 = in.in_var_COLOR1.z - _2069;
                                    float _2107 = 2.0 * _2104;
                                    float _2112 = precise::max((_2106 + _2104) + _2105, 0.0);
                                    float _2113 = _2104 + _2105;
                                    float _2115 = precise::max(_2113 - _2106, 0.0);
                                    float _2120 = 1.0 / ((8.0 * _2104) * precise::max(_2105, 9.9999999747524270787835121154785e-07 * _2104));
                                    float _2121 = _2105 - _2104;
                                    float _2128;
                                    if (_2106 < _2121)
                                    {
                                        _2128 = (_2112 * _2112) * _2120;
                                    }
                                    else
                                    {
                                        _2128 = 0.5 + (_2106 / _2107);
                                    }
                                    float _2129 = _2104 - _2105;
                                    float _2137;
                                    if (_2106 > _2129)
                                    {
                                        _2137 = 1.0 - ((_2115 * _2115) * _2120);
                                    }
                                    else
                                    {
                                        _2137 = _2128;
                                    }
                                    float _2140 = (-in.in_var_COLOR1.z) - _2069;
                                    float _2145 = precise::max((_2140 + _2104) + _2105, 0.0);
                                    float _2147 = precise::max(_2113 - _2140, 0.0);
                                    float _2154;
                                    if (_2140 < _2121)
                                    {
                                        _2154 = (_2145 * _2145) * _2120;
                                    }
                                    else
                                    {
                                        _2154 = 0.5 + (_2140 / _2107);
                                    }
                                    float _2162;
                                    if (_2140 > _2129)
                                    {
                                        _2162 = 1.0 - ((_2147 * _2147) * _2120);
                                    }
                                    else
                                    {
                                        _2162 = _2154;
                                    }
                                    _2165 = fast::clamp(_2137, 0.0, 1.0) - fast::clamp(_2162, 0.0, 1.0);
                                }
                                else
                                {
                                    float2 _1762 = abs(_1748);
                                    float2 _1818;
                                    float2 _1819;
                                    bool _1820;
                                    if (_1744 >= 7u)
                                    {
                                        bool _1767 = _1748.x < 0.0;
                                        float2 _1781;
                                        if (_1767)
                                        {
                                            _1781 = float2(in.in_var_COLOR3.x, in.in_var_COLOR5.x);
                                        }
                                        else
                                        {
                                            _1781 = float2(in.in_var_COLOR3.y, in.in_var_COLOR5.y);
                                        }
                                        float2 _1795;
                                        if (_1767)
                                        {
                                            _1795 = float2(in.in_var_COLOR3.w, in.in_var_COLOR5.w);
                                        }
                                        else
                                        {
                                            _1795 = float2(in.in_var_COLOR3.z, in.in_var_COLOR5.z);
                                        }
                                        float2 _1807;
                                        if (in.in_var_COLOR4.x > 0.5)
                                        {
                                            _1807 = in.in_var_COLOR3.xy;
                                        }
                                        else
                                        {
                                            _1807 = select(_1795, _1781, bool2(_1748.y < 0.0));
                                        }
                                        float2 _1809 = _1762 - (in.in_var_COLOR2.zw - _1807);
                                        bool _1816;
                                        if (_1809.x > 0.0)
                                        {
                                            _1816 = _1809.y > 0.0;
                                        }
                                        else
                                        {
                                            _1816 = false;
                                        }
                                        _1818 = _1809;
                                        _1819 = _1807;
                                        _1820 = !_1816;
                                    }
                                    else
                                    {
                                        _1818 = _1762;
                                        _1819 = in.in_var_COLOR2.zw;
                                        _1820 = false;
                                    }
                                    float _1947;
                                    float2 _1948;
                                    if (_1820)
                                    {
                                        float2 _1940 = _1762 - in.in_var_COLOR2.zw;
                                        float _1941 = _1940.x;
                                        float _1942 = _1940.y;
                                        _1947 = precise::max(_1941, _1942);
                                        _1948 = select(float2(0.0, 1.0), float2(1.0, 0.0), bool2(_1941 > _1942));
                                    }
                                    else
                                    {
                                        float _1831 = precise::atan2(_1819.x * _1818.y, (_1819.y * _1818.x) + 1.0000000031710768509710513471353e-30);
                                        float _1832 = cos(_1831);
                                        float _1833 = sin(_1831);
                                        float2 _1835 = _1819 * float2(_1832, _1833);
                                        float2 _1838 = _1819 * float2(-_1833, _1832);
                                        float2 _1839 = _1818 - _1835;
                                        float _1840 = dot(_1838, _1838);
                                        float _1847 = _1831 + (dot(_1839, _1838) / precise::max(dot(_1839, _1835) + _1840, 9.9999999747524270787835121154785e-07 * _1840));
                                        float _1848 = cos(_1847);
                                        float _1849 = sin(_1847);
                                        float2 _1851 = _1819 * float2(_1848, _1849);
                                        float2 _1854 = _1819 * float2(-_1849, _1848);
                                        float2 _1855 = _1818 - _1851;
                                        float _1856 = dot(_1854, _1854);
                                        float _1863 = _1847 + (dot(_1855, _1854) / precise::max(dot(_1855, _1851) + _1856, 9.9999999747524270787835121154785e-07 * _1856));
                                        float _1864 = cos(_1863);
                                        float _1865 = sin(_1863);
                                        float2 _1867 = _1819 * float2(_1864, _1865);
                                        float2 _1870 = _1819 * float2(-_1865, _1864);
                                        float2 _1871 = _1818 - _1867;
                                        float _1872 = dot(_1870, _1870);
                                        float _1879 = _1863 + (dot(_1871, _1870) / precise::max(dot(_1871, _1867) + _1872, 9.9999999747524270787835121154785e-07 * _1872));
                                        float _1880 = cos(_1879);
                                        float _1881 = sin(_1879);
                                        float2 _1883 = _1819 * float2(_1880, _1881);
                                        float2 _1886 = _1819 * float2(-_1881, _1880);
                                        float2 _1887 = _1818 - _1883;
                                        float _1888 = dot(_1886, _1886);
                                        float _1895 = _1879 + (dot(_1887, _1886) / precise::max(dot(_1887, _1883) + _1888, 9.9999999747524270787835121154785e-07 * _1888));
                                        float _1896 = cos(_1895);
                                        float _1897 = sin(_1895);
                                        float2 _1899 = _1819 * float2(_1896, _1897);
                                        float2 _1902 = _1819 * float2(-_1897, _1896);
                                        float2 _1903 = _1818 - _1899;
                                        float _1904 = dot(_1902, _1902);
                                        float _1911 = _1895 + (dot(_1903, _1902) / precise::max(dot(_1903, _1899) + _1904, 9.9999999747524270787835121154785e-07 * _1904));
                                        float2 _1914 = float2(cos(_1911), sin(_1911));
                                        float2 _1915 = _1818 / _1819;
                                        float _1928;
                                        if (dot(_1915, _1915) > 1.0)
                                        {
                                            _1928 = length(_1818 - (_1819 * _1914));
                                        }
                                        else
                                        {
                                            _1928 = -length(_1818 - (_1819 * _1914));
                                        }
                                        _1947 = _1928;
                                        _1948 = fast::normalize(_1819.yx * _1914) * float2((_1748.x < 0.0) ? (-1.0) : 1.0, (_1748.y < 0.0) ? (-1.0) : 1.0);
                                    }
                                    float _1951 = 0.5 * abs(dot(_1948, _1739));
                                    float _1954 = 0.5 * abs(dot(_1948, _1740));
                                    float _1956 = precise::max(precise::max(_1951, _1954), 1.0000000116860974230803549289703e-07);
                                    float _1957 = precise::min(_1951, _1954);
                                    bool _1963;
                                    if (!(_1744 == 5u))
                                    {
                                        _1963 = _1744 == 7u;
                                    }
                                    else
                                    {
                                        _1963 = true;
                                    }
                                    float _2060;
                                    if (_1963)
                                    {
                                        float _2027 = -_1947;
                                        float _2033 = precise::max((_2027 + _1956) + _1957, 0.0);
                                        float _2036 = precise::max((_1956 + _1957) - _2027, 0.0);
                                        float _2041 = 1.0 / ((8.0 * _1956) * precise::max(_1957, 9.9999999747524270787835121154785e-07 * _1956));
                                        float _2049;
                                        if (_2027 < (_1957 - _1956))
                                        {
                                            _2049 = (_2033 * _2033) * _2041;
                                        }
                                        else
                                        {
                                            _2049 = 0.5 + (_2027 / (2.0 * _1956));
                                        }
                                        float _2058;
                                        if (_2027 > (_1956 - _1957))
                                        {
                                            _2058 = 1.0 - ((_2036 * _2036) * _2041);
                                        }
                                        else
                                        {
                                            _2058 = _2049;
                                        }
                                        _2060 = fast::clamp(_2058, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        float _1967 = abs(_1947);
                                        float _1968 = in.in_var_COLOR1.z - _1967;
                                        float _1969 = 2.0 * _1956;
                                        float _1974 = precise::max((_1968 + _1956) + _1957, 0.0);
                                        float _1975 = _1956 + _1957;
                                        float _1977 = precise::max(_1975 - _1968, 0.0);
                                        float _1982 = 1.0 / ((8.0 * _1956) * precise::max(_1957, 9.9999999747524270787835121154785e-07 * _1956));
                                        float _1983 = _1957 - _1956;
                                        float _1990;
                                        if (_1968 < _1983)
                                        {
                                            _1990 = (_1974 * _1974) * _1982;
                                        }
                                        else
                                        {
                                            _1990 = 0.5 + (_1968 / _1969);
                                        }
                                        float _1991 = _1956 - _1957;
                                        float _1999;
                                        if (_1968 > _1991)
                                        {
                                            _1999 = 1.0 - ((_1977 * _1977) * _1982);
                                        }
                                        else
                                        {
                                            _1999 = _1990;
                                        }
                                        float _2002 = (-in.in_var_COLOR1.z) - _1967;
                                        float _2007 = precise::max((_2002 + _1956) + _1957, 0.0);
                                        float _2009 = precise::max(_1975 - _2002, 0.0);
                                        float _2016;
                                        if (_2002 < _1983)
                                        {
                                            _2016 = (_2007 * _2007) * _1982;
                                        }
                                        else
                                        {
                                            _2016 = 0.5 + (_2002 / _1969);
                                        }
                                        float _2024;
                                        if (_2002 > _1991)
                                        {
                                            _2024 = 1.0 - ((_2009 * _2009) * _1982);
                                        }
                                        else
                                        {
                                            _2024 = _2016;
                                        }
                                        _2060 = fast::clamp(_1999, 0.0, 1.0) - fast::clamp(_2024, 0.0, 1.0);
                                    }
                                    _2165 = _2060;
                                }
                                _2557 = _2165;
                            }
                            _2558 = _2557;
                        }
                        else
                        {
                            float _1738;
                            if (_227 == 2u)
                            {
                                uint _847 = uint(in.in_var_COLOR1.z);
                                uint _850 = uint(in.in_var_COLOR1.w);
                                float2 _854 = (in.in_var_TEXCOORD1 * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                                float2 _855 = dfdx(_854);
                                float2 _856 = dfdy(_854);
                                float2 _859 = abs(_855) + abs(_856);
                                float _860 = _859.x;
                                float _863 = precise::max(precise::max(_860, _859.y), 9.9999999747524270787835121154785e-07);
                                uint _880 = uint(in.in_var_COLOR3.w) + uint(fast::clamp(floor((_854.y - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, in.in_var_COLOR3.z - 1.0));
                                uint4 _888 = IndexTexture.read(uint2(int3(int(_880 & 4095u), int(_880 >> 12u), 0).xy), 0);
                                uint _889 = _888.x;
                                uint _891 = min(_888.y, 4096u);
                                float _896 = (_854.x + (0.5 * _860)) + (1.5 * _863);
                                float _898 = (in.in_var_COLOR1.y + _863) + 6.103515625e-05;
                                float _899 = _898 * _898;
                                float _900 = _855.x;
                                float _901 = _856.y;
                                float _903 = _855.y;
                                float _904 = _856.x;
                                float _906 = (_900 * _901) - (_903 * _904);
                                float _913;
                                if (abs(_906) > 1.0000000031710768509710513471353e-30)
                                {
                                    _913 = 1.0 / _906;
                                }
                                else
                                {
                                    _913 = 0.0;
                                }
                                float2 _916 = float2(_901, -_903) * _913;
                                float2 _919 = float2(-_904, _900) * _913;
                                float4 _921;
                                uint3 _924;
                                float _926;
                                float4 _928;
                                float4 _930;
                                float4 _932;
                                float4 _934;
                                float4 _936;
                                float4 _938;
                                float4 _940;
                                _921 = float4(0.0);
                                _924 = uint3(0u);
                                _926 = 0.0;
                                _928 = float4(-1.0);
                                _930 = float4(0.0);
                                _932 = float4(0.0);
                                _934 = float4(0.0);
                                _936 = float4(0.0);
                                _938 = float4(0.0);
                                _940 = float4(0.0);
                                spvUnsafeArray<float2, 10> _216;
                                float4 _922;
                                uint3 _925;
                                float _927;
                                float4 _929;
                                float4 _931;
                                float4 _933;
                                float4 _935;
                                float4 _937;
                                float4 _939;
                                float4 _941;
                                for (uint _942 = 0u; _942 < _891; _921 = _922, _924 = _925, _926 = _927, _928 = _929, _930 = _931, _932 = _933, _934 = _935, _936 = _937, _938 = _939, _940 = _941, _942++)
                                {
                                    uint _1105;
                                    float4 _1106;
                                    float4 _1107;
                                    if ((_942 & 3u) == 0u)
                                    {
                                        uint _955 = (_850 + _889) + _942;
                                        uint _957 = min((_891 - _942), 4u);
                                        uint _959 = (_955 + _957) - 1u;
                                        uint4 _968 = IndexTexture.read(uint2(int3(int((_955 >> 2u) & 4095u), int(_955 >> 14u), 0).xy), 0);
                                        uint4 _977 = IndexTexture.read(uint2(int3(int((_959 >> 2u) & 4095u), int(_959 >> 14u), 0).xy), 0);
                                        uint _978 = _955 & 3u;
                                        uint4 _1008;
                                        if (_978 == 0u)
                                        {
                                            _1008 = _968;
                                        }
                                        else
                                        {
                                            uint4 _1007;
                                            if (_978 == 1u)
                                            {
                                                _1007 = uint4(_968.yzw, _977.x);
                                            }
                                            else
                                            {
                                                uint4 _1001;
                                                if (_978 == 2u)
                                                {
                                                    _1001 = uint4(_968.zw, _977.xy);
                                                }
                                                else
                                                {
                                                    _1001 = uint4(_968.w, _977.xyz);
                                                }
                                                _1007 = _1001;
                                            }
                                            _1008 = _1007;
                                        }
                                        uint _1015;
                                        if (_957 > 1u)
                                        {
                                            _1015 = _1008.y;
                                        }
                                        else
                                        {
                                            _1015 = _1008.x;
                                        }
                                        uint _1021;
                                        if (_957 > 2u)
                                        {
                                            _1021 = _1008.z;
                                        }
                                        else
                                        {
                                            _1021 = _1008.x;
                                        }
                                        uint _1027;
                                        if (_957 > 3u)
                                        {
                                            _1027 = _1008.w;
                                        }
                                        else
                                        {
                                            _1027 = _1008.x;
                                        }
                                        uint4 _1028 = uint4(_1008.x, _1015, _1021, _1027);
                                        uint4 _1031 = uint4(_847) + (_1028 & uint4(16383u));
                                        uint _1032 = _1031.x;
                                        uint _1041 = _1032 + 1u;
                                        uint _1051 = _1031.y;
                                        uint _1060 = _1051 + 1u;
                                        uint _1069 = _1031.z;
                                        uint _1078 = _1069 + 1u;
                                        uint _1087 = _1031.w;
                                        uint _1096 = _1087 + 1u;
                                        _925 = _1028.yzw;
                                        _931 = Texture0.read(uint2(int3(int(_1096 & 4095u), int(_1096 >> 12u), 0).xy), 0);
                                        _933 = Texture0.read(uint2(int3(int(_1087 & 4095u), int(_1087 >> 12u), 0).xy), 0);
                                        _935 = Texture0.read(uint2(int3(int(_1078 & 4095u), int(_1078 >> 12u), 0).xy), 0);
                                        _937 = Texture0.read(uint2(int3(int(_1069 & 4095u), int(_1069 >> 12u), 0).xy), 0);
                                        _939 = Texture0.read(uint2(int3(int(_1060 & 4095u), int(_1060 >> 12u), 0).xy), 0);
                                        _941 = Texture0.read(uint2(int3(int(_1051 & 4095u), int(_1051 >> 12u), 0).xy), 0);
                                        _1105 = _1008.x;
                                        _1106 = Texture0.read(uint2(int3(int(_1032 & 4095u), int(_1032 >> 12u), 0).xy), 0);
                                        _1107 = Texture0.read(uint2(int3(int(_1041 & 4095u), int(_1041 >> 12u), 0).xy), 0);
                                    }
                                    else
                                    {
                                        _925 = _924.yzx;
                                        _931 = _930;
                                        _933 = _932;
                                        _935 = _930;
                                        _937 = _932;
                                        _939 = _934;
                                        _941 = _936;
                                        _1105 = _924.x;
                                        _1106 = _940;
                                        _1107 = _938;
                                    }
                                    uint _1109 = _847 + (_1105 & 16383u);
                                    float _1667;
                                    float _1668;
                                    if ((_1105 >> 14u) == 0u)
                                    {
                                        if ((precise::min(_1106.x, _1107.x) - in.in_var_COLOR1.y) >= _896)
                                        {
                                            break;
                                        }
                                        float2 _1287 = precise::max(precise::max(precise::min(precise::min(_1106.xy, _1106.zw), _1107.xy) - _854, _854 - precise::max(precise::max(_1106.xy, _1106.zw), _1107.xy)), float2(0.0));
                                        if (dot(_1287, _1287) >= _899)
                                        {
                                            _922 = _921;
                                            _927 = _926;
                                            _929 = _928;
                                            continue;
                                        }
                                        float2 _1520;
                                        float _1521;
                                        do
                                        {
                                            float2 _1294 = _1106.zw - _1106.xy;
                                            float2 _1297 = (_1106.xy - (_1106.zw * 2.0)) + _1107.xy;
                                            float2 _1298 = _1106.xy - _854;
                                            float _1299 = dot(_1297, _1297);
                                            float _1300 = dot(_1294, _1294);
                                            if (_1299 <= (9.999999717180685365747194737196e-10 * _1300))
                                            {
                                                float2 _1305 = _1107.xy - _1106.xy;
                                                float _1308 = dot(_1305, _1305);
                                                float _1311 = fast::clamp(dot(_854 - _1106.xy, _1305) / precise::max(_1308, 1.0000000031710768509710513471353e-30), 0.0, 1.0);
                                                float2 _1313 = _1298 + (_1305 * _1311);
                                                float _1314 = dot(_1313, _1313);
                                                bool _1320;
                                                if (!(_1311 <= 0.0))
                                                {
                                                    _1320 = _1311 >= 1.0;
                                                }
                                                else
                                                {
                                                    _1320 = true;
                                                }
                                                bool _1324;
                                                if (_1320)
                                                {
                                                    _1324 = _1314 > 9.9999999600419720025001879548654e-13;
                                                }
                                                else
                                                {
                                                    _1324 = false;
                                                }
                                                float2 _1332;
                                                if (_1324)
                                                {
                                                    _1332 = _1313;
                                                }
                                                else
                                                {
                                                    _1332 = float2(-_1305.y, _1305.x);
                                                }
                                                float _1333 = _1324 ? _1314 : _1308;
                                                float2 _1340;
                                                if (_1333 > 1.0000000195414813782625560981111e-24)
                                                {
                                                    _1340 = _1332 * rsqrt(_1333);
                                                }
                                                else
                                                {
                                                    _1340 = float2(1.0, 0.0);
                                                }
                                                _1520 = _1340;
                                                _1521 = length(_1313);
                                                break;
                                            }
                                            float _1342 = 1.0 / _1299;
                                            float _1345 = (3.0 * dot(_1294, _1297)) * _1342;
                                            float _1349 = ((2.0 * _1300) + dot(_1298, _1297)) * _1342;
                                            float _1352 = _1345 * (-0.3333333432674407958984375);
                                            float _1355 = _1349 - ((_1345 * _1345) * 0.3333333432674407958984375);
                                            float _1362 = ((_1345 * (((2.0 * _1345) * _1345) - (9.0 * _1349))) * 0.037037037312984466552734375) + (dot(_1298, _1294) * _1342);
                                            float _1367 = (_1362 * _1362) + (((_1355 * _1355) * _1355) * 0.1481481492519378662109375);
                                            float _1427;
                                            float _1428;
                                            if (_1367 >= 0.0)
                                            {
                                                float _1404 = sqrt(_1367);
                                                float _1410;
                                                if (_1362 >= 0.0)
                                                {
                                                    _1410 = _1404;
                                                }
                                                else
                                                {
                                                    _1410 = -_1404;
                                                }
                                                float _1412 = (-0.5) * (_1362 + _1410);
                                                float _1417 = ((_1412 < 0.0) ? (-1.0) : 1.0) * powr(abs(_1412), 0.3333333432674407958984375);
                                                float _1426;
                                                if (_1417 == 0.0)
                                                {
                                                    _1426 = _1352;
                                                }
                                                else
                                                {
                                                    _1426 = (_1417 - (_1355 / (3.0 * _1417))) + _1352;
                                                }
                                                _1427 = _1426;
                                                _1428 = _1426;
                                            }
                                            else
                                            {
                                                float _1373 = sqrt(_1355 * (-0.3333333432674407958984375));
                                                float _1378 = fast::clamp(((-0.5) * _1362) / ((_1373 * _1373) * _1373), -1.0, 1.0);
                                                float _1380 = sqrt(1.0 + _1378);
                                                float _1382 = sqrt(1.0 - _1378);
                                                _1427 = ((-_1373) * (((((((((-0.004137463867664337158203125) * _1382) + 0.02655626647174358367919921875) * _1382) - 0.10604290664196014404296875) * _1382) + 0.815664112567901611328125) * _1382) + 1.0)) + _1352;
                                                _1428 = (_1373 * (((((((((-0.004137463867664337158203125) * _1380) + 0.02655626647174358367919921875) * _1380) - 0.10604290664196014404296875) * _1380) + 0.815664112567901611328125) * _1380) + 1.0)) + _1352;
                                            }
                                            float _1429 = fast::clamp(_1428, 0.0, 1.0);
                                            float _1430 = fast::clamp(_1427, 0.0, 1.0);
                                            float2 _1432 = _1294 * 2.0;
                                            float2 _1435 = (((_1297 * _1429) + _1432) * _1429) + _1298;
                                            float2 _1439 = (((_1297 * _1430) + _1432) * _1430) + _1298;
                                            float _1440 = dot(_1435, _1435);
                                            float _1441 = dot(_1439, _1439);
                                            float _1444 = (_1441 < _1440) ? _1427 : _1428;
                                            float2 _1445 = _1297 * _1444;
                                            float2 _1448 = ((_1445 + _1432) * _1444) + _1298;
                                            float2 _1449 = _1445 + _1294;
                                            float _1454 = (2.0 * dot(_1449, _1449)) + dot(_1448, _1297);
                                            float _1462;
                                            if (_1454 > 0.0)
                                            {
                                                _1462 = fast::clamp((-dot(_1448, _1449)) / _1454, -0.25, 0.25);
                                            }
                                            else
                                            {
                                                _1462 = 0.0;
                                            }
                                            float _1464 = fast::clamp(_1444 + _1462, 0.0, 1.0);
                                            float2 _1465 = _1297 * _1464;
                                            float2 _1468 = ((_1465 + _1432) * _1464) + _1298;
                                            float2 _1469 = _1465 + _1294;
                                            float _1474 = (2.0 * dot(_1469, _1469)) + dot(_1468, _1297);
                                            float _1482;
                                            if (_1474 > 0.0)
                                            {
                                                _1482 = fast::clamp((-dot(_1468, _1469)) / _1474, -0.25, 0.25);
                                            }
                                            else
                                            {
                                                _1482 = 0.0;
                                            }
                                            float _1484 = fast::clamp(_1464 + _1482, 0.0, 1.0);
                                            float2 _1485 = _1297 * _1484;
                                            float2 _1488 = ((_1485 + _1432) * _1484) + _1298;
                                            float _1489 = dot(_1488, _1488);
                                            float2 _1491 = _1485 + _1294;
                                            bool _1498;
                                            if (!(_1484 <= 0.0))
                                            {
                                                _1498 = _1484 >= 1.0;
                                            }
                                            else
                                            {
                                                _1498 = true;
                                            }
                                            bool _1502;
                                            if (_1498)
                                            {
                                                _1502 = _1489 > 9.9999999600419720025001879548654e-13;
                                            }
                                            else
                                            {
                                                _1502 = false;
                                            }
                                            float2 _1510;
                                            if (_1502)
                                            {
                                                _1510 = _1488;
                                            }
                                            else
                                            {
                                                _1510 = float2(-_1491.y, _1491.x);
                                            }
                                            float _1511 = _1502 ? _1489 : dot(_1491, _1491);
                                            float2 _1518;
                                            if (_1511 > 1.0000000195414813782625560981111e-24)
                                            {
                                                _1518 = _1510 * rsqrt(_1511);
                                            }
                                            else
                                            {
                                                _1518 = float2(1.0, 0.0);
                                            }
                                            _1520 = _1518;
                                            _1521 = sqrt(precise::min(precise::min(_1440, _1441), _1489));
                                            break;
                                        } while(false);
                                        float _1524 = 0.5 * abs(dot(_1520, _855));
                                        float _1527 = 0.5 * abs(dot(_1520, _856));
                                        float _1529 = precise::max(precise::max(_1524, _1527), 1.0000000116860974230803549289703e-07);
                                        float _1530 = precise::min(_1524, _1527);
                                        float _1531 = in.in_var_COLOR1.y - _1521;
                                        float _1532 = 2.0 * _1529;
                                        float _1537 = precise::max((_1531 + _1529) + _1530, 0.0);
                                        float _1538 = _1529 + _1530;
                                        float _1540 = precise::max(_1538 - _1531, 0.0);
                                        float _1545 = 1.0 / ((8.0 * _1529) * precise::max(_1530, 9.9999999747524270787835121154785e-07 * _1529));
                                        float _1546 = _1530 - _1529;
                                        float _1553;
                                        if (_1531 < _1546)
                                        {
                                            _1553 = (_1537 * _1537) * _1545;
                                        }
                                        else
                                        {
                                            _1553 = 0.5 + (_1531 / _1532);
                                        }
                                        float _1554 = _1529 - _1530;
                                        float _1562;
                                        if (_1531 > _1554)
                                        {
                                            _1562 = 1.0 - ((_1540 * _1540) * _1545);
                                        }
                                        else
                                        {
                                            _1562 = _1553;
                                        }
                                        float _1565 = (-in.in_var_COLOR1.y) - _1521;
                                        float _1570 = precise::max((_1565 + _1529) + _1530, 0.0);
                                        float _1572 = precise::max(_1538 - _1565, 0.0);
                                        float _1579;
                                        if (_1565 < _1546)
                                        {
                                            _1579 = (_1570 * _1570) * _1545;
                                        }
                                        else
                                        {
                                            _1579 = 0.5 + (_1565 / _1532);
                                        }
                                        float _1587;
                                        if (_1565 > _1554)
                                        {
                                            _1587 = 1.0 - ((_1572 * _1572) * _1545);
                                        }
                                        else
                                        {
                                            _1587 = _1579;
                                        }
                                        float _1589 = fast::clamp(_1562, 0.0, 1.0) - fast::clamp(_1587, 0.0, 1.0);
                                        uint _1592 = uint(_1107.z + 0.5);
                                        float _1594;
                                        float2 _1597;
                                        _1594 = -1000000015047466219876688855040.0;
                                        _1597 = float2(1.0, 0.0);
                                        for (uint _1599 = 0u; _1599 < _1592; )
                                        {
                                            uint _1604 = (_1109 + 2u) + _1599;
                                            float4 _1612 = Texture0.read(uint2(int3(int(_1604 & 4095u), int(_1604 >> 12u), 0).xy), 0);
                                            float2 _1613 = _1612.xy;
                                            float _1616 = dot(_854, _1613) + _1612.z;
                                            bool _1617 = _1616 > _1594;
                                            _1594 = precise::max(_1594, _1616);
                                            _1597 = select(_1597, _1613, bool2(_1617));
                                            _1599++;
                                            continue;
                                        }
                                        float _1665;
                                        if (_1592 > 0u)
                                        {
                                            float _1624 = 0.5 * abs(dot(_1597, _855));
                                            float _1627 = 0.5 * abs(dot(_1597, _856));
                                            float _1629 = precise::max(precise::max(_1624, _1627), 1.0000000116860974230803549289703e-07);
                                            float _1630 = precise::min(_1624, _1627);
                                            float _1631 = -_1594;
                                            float _1637 = precise::max((_1631 + _1629) + _1630, 0.0);
                                            float _1640 = precise::max((_1629 + _1630) - _1631, 0.0);
                                            float _1645 = 1.0 / ((8.0 * _1629) * precise::max(_1630, 9.9999999747524270787835121154785e-07 * _1629));
                                            float _1653;
                                            if (_1631 < (_1630 - _1629))
                                            {
                                                _1653 = (_1637 * _1637) * _1645;
                                            }
                                            else
                                            {
                                                _1653 = 0.5 + (_1631 / (2.0 * _1629));
                                            }
                                            float _1662;
                                            if (_1631 > (_1629 - _1630))
                                            {
                                                _1662 = 1.0 - ((_1640 * _1640) * _1645);
                                            }
                                            else
                                            {
                                                _1662 = _1653;
                                            }
                                            _1665 = _1589 * fast::clamp(_1662, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _1665 = _1589;
                                        }
                                        _1667 = _1107.w;
                                        _1668 = _1665;
                                    }
                                    else
                                    {
                                        if (_1106.x >= _896)
                                        {
                                            break;
                                        }
                                        float2 _1120 = _1107.xy - _854;
                                        float _1122 = _916.x;
                                        float _1123 = _1120.x;
                                        float _1125 = _919.x;
                                        float _1126 = _1120.y;
                                        float _1128 = (_1122 * _1123) + (_1125 * _1126);
                                        float _1129 = abs(_1122);
                                        float _1130 = abs(_1125);
                                        float _1132 = (_1129 + _1130) * _1106.w;
                                        float _1140 = 9.9999997473787516355514526367188e-06 * ((_1129 * (abs(_1123) + _1106.w)) + (_1130 * (abs(_1126) + _1106.w)));
                                        bool _1150;
                                        if (!(((_1128 + _1132) + _1140) <= (-0.5)))
                                        {
                                            _1150 = ((_1128 - _1132) - _1140) >= 0.5;
                                        }
                                        else
                                        {
                                            _1150 = true;
                                        }
                                        if (_1150)
                                        {
                                            _922 = _921;
                                            _927 = _926;
                                            _929 = _928;
                                            continue;
                                        }
                                        uint _1156 = min(uint(_1106.y + 0.5), 9u);
                                        uint _1158 = (_1156 + 1u) >> 1u;
                                        _216[0] = _1107.xy;
                                        _216[1] = _1107.zw;
                                        for (uint _1163 = 1u; _1163 < _1158; )
                                        {
                                            uint _1169 = (_1109 + 1u) + _1163;
                                            float4 _1177 = Texture0.read(uint2(int3(int(_1169 & 4095u), int(_1169 >> 12u), 0).xy), 0);
                                            uint _1179 = 2u * _1163;
                                            _216[_1179] = _1177.xy;
                                            _216[_1179 + 1u] = _1177.zw;
                                            _1163++;
                                            continue;
                                        }
                                        float2 _1185 = _216[0] - _854;
                                        float2 _1190 = (_916 * _1185.x) + (_919 * _1185.y);
                                        float2 _1192;
                                        float _1195;
                                        _1192 = _1190;
                                        _1195 = 0.0;
                                        float _1196;
                                        float2 _1193;
                                        for (uint _1197 = 1u; _1197 <= _1156; _1192 = _1193, _1195 = _1196, _1197++)
                                        {
                                            bool _1202 = _1197 == _1156;
                                            float2 _1206 = _216[_1202 ? 0u : _1197] - _854;
                                            if (_1202)
                                            {
                                                _1193 = _1190;
                                            }
                                            else
                                            {
                                                _1193 = (_916 * _1206.x) + (_919 * _1206.y);
                                            }
                                            float _1216 = fast::clamp(_1192.x, -0.5, 0.5);
                                            float _1218 = fast::clamp(_1193.x, -0.5, 0.5);
                                            float _1219 = _1193.x - _1192.x;
                                            float _1229;
                                            if (abs(_1219) > 9.9999999600419720025001879548654e-13)
                                            {
                                                _1229 = (_1193.y - _1192.y) / _1219;
                                            }
                                            else
                                            {
                                                _1229 = 0.0;
                                            }
                                            float _1233 = _1192.y + ((_1216 - _1192.x) * _1229);
                                            float _1236 = _1192.y + ((_1218 - _1192.x) * _1229);
                                            float _1237 = precise::min(_1233, _1236);
                                            float _1238 = precise::max(_1233, _1236);
                                            float _1239 = _1238 - _1237;
                                            float _1240 = fast::clamp(_1237, -0.5, 0.5);
                                            float _1241 = fast::clamp(_1238, -0.5, 0.5);
                                            float _1263;
                                            if (_1239 > 9.9999999747524270787835121154785e-07)
                                            {
                                                _1263 = (((0.5 * (_1241 - _1240)) * (_1241 + _1240)) + (0.5 * (precise::max(_1238 - precise::max(_1237, 0.5), 0.0) - precise::max(precise::min(_1238, -0.5) - _1237, 0.0)))) / _1239;
                                            }
                                            else
                                            {
                                                _1263 = fast::clamp(0.5 * (_1237 + _1238), -0.5, 0.5);
                                            }
                                            _1196 = _1195 + ((_1218 - _1216) * (_1263 + 0.5));
                                        }
                                        _1667 = _1106.z;
                                        _1668 = fast::clamp(abs(_1195), 0.0, 1.0);
                                    }
                                    float4 _1719;
                                    float _1720;
                                    float4 _1721;
                                    if (_1668 > 0.0)
                                    {
                                        float4 _1674 = float4(_928 == float4(_1667));
                                        float4 _1716;
                                        float _1717;
                                        float4 _1718;
                                        if (any(_1674 != float4(0.0)))
                                        {
                                            _1716 = precise::max(_921, _1674 * _1668);
                                            _1717 = _926;
                                            _1718 = _928;
                                        }
                                        else
                                        {
                                            float _1686 = precise::min(precise::min(_921.x, _921.y), precise::min(_921.z, _921.w));
                                            float4 _1689 = float4(_921 == float4(_1686));
                                            float _1690 = _1689.x;
                                            float _1691 = _1689.y;
                                            float _1692 = 1.0 - _1690;
                                            float _1694 = _1689.z;
                                            float _1696 = 1.0 - _1691;
                                            float4 _1703 = float4(_1690, _1691 * _1692, (_1694 * _1692) * _1696, ((_1689.w * _1692) * _1696) * (1.0 - _1694));
                                            float4 _1707 = float4(1.0) - _1703;
                                            _1716 = (_921 * _1707) + (_1703 * _1668);
                                            _1717 = _926 + (_1686 * (1.0 - _926));
                                            _1718 = (_928 * _1707) + (_1703 * _1667);
                                        }
                                        _1719 = _1716;
                                        _1720 = _1717;
                                        _1721 = _1718;
                                    }
                                    else
                                    {
                                        _1719 = _921;
                                        _1720 = _926;
                                        _1721 = _928;
                                    }
                                    _922 = _1719;
                                    _927 = _1720;
                                    _929 = _1721;
                                }
                                float _1725 = _926 + (_921.x * (1.0 - _926));
                                float _1729 = _1725 + (_921.y * (1.0 - _1725));
                                float _1733 = _1729 + (_921.z * (1.0 - _1729));
                                _1738 = _1733 + (_921.w * (1.0 - _1733));
                            }
                            else
                            {
                                float2 _259 = (in.in_var_TEXCOORD1 * in.in_var_COLOR2.xy) + in.in_var_COLOR2.zw;
                                float2 _260 = fwidth(_259);
                                float _262 = precise::max(_260.x, 9.9999999747524270787835121154785e-07);
                                float _264 = precise::max(_260.y, 9.9999999747524270787835121154785e-07);
                                uint _267 = uint(in.in_var_COLOR1.z);
                                uint _270 = uint(in.in_var_COLOR1.w);
                                float _273 = _259.x - (0.5 * _262);
                                float _274 = _259.y;
                                float _276 = _274 - (0.5 * _264);
                                float _277 = _273 + _262;
                                float _280 = in.in_var_COLOR3.z - 1.0;
                                float _288 = fast::clamp(floor((_274 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _280);
                                bool _290 = _264 > (0.5 * in.in_var_COLOR3.y);
                                float _298;
                                if (_290)
                                {
                                    _298 = fast::clamp(floor((_276 - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _280);
                                }
                                else
                                {
                                    _298 = _288;
                                }
                                float _307;
                                if (_290)
                                {
                                    _307 = fast::clamp(floor(((_276 + _264) - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), 0.0, _280);
                                }
                                else
                                {
                                    _307 = _288;
                                }
                                uint _308 = uint(_298);
                                float4 _310;
                                float4 _313;
                                float4 _315;
                                float4 _317;
                                float4 _319;
                                float4 _321;
                                float _323;
                                _310 = float4(0.0);
                                _313 = float4(0.0);
                                _315 = float4(0.0);
                                _317 = float4(0.0);
                                _319 = float4(0.0);
                                _321 = float4(0.0);
                                _323 = 0.0;
                                float4 _311;
                                float4 _314;
                                float4 _316;
                                float4 _318;
                                float4 _320;
                                float4 _322;
                                float _324;
                                for (uint _325 = _308; _325 <= uint(_307); _310 = _311, _313 = _314, _315 = _316, _317 = _318, _319 = _320, _321 = _322, _323 = _324, _325++)
                                {
                                    uint _334 = uint(in.in_var_COLOR3.w) + _325;
                                    uint4 _342 = IndexTexture.read(uint2(int3(int(_334 & 4095u), int(_334 >> 12u), 0).xy), 0);
                                    uint _343 = _342.x;
                                    uint _344 = _342.y;
                                    float4 _348;
                                    float4 _350;
                                    float4 _352;
                                    float4 _354;
                                    float4 _356;
                                    float4 _358;
                                    _324 = _323;
                                    _348 = _310;
                                    _350 = _313;
                                    _352 = _315;
                                    _354 = _317;
                                    _356 = _319;
                                    _358 = _321;
                                    float _346;
                                    float4 _349;
                                    float4 _351;
                                    float4 _353;
                                    float4 _355;
                                    float4 _357;
                                    float4 _359;
                                    uint _360 = 0u;
                                    for (;;)
                                    {
                                        if (_360 < _344)
                                        {
                                            float4 _520;
                                            float4 _521;
                                            if ((_360 & 3u) == 0u)
                                            {
                                                uint _371 = (_270 + _343) + _360;
                                                uint _373 = min((_344 - _360), 4u);
                                                uint _375 = (_371 + _373) - 1u;
                                                uint4 _384 = IndexTexture.read(uint2(int3(int((_371 >> 2u) & 4095u), int(_371 >> 14u), 0).xy), 0);
                                                uint4 _393 = IndexTexture.read(uint2(int3(int((_375 >> 2u) & 4095u), int(_375 >> 14u), 0).xy), 0);
                                                uint _394 = _371 & 3u;
                                                uint4 _424;
                                                if (_394 == 0u)
                                                {
                                                    _424 = _384;
                                                }
                                                else
                                                {
                                                    uint4 _423;
                                                    if (_394 == 1u)
                                                    {
                                                        _423 = uint4(_384.yzw, _393.x);
                                                    }
                                                    else
                                                    {
                                                        uint4 _417;
                                                        if (_394 == 2u)
                                                        {
                                                            _417 = uint4(_384.zw, _393.xy);
                                                        }
                                                        else
                                                        {
                                                            _417 = uint4(_384.w, _393.xyz);
                                                        }
                                                        _423 = _417;
                                                    }
                                                    _424 = _423;
                                                }
                                                uint _431;
                                                if (_373 > 1u)
                                                {
                                                    _431 = _424.y;
                                                }
                                                else
                                                {
                                                    _431 = _424.x;
                                                }
                                                uint _437;
                                                if (_373 > 2u)
                                                {
                                                    _437 = _424.z;
                                                }
                                                else
                                                {
                                                    _437 = _424.x;
                                                }
                                                uint _443;
                                                if (_373 > 3u)
                                                {
                                                    _443 = _424.w;
                                                }
                                                else
                                                {
                                                    _443 = _424.x;
                                                }
                                                uint4 _447 = uint4(_267) + (uint4(2u) * uint4(_424.x, _431, _437, _443));
                                                uint _448 = _447.x;
                                                uint _457 = _448 + 1u;
                                                uint _466 = _447.y;
                                                uint _475 = _466 + 1u;
                                                uint _484 = _447.z;
                                                uint _493 = _484 + 1u;
                                                uint _502 = _447.w;
                                                uint _511 = _502 + 1u;
                                                _349 = Texture0.read(uint2(int3(int(_511 & 4095u), int(_511 >> 12u), 0).xy), 0);
                                                _351 = Texture0.read(uint2(int3(int(_502 & 4095u), int(_502 >> 12u), 0).xy), 0);
                                                _353 = Texture0.read(uint2(int3(int(_493 & 4095u), int(_493 >> 12u), 0).xy), 0);
                                                _355 = Texture0.read(uint2(int3(int(_484 & 4095u), int(_484 >> 12u), 0).xy), 0);
                                                _357 = Texture0.read(uint2(int3(int(_475 & 4095u), int(_475 >> 12u), 0).xy), 0);
                                                _359 = Texture0.read(uint2(int3(int(_466 & 4095u), int(_466 >> 12u), 0).xy), 0);
                                                _520 = Texture0.read(uint2(int3(int(_448 & 4095u), int(_448 >> 12u), 0).xy), 0);
                                                _521 = Texture0.read(uint2(int3(int(_457 & 4095u), int(_457 >> 12u), 0).xy), 0);
                                            }
                                            else
                                            {
                                                _349 = _348;
                                                _351 = _350;
                                                _353 = _348;
                                                _355 = _350;
                                                _357 = _352;
                                                _359 = _354;
                                                _520 = _358;
                                                _521 = _356;
                                            }
                                            if (precise::min(_520.x, _521.x) >= _277)
                                            {
                                                _311 = _349;
                                                _314 = _351;
                                                _316 = _353;
                                                _318 = _355;
                                                _320 = _357;
                                                _322 = _359;
                                                break;
                                            }
                                            if (_520.y == _521.y)
                                            {
                                                _346 = _324;
                                                uint _361 = _360 + 1u;
                                                _324 = _346;
                                                _348 = _349;
                                                _350 = _351;
                                                _352 = _353;
                                                _354 = _355;
                                                _356 = _357;
                                                _358 = _359;
                                                _360 = _361;
                                                continue;
                                            }
                                            if (_290)
                                            {
                                                if (uint(fast::clamp(floor((precise::min(_520.y, _521.y) - in.in_var_COLOR3.x) / in.in_var_COLOR3.y), _298, _307)) != _325)
                                                {
                                                    _346 = _324;
                                                    uint _361 = _360 + 1u;
                                                    _324 = _346;
                                                    _348 = _349;
                                                    _350 = _351;
                                                    _352 = _353;
                                                    _354 = _355;
                                                    _356 = _357;
                                                    _358 = _359;
                                                    _360 = _361;
                                                    continue;
                                                }
                                            }
                                            float _822;
                                            do
                                            {
                                                float _548 = _276 + _264;
                                                float _549 = precise::min(_520.y, _521.y);
                                                float _550 = precise::max(_520.y, _521.y);
                                                bool _556;
                                                if (!(_550 <= _276))
                                                {
                                                    _556 = _549 >= _548;
                                                }
                                                else
                                                {
                                                    _556 = true;
                                                }
                                                if (_556)
                                                {
                                                    _822 = 0.0;
                                                    break;
                                                }
                                                float _559 = _521.x - _520.x;
                                                float _560 = _521.y - _520.y;
                                                if (_520.x == _521.x)
                                                {
                                                    _822 = -((!(_520.x < _277)) ? 0.0 : ((float(int(sign(_560))) * precise::min(_262, _277 - _520.x)) * (precise::min(_550, _548) - precise::max(_549, _276))));
                                                    break;
                                                }
                                                float _582 = 2.0 * (_520.w - _520.y);
                                                float _583 = _582 * _582;
                                                float _584 = 4.0 * ((_520.y + _521.y) - (2.0 * _520.w));
                                                float _590 = float(int(sign(_560)));
                                                float _594 = _582 + (_590 * sqrt(precise::max(_583 - (_584 * (_520.y - _276)), 0.0)));
                                                float _602;
                                                if (_594 != 0.0)
                                                {
                                                    _602 = (2.0 * (_276 - _520.y)) / _594;
                                                }
                                                else
                                                {
                                                    _602 = 0.0;
                                                }
                                                float _609 = _582 + (_590 * sqrt(precise::max(_583 - (_584 * (_520.y - _548)), 0.0)));
                                                float _617;
                                                if (_609 != 0.0)
                                                {
                                                    _617 = (2.0 * (_548 - _520.y)) / _609;
                                                }
                                                else
                                                {
                                                    _617 = 0.0;
                                                }
                                                bool _618 = _560 > 0.0;
                                                float _619 = _618 ? _602 : _617;
                                                float _620 = _618 ? _617 : _602;
                                                float _621 = fast::clamp(_619, 0.0, 1.0);
                                                float _624 = mix(mix(_520.x, _520.z, _621), mix(_520.z, _521.x, _621), _621);
                                                float _627 = mix(mix(_520.y, _520.w, _621), mix(_520.w, _521.y, _621), _621);
                                                float _628 = fast::clamp(_620, 0.0, 1.0);
                                                float _631 = mix(mix(_520.x, _520.z, _628), mix(_520.z, _521.x, _628), _628);
                                                float _634 = mix(mix(_520.y, _520.w, _628), mix(_520.w, _521.y, _628), _628);
                                                if (precise::max(_624, _631) <= _273)
                                                {
                                                    _822 = -((_634 - _627) * _262);
                                                    break;
                                                }
                                                bool _647 = _559 > 0.0;
                                                float _648 = _647 ? 0.0 : 1.0;
                                                float _649 = _647 ? _521.x : _520.x;
                                                float _650 = _647 ? _520.x : _521.x;
                                                float _651 = _647 ? _277 : _273;
                                                float _652 = _647 ? _273 : _277;
                                                float _654 = 2.0 * (_520.z - _520.x);
                                                float _655 = _654 * _654;
                                                float _656 = 4.0 * ((_520.x + _521.x) - (2.0 * _520.z));
                                                float _662 = float(int(sign(_559)));
                                                float _666 = _654 + (_662 * sqrt(precise::max(_655 - (_656 * (_520.x - _652)), 0.0)));
                                                float _674;
                                                if (_666 != 0.0)
                                                {
                                                    _674 = (2.0 * (_652 - _520.x)) / _666;
                                                }
                                                else
                                                {
                                                    _674 = 0.0;
                                                }
                                                float _681 = _654 + (_662 * sqrt(precise::max(_655 - (_656 * (_520.x - _651)), 0.0)));
                                                float _689;
                                                if (_681 != 0.0)
                                                {
                                                    _689 = (2.0 * (_651 - _520.x)) / _681;
                                                }
                                                else
                                                {
                                                    _689 = 0.0;
                                                }
                                                float _700;
                                                if (_650 >= _652)
                                                {
                                                    _700 = _648;
                                                }
                                                else
                                                {
                                                    float _699;
                                                    if (_649 <= _652)
                                                    {
                                                        _699 = 1.0 - _648;
                                                    }
                                                    else
                                                    {
                                                        _699 = _674;
                                                    }
                                                    _700 = _699;
                                                }
                                                float _711;
                                                if (_650 >= _651)
                                                {
                                                    _711 = _648;
                                                }
                                                else
                                                {
                                                    float _710;
                                                    if (_649 <= _651)
                                                    {
                                                        _710 = 1.0 - _648;
                                                    }
                                                    else
                                                    {
                                                        _710 = _689;
                                                    }
                                                    _711 = _710;
                                                }
                                                float _713 = fast::clamp(precise::max(_619, _700), 0.0, 1.0);
                                                float _715 = fast::clamp(precise::min(_620, _711), 0.0, 1.0);
                                                bool _716 = _619 >= _700;
                                                bool _717 = _620 <= _711;
                                                float _724;
                                                if (_716)
                                                {
                                                    _724 = _624;
                                                }
                                                else
                                                {
                                                    _724 = mix(mix(_520.x, _520.z, _713), mix(_520.z, _521.x, _713), _713);
                                                }
                                                float _731;
                                                if (_716)
                                                {
                                                    _731 = _627;
                                                }
                                                else
                                                {
                                                    _731 = mix(mix(_520.y, _520.w, _713), mix(_520.w, _521.y, _713), _713);
                                                }
                                                float _738;
                                                if (_717)
                                                {
                                                    _738 = _631;
                                                }
                                                else
                                                {
                                                    _738 = mix(mix(_520.x, _520.z, _715), mix(_520.z, _521.x, _715), _715);
                                                }
                                                float _745;
                                                if (_717)
                                                {
                                                    _745 = _634;
                                                }
                                                else
                                                {
                                                    _745 = mix(mix(_520.y, _520.w, _715), mix(_520.w, _521.y, _715), _715);
                                                }
                                                float _777;
                                                if (_647)
                                                {
                                                    float _776;
                                                    if (_713 > 0.0)
                                                    {
                                                        float _773;
                                                        if (_618)
                                                        {
                                                            _773 = _731 - precise::max(_276, _520.y);
                                                        }
                                                        else
                                                        {
                                                            _773 = precise::min(_548, _520.y) - _731;
                                                        }
                                                        _776 = (_590 * _773) * _262;
                                                    }
                                                    else
                                                    {
                                                        _776 = 0.0;
                                                    }
                                                    _777 = _776;
                                                }
                                                else
                                                {
                                                    float _762;
                                                    if (_715 < 1.0)
                                                    {
                                                        float _759;
                                                        if (_618)
                                                        {
                                                            _759 = precise::min(_548, _521.y) - _745;
                                                        }
                                                        else
                                                        {
                                                            _759 = _745 - precise::max(_276, _521.y);
                                                        }
                                                        _762 = (_590 * _759) * _262;
                                                    }
                                                    else
                                                    {
                                                        _762 = 0.0;
                                                    }
                                                    _777 = _762;
                                                }
                                                float _780 = 0.5 * (_724 + _738);
                                                float _784 = 0.5 * (_713 + _715);
                                                float _787 = mix(mix(_520.x, _520.z, _784), mix(_520.z, _521.x, _784), _784);
                                                float _790 = mix(mix(_520.y, _520.w, _784), mix(_520.w, _521.y, _784), _784);
                                                float _791 = _787 - _780;
                                                float _794 = _790 - (0.5 * (_731 + _745));
                                                bool _804;
                                                if (sqrt((_791 * _791) + (_794 * _794)) > (_262 * 0.03125))
                                                {
                                                    _804 = _715 > _713;
                                                }
                                                else
                                                {
                                                    _804 = false;
                                                }
                                                float _818;
                                                if (_804)
                                                {
                                                    _818 = ((_277 - (0.5 * (_724 + _787))) * (_790 - _731)) + ((_277 - (0.5 * (_787 + _738))) * (_745 - _790));
                                                }
                                                else
                                                {
                                                    _818 = (_277 - _780) * (_745 - _731);
                                                }
                                                _822 = -((precise::min(_624, _631) >= _277) ? 0.0 : (_777 + _818));
                                                break;
                                            } while(false);
                                            _346 = _324 + _822;
                                            uint _361 = _360 + 1u;
                                            _324 = _346;
                                            _348 = _349;
                                            _350 = _351;
                                            _352 = _353;
                                            _354 = _355;
                                            _356 = _357;
                                            _358 = _359;
                                            _360 = _361;
                                            continue;
                                        }
                                        else
                                        {
                                            _311 = _348;
                                            _314 = _350;
                                            _316 = _352;
                                            _318 = _354;
                                            _320 = _356;
                                            _322 = _358;
                                            break;
                                        }
                                    }
                                }
                                float _842;
                                do
                                {
                                    float _830 = abs(_323 / (_262 * _264));
                                    if (in.in_var_COLOR1.y > 0.5)
                                    {
                                        float _834 = _830 * 0.5;
                                        _842 = 1.0 - abs(1.0 - ((_834 - floor(_834)) * 2.0));
                                        break;
                                    }
                                    _842 = precise::min(_830, 1.0);
                                    break;
                                } while(false);
                                _1738 = _842;
                            }
                            _2558 = _1738;
                        }
                        uint _2562 = uint(in.in_var_COLOR4.x + 0.5);
                        bool _2563 = _2562 == 0u;
                        float _2590;
                        if (_2563)
                        {
                            float _2589;
                            do
                            {
                                if (in.in_var_COLOR4.w == 0.0)
                                {
                                    _2589 = _2558;
                                    break;
                                }
                                _2589 = mix(_2558, Texture2.read(uint2(int3(int(rint(fast::clamp(_2558, 0.0, 1.0) * 255.0)), int(in.in_var_COLOR7.x + 0.5), 0).xy), 0).w, in.in_var_COLOR7.z);
                                break;
                            } while(false);
                            _2590 = _2589;
                        }
                        else
                        {
                            _2590 = _2558;
                        }
                        float4 _2848;
                        do
                        {
                            if (_2563)
                            {
                                _2848 = in.in_var_COLOR0;
                                break;
                            }
                            float2 _2605 = ((in.in_var_COLOR5.xy * in.in_var_TEXCOORD1.x) + (in.in_var_COLOR5.zw * in.in_var_TEXCOORD1.y)) + in.in_var_COLOR6.xy;
                            float _2741;
                            if (_2562 == 2u)
                            {
                                float _2659 = precise::max(in.in_var_COLOR4.z, 9.9999999747524270787835121154785e-07);
                                float2 _2660 = _2605 - in.in_var_COLOR7.xy;
                                _2660.y = _2660.y * _2659;
                                float2 _2664 = in.in_var_COLOR7.zw - in.in_var_COLOR7.xy;
                                _2664.y = _2664.y * _2659;
                                float _2668 = in.in_var_COLOR6.w - in.in_var_COLOR6.z;
                                float _2671 = dot(_2664, _2664) - (_2668 * _2668);
                                float _2674 = dot(_2660, _2664) + (in.in_var_COLOR6.z * _2668);
                                float _2677 = dot(_2660, _2660) - (in.in_var_COLOR6.z * in.in_var_COLOR6.z);
                                float _2719;
                                if (abs(_2671) < 9.9999999747524270787835121154785e-07)
                                {
                                    float _2713;
                                    if (abs(_2674) > 9.9999999747524270787835121154785e-07)
                                    {
                                        _2713 = _2677 / (2.0 * _2674);
                                    }
                                    else
                                    {
                                        _2713 = 0.0;
                                    }
                                    if ((in.in_var_COLOR6.z + (_2713 * _2668)) < 0.0)
                                    {
                                        _2848 = float4(0.0);
                                        break;
                                    }
                                    _2719 = _2713;
                                }
                                else
                                {
                                    float _2685 = (_2674 * _2674) - (_2671 * _2677);
                                    if (_2685 < 0.0)
                                    {
                                        _2848 = float4(0.0);
                                        break;
                                    }
                                    float _2689 = sqrt(_2685);
                                    float _2691 = (_2674 + _2689) / _2671;
                                    float _2693 = (_2674 - _2689) / _2671;
                                    bool _2696 = (in.in_var_COLOR6.z + (_2691 * _2668)) >= 0.0;
                                    if (_2696)
                                    {
                                    }
                                    else
                                    {
                                        if (!((in.in_var_COLOR6.z + (_2693 * _2668)) >= 0.0))
                                        {
                                            _2848 = float4(0.0);
                                            break;
                                        }
                                    }
                                    _2719 = _2696 ? _2691 : _2693;
                                }
                                uint _2723 = uint(in.in_var_COLOR4.w + 0.5);
                                float _2740;
                                do
                                {
                                    if (_2723 == 2u)
                                    {
                                        _2740 = fract(_2719);
                                        break;
                                    }
                                    if (_2723 == 1u)
                                    {
                                        _2740 = 1.0 - abs((fract(_2719 * 0.5) * 2.0) - 1.0);
                                        break;
                                    }
                                    _2740 = fast::clamp(_2719, 0.0, 1.0);
                                    break;
                                } while(false);
                                _2741 = _2740;
                            }
                            else
                            {
                                float _2652;
                                if (_2562 == 3u)
                                {
                                    float2 _2642 = _2605 - in.in_var_COLOR7.xy;
                                    _2652 = fract((precise::atan2(_2642.x, -_2642.y) - in.in_var_COLOR4.w) * 0.15915493667125701904296875);
                                }
                                else
                                {
                                    float2 _2616 = in.in_var_COLOR7.zw - in.in_var_COLOR7.xy;
                                    float _2620 = dot(_2605 - in.in_var_COLOR7.xy, _2616) / dot(_2616, _2616);
                                    uint _2624 = uint(in.in_var_COLOR4.w + 0.5);
                                    float _2641;
                                    do
                                    {
                                        if (_2624 == 2u)
                                        {
                                            _2641 = fract(_2620);
                                            break;
                                        }
                                        if (_2624 == 1u)
                                        {
                                            _2641 = 1.0 - abs((fract(_2620 * 0.5) * 2.0) - 1.0);
                                            break;
                                        }
                                        _2641 = fast::clamp(_2620, 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2652 = _2641;
                                }
                                _2741 = _2652;
                            }
                            uint _2745 = uint(in.in_var_COLOR4.y + 0.5);
                            uint _2747 = _2745 >> 11u;
                            uint _2748 = (_2745 & 2047u) - 1u;
                            uint _2753;
                            _2753 = 0u;
                            uint _2754;
                            uint _2751;
                            for (uint _2750 = _2748, _2755 = 0u; _2755 < 10u; _2750 = _2751, _2753 = _2754, _2755++)
                            {
                                if (_2753 >= _2750)
                                {
                                    break;
                                }
                                uint _2765 = ((_2753 + _2750) + 1u) >> 1u;
                                float4 _2772 = Texture2.read(uint2(int3(int(_2765), int(_2747 + 1u), 0).xy), 0);
                                bool _2784 = (((floor((_2772.x * 255.0) + 0.5) * 256.0) + floor((_2772.y * 255.0) + 0.5)) * 1.525902189314365386962890625e-05) <= _2741;
                                if (_2784)
                                {
                                    _2751 = _2750;
                                }
                                else
                                {
                                    _2751 = _2765 - 1u;
                                }
                                _2754 = _2784 ? _2765 : _2753;
                            }
                            int _2791 = int(_2753);
                            int _2793 = int(_2747 + 1u);
                            float4 _2797 = Texture2.read(uint2(int3(_2791, _2793, 0).xy), 0);
                            float _2808 = ((floor((_2797.x * 255.0) + 0.5) * 256.0) + floor((_2797.y * 255.0) + 0.5)) * 1.525902189314365386962890625e-05;
                            int _2809 = int(min((_2753 + 1u), _2748));
                            float4 _2813 = Texture2.read(uint2(int3(_2809, _2793, 0).xy), 0);
                            float _2825 = (((floor((_2813.x * 255.0) + 0.5) * 256.0) + floor((_2813.y * 255.0) + 0.5)) * 1.525902189314365386962890625e-05) - _2808;
                            float _2835;
                            if (_2825 > 9.9999999747524270787835121154785e-07)
                            {
                                _2835 = fast::clamp((_2741 - _2808) / _2825, 0.0, 1.0);
                            }
                            else
                            {
                                _2835 = (_2741 < _2808) ? 0.0 : 1.0;
                            }
                            int _2836 = int(_2747);
                            _2848 = mix(Texture2.read(uint2(int3(_2791, _2836, 0).xy), 0), Texture2.read(uint2(int3(_2809, _2836, 0).xy), 0), float4(_2835)) * in.in_var_COLOR0;
                            break;
                        } while(false);
                        _3574 = _2848 * _2590;
                    }
                    _5083 = _3574;
                }
                _7105 = _5083;
            }
            _7238 = _7105;
        }
        _7286 = _7238;
    }
    float4 _7288;
    _7288 = _7286;
    float4 _7289;
    for (uint _7291 = 0u; _7291 < uint(Uniforms.ClipData.x); _7288 = _7289, _7291++)
    {
        float2 _7308 = float4(_203, _203, Uniforms.Clip[_7291][0][2], Uniforms.Clip[_7291][0][3]).zw;
        float4 _7313 = float4(Uniforms.Clip[_7291][1][0], Uniforms.Clip[_7291][1][1], Uniforms.Clip[_7291][1][2], Uniforms.Clip[_7291][1][3]);
        float4 _7315 = floor(_7313 * float4(1.52587890625e-05));
        float4 _7318 = floor(_7313 - (_7315 * 65536.0));
        bool _7320 = Uniforms.Clip[_7291][3][2] != 0.0;
        float2 _7341 = (((float4(Uniforms.Clip[_7291][2][0], Uniforms.Clip[_7291][2][1], _203, _203).xy * in.in_var_TEXCOORD1.x) + (float4(_203, _203, Uniforms.Clip[_7291][2][2], Uniforms.Clip[_7291][2][3]).zw * in.in_var_TEXCOORD1.y)) + float4(Uniforms.Clip[_7291][3][0], Uniforms.Clip[_7291][3][1], _203, _203).xy) - float4(Uniforms.Clip[_7291][0][0], Uniforms.Clip[_7291][0][1], _203, _203).xy;
        float _7991;
        if (any((_7315 * _7318) > float4(0.0)))
        {
            float _7984;
            do
            {
                float2 _7374 = _7308 * 0.5;
                float _7375 = _7374.x;
                float _7376 = -_7375;
                float _7377 = _7315.x;
                float _7378 = _7376 + _7377;
                float _7379 = _7374.y;
                float _7380 = -_7379;
                float _7381 = _7318.x;
                float _7382 = _7380 + _7381;
                float2 _7384 = _7341 - float2(_7378, _7382);
                bool _7391;
                if ((_7377 * _7381) > 0.0)
                {
                    _7391 = _7341.x < _7378;
                }
                else
                {
                    _7391 = false;
                }
                bool _7396;
                if (_7391)
                {
                    _7396 = _7341.y <= _7382;
                }
                else
                {
                    _7396 = false;
                }
                if (_7396)
                {
                    float2 _7399 = float2(_7377, _7381);
                    float _7527;
                    do
                    {
                        if (abs(_7377 - _7381) < 0.100000001490116119384765625)
                        {
                            _7527 = length(_7384) - _7377;
                            break;
                        }
                        float2 _7409 = abs(_7384);
                        float2 _7417;
                        float2 _7418;
                        if (_7409.x > _7409.y)
                        {
                            _7417 = _7409.yx;
                            _7418 = _7399.yx;
                        }
                        else
                        {
                            _7417 = _7409;
                            _7418 = _7399;
                        }
                        float _7423 = (_7418.y * _7418.y) - (_7418.x * _7418.x);
                        float _7426 = (_7418.x * _7417.x) / _7423;
                        float _7429 = (_7418.y * _7417.y) / _7423;
                        float _7430 = _7426 * _7426;
                        float _7431 = _7429 * _7429;
                        float _7433 = (_7430 + _7431) - 1.0;
                        float _7434 = _7433 * 0.3333333432674407958984375;
                        float _7436 = (_7434 * _7434) * _7434;
                        float _7437 = _7430 * _7431;
                        float _7439 = _7436 + (_7437 * 2.0);
                        float _7440 = _7436 + _7437;
                        float _7442 = _7426 + (_7426 * _7431);
                        float _7513;
                        if (_7440 < 0.0)
                        {
                            float _7487 = acos(_7439 / _7436) * 0.3333333432674407958984375;
                            float _7488 = cos(_7487);
                            float _7490 = sin(_7487) * 1.73205077648162841796875;
                            float _7491 = _7433 * (-0.3333333432674407958984375);
                            float _7496 = sqrt((_7491 * ((_7488 + _7490) + 2.0)) + _7430);
                            float _7501 = sqrt((_7491 * ((_7488 - _7490) + 2.0)) + _7430);
                            _7513 = (((_7501 + (float(int(sign(_7423))) * _7496)) + (abs(_7442) / (_7496 * _7501))) - _7426) * 0.5;
                        }
                        else
                        {
                            float _7450 = ((2.0 * _7426) * _7429) * sqrt(_7440);
                            float _7451 = _7439 + _7450;
                            float _7457 = float(int(sign(_7451))) * powr(abs(_7451), 0.3333333432674407958984375);
                            float _7458 = _7439 - _7450;
                            float _7464 = float(int(sign(_7458))) * powr(abs(_7458), 0.3333333432674407958984375);
                            float _7470 = (((-_7457) - _7464) - (_7433 * 1.33333337306976318359375)) + (2.0 * _7430);
                            float _7472 = (_7457 - _7464) * 1.73205077648162841796875;
                            float _7476 = sqrt((_7470 * _7470) + (_7472 * _7472));
                            _7513 = (((_7472 / sqrt(_7476 - _7470)) + ((2.0 * _7442) / _7476)) - _7426) * 0.5;
                        }
                        float _7518 = _7418.y * sqrt(1.0 - (_7513 * _7513));
                        _7527 = length(float2(_7418.x * _7513, _7518) - _7417) * float(int(sign(_7417.y - _7518)));
                        break;
                    } while(false);
                    _7984 = _7527;
                    break;
                }
                float _7528 = _7315.y;
                float _7529 = _7375 - _7528;
                float _7530 = _7318.y;
                float _7531 = _7380 + _7530;
                float2 _7533 = _7341 - float2(_7529, _7531);
                bool _7540;
                if ((_7528 * _7530) > 0.0)
                {
                    _7540 = _7341.x >= _7529;
                }
                else
                {
                    _7540 = false;
                }
                bool _7545;
                if (_7540)
                {
                    _7545 = _7341.y <= _7531;
                }
                else
                {
                    _7545 = false;
                }
                if (_7545)
                {
                    float2 _7548 = float2(_7528, _7530);
                    float _7676;
                    do
                    {
                        if (abs(_7528 - _7530) < 0.100000001490116119384765625)
                        {
                            _7676 = length(_7533) - _7528;
                            break;
                        }
                        float2 _7558 = abs(_7533);
                        float2 _7566;
                        float2 _7567;
                        if (_7558.x > _7558.y)
                        {
                            _7566 = _7558.yx;
                            _7567 = _7548.yx;
                        }
                        else
                        {
                            _7566 = _7558;
                            _7567 = _7548;
                        }
                        float _7572 = (_7567.y * _7567.y) - (_7567.x * _7567.x);
                        float _7575 = (_7567.x * _7566.x) / _7572;
                        float _7578 = (_7567.y * _7566.y) / _7572;
                        float _7579 = _7575 * _7575;
                        float _7580 = _7578 * _7578;
                        float _7582 = (_7579 + _7580) - 1.0;
                        float _7583 = _7582 * 0.3333333432674407958984375;
                        float _7585 = (_7583 * _7583) * _7583;
                        float _7586 = _7579 * _7580;
                        float _7588 = _7585 + (_7586 * 2.0);
                        float _7589 = _7585 + _7586;
                        float _7591 = _7575 + (_7575 * _7580);
                        float _7662;
                        if (_7589 < 0.0)
                        {
                            float _7636 = acos(_7588 / _7585) * 0.3333333432674407958984375;
                            float _7637 = cos(_7636);
                            float _7639 = sin(_7636) * 1.73205077648162841796875;
                            float _7640 = _7582 * (-0.3333333432674407958984375);
                            float _7645 = sqrt((_7640 * ((_7637 + _7639) + 2.0)) + _7579);
                            float _7650 = sqrt((_7640 * ((_7637 - _7639) + 2.0)) + _7579);
                            _7662 = (((_7650 + (float(int(sign(_7572))) * _7645)) + (abs(_7591) / (_7645 * _7650))) - _7575) * 0.5;
                        }
                        else
                        {
                            float _7599 = ((2.0 * _7575) * _7578) * sqrt(_7589);
                            float _7600 = _7588 + _7599;
                            float _7606 = float(int(sign(_7600))) * powr(abs(_7600), 0.3333333432674407958984375);
                            float _7607 = _7588 - _7599;
                            float _7613 = float(int(sign(_7607))) * powr(abs(_7607), 0.3333333432674407958984375);
                            float _7619 = (((-_7606) - _7613) - (_7582 * 1.33333337306976318359375)) + (2.0 * _7579);
                            float _7621 = (_7606 - _7613) * 1.73205077648162841796875;
                            float _7625 = sqrt((_7619 * _7619) + (_7621 * _7621));
                            _7662 = (((_7621 / sqrt(_7625 - _7619)) + ((2.0 * _7591) / _7625)) - _7575) * 0.5;
                        }
                        float _7667 = _7567.y * sqrt(1.0 - (_7662 * _7662));
                        _7676 = length(float2(_7567.x * _7662, _7667) - _7566) * float(int(sign(_7566.y - _7667)));
                        break;
                    } while(false);
                    _7984 = _7676;
                    break;
                }
                float _7677 = _7315.z;
                float _7678 = _7375 - _7677;
                float _7679 = _7318.z;
                float _7680 = _7379 - _7679;
                float2 _7682 = _7341 - float2(_7678, _7680);
                bool _7689;
                if ((_7677 * _7679) > 0.0)
                {
                    _7689 = _7341.x >= _7678;
                }
                else
                {
                    _7689 = false;
                }
                bool _7694;
                if (_7689)
                {
                    _7694 = _7341.y >= _7680;
                }
                else
                {
                    _7694 = false;
                }
                if (_7694)
                {
                    float2 _7697 = float2(_7677, _7679);
                    float _7825;
                    do
                    {
                        if (abs(_7677 - _7679) < 0.100000001490116119384765625)
                        {
                            _7825 = length(_7682) - _7677;
                            break;
                        }
                        float2 _7707 = abs(_7682);
                        float2 _7715;
                        float2 _7716;
                        if (_7707.x > _7707.y)
                        {
                            _7715 = _7707.yx;
                            _7716 = _7697.yx;
                        }
                        else
                        {
                            _7715 = _7707;
                            _7716 = _7697;
                        }
                        float _7721 = (_7716.y * _7716.y) - (_7716.x * _7716.x);
                        float _7724 = (_7716.x * _7715.x) / _7721;
                        float _7727 = (_7716.y * _7715.y) / _7721;
                        float _7728 = _7724 * _7724;
                        float _7729 = _7727 * _7727;
                        float _7731 = (_7728 + _7729) - 1.0;
                        float _7732 = _7731 * 0.3333333432674407958984375;
                        float _7734 = (_7732 * _7732) * _7732;
                        float _7735 = _7728 * _7729;
                        float _7737 = _7734 + (_7735 * 2.0);
                        float _7738 = _7734 + _7735;
                        float _7740 = _7724 + (_7724 * _7729);
                        float _7811;
                        if (_7738 < 0.0)
                        {
                            float _7785 = acos(_7737 / _7734) * 0.3333333432674407958984375;
                            float _7786 = cos(_7785);
                            float _7788 = sin(_7785) * 1.73205077648162841796875;
                            float _7789 = _7731 * (-0.3333333432674407958984375);
                            float _7794 = sqrt((_7789 * ((_7786 + _7788) + 2.0)) + _7728);
                            float _7799 = sqrt((_7789 * ((_7786 - _7788) + 2.0)) + _7728);
                            _7811 = (((_7799 + (float(int(sign(_7721))) * _7794)) + (abs(_7740) / (_7794 * _7799))) - _7724) * 0.5;
                        }
                        else
                        {
                            float _7748 = ((2.0 * _7724) * _7727) * sqrt(_7738);
                            float _7749 = _7737 + _7748;
                            float _7755 = float(int(sign(_7749))) * powr(abs(_7749), 0.3333333432674407958984375);
                            float _7756 = _7737 - _7748;
                            float _7762 = float(int(sign(_7756))) * powr(abs(_7756), 0.3333333432674407958984375);
                            float _7768 = (((-_7755) - _7762) - (_7731 * 1.33333337306976318359375)) + (2.0 * _7728);
                            float _7770 = (_7755 - _7762) * 1.73205077648162841796875;
                            float _7774 = sqrt((_7768 * _7768) + (_7770 * _7770));
                            _7811 = (((_7770 / sqrt(_7774 - _7768)) + ((2.0 * _7740) / _7774)) - _7724) * 0.5;
                        }
                        float _7816 = _7716.y * sqrt(1.0 - (_7811 * _7811));
                        _7825 = length(float2(_7716.x * _7811, _7816) - _7715) * float(int(sign(_7715.y - _7816)));
                        break;
                    } while(false);
                    _7984 = _7825;
                    break;
                }
                float _7826 = _7315.w;
                float _7827 = _7376 + _7826;
                float _7828 = _7318.w;
                float _7829 = _7379 - _7828;
                float2 _7831 = _7341 - float2(_7827, _7829);
                bool _7838;
                if ((_7826 * _7828) > 0.0)
                {
                    _7838 = _7341.x < _7827;
                }
                else
                {
                    _7838 = false;
                }
                bool _7843;
                if (_7838)
                {
                    _7843 = _7341.y > _7829;
                }
                else
                {
                    _7843 = false;
                }
                if (_7843)
                {
                    float2 _7846 = float2(_7826, _7828);
                    float _7974;
                    do
                    {
                        if (abs(_7826 - _7828) < 0.100000001490116119384765625)
                        {
                            _7974 = length(_7831) - _7826;
                            break;
                        }
                        float2 _7856 = abs(_7831);
                        float2 _7864;
                        float2 _7865;
                        if (_7856.x > _7856.y)
                        {
                            _7864 = _7856.yx;
                            _7865 = _7846.yx;
                        }
                        else
                        {
                            _7864 = _7856;
                            _7865 = _7846;
                        }
                        float _7870 = (_7865.y * _7865.y) - (_7865.x * _7865.x);
                        float _7873 = (_7865.x * _7864.x) / _7870;
                        float _7876 = (_7865.y * _7864.y) / _7870;
                        float _7877 = _7873 * _7873;
                        float _7878 = _7876 * _7876;
                        float _7880 = (_7877 + _7878) - 1.0;
                        float _7881 = _7880 * 0.3333333432674407958984375;
                        float _7883 = (_7881 * _7881) * _7881;
                        float _7884 = _7877 * _7878;
                        float _7886 = _7883 + (_7884 * 2.0);
                        float _7887 = _7883 + _7884;
                        float _7889 = _7873 + (_7873 * _7878);
                        float _7960;
                        if (_7887 < 0.0)
                        {
                            float _7934 = acos(_7886 / _7883) * 0.3333333432674407958984375;
                            float _7935 = cos(_7934);
                            float _7937 = sin(_7934) * 1.73205077648162841796875;
                            float _7938 = _7880 * (-0.3333333432674407958984375);
                            float _7943 = sqrt((_7938 * ((_7935 + _7937) + 2.0)) + _7877);
                            float _7948 = sqrt((_7938 * ((_7935 - _7937) + 2.0)) + _7877);
                            _7960 = (((_7948 + (float(int(sign(_7870))) * _7943)) + (abs(_7889) / (_7943 * _7948))) - _7873) * 0.5;
                        }
                        else
                        {
                            float _7897 = ((2.0 * _7873) * _7876) * sqrt(_7887);
                            float _7898 = _7886 + _7897;
                            float _7904 = float(int(sign(_7898))) * powr(abs(_7898), 0.3333333432674407958984375);
                            float _7905 = _7886 - _7897;
                            float _7911 = float(int(sign(_7905))) * powr(abs(_7905), 0.3333333432674407958984375);
                            float _7917 = (((-_7904) - _7911) - (_7880 * 1.33333337306976318359375)) + (2.0 * _7877);
                            float _7919 = (_7904 - _7911) * 1.73205077648162841796875;
                            float _7923 = sqrt((_7917 * _7917) + (_7919 * _7919));
                            _7960 = (((_7919 / sqrt(_7923 - _7917)) + ((2.0 * _7889) / _7923)) - _7873) * 0.5;
                        }
                        float _7965 = _7865.y * sqrt(1.0 - (_7960 * _7960));
                        _7974 = length(float2(_7865.x * _7960, _7965) - _7864) * float(int(sign(_7864.y - _7965)));
                        break;
                    } while(false);
                    _7984 = _7974;
                    break;
                }
                float2 _7976 = abs(_7341) - _7374;
                _7984 = precise::min(precise::max(_7976.x, _7976.y), 0.0) + length(precise::max(_7976, float2(0.0)));
                break;
            } while(false);
            float _7986 = _7984 * (_7320 ? (-1.0) : 1.0);
            _7991 = fast::clamp(0.5 - (_7986 / fwidth(_7986)), 0.0, 1.0);
        }
        else
        {
            float2 _7348 = dfdx(_7341);
            float2 _7349 = dfdy(_7341);
            float2 _7354 = rsqrt(precise::max((_7348 * _7348) + (_7349 * _7349), float2(9.9999996826552253889678874634872e-21)));
            float2 _7355 = _7341 * _7354;
            float2 _7357 = (_7308 * 0.5) * _7354;
            float2 _7364 = fast::clamp(precise::min(_7355 + float2(0.5), _7357) - precise::max(_7355 - float2(0.5), -_7357), float2(0.0), float2(1.0));
            float _7367 = _7364.x * _7364.y;
            float _7371;
            if (_7320)
            {
                _7371 = 1.0 - _7367;
            }
            else
            {
                _7371 = _7367;
            }
            _7991 = _7371;
        }
        _7289 = float4(_7288.xyz * _7991, _7288.w * _7991);
    }
    out.out_var_SV_Target = _7288;
    return out;
}

