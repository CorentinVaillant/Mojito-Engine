module utils;

///@brief The ugly purple of hex code : #A442A0
public static let UGLY_PURPLE = float3(0.643, 0.259, 0.627);

///@brief Return the ugly purple checker board patern, to use when no texture is
/// found.
public func sample_missing_texture(const in float2 uv)->float4 {

  let fract_uv = frac(uv);
  let coord = (fract_uv - 0.5) * 2.0;
  let sign = sign(coord.x) * sign(coord.y);

  return float4(sign * UGLY_PURPLE, 1);
}
