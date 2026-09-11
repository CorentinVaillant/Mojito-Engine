module math;

public func sq<T : IArithmetic>(const in T v) -> T{return v*v;}

public func polar_to_2d(const in float angle, const in float dist = 1) -> float2{
    return {
        cos(angle) * dist,
        sin(angle) * dist,
    };
}

public func spherical_to_3d(const in float polar, const in float azimuth, const in float dist = 1) -> float3{
    return {
        dist * sin(polar) * cos(azimuth),
        dist * sin(polar) * sin(azimuth),
        dist * cos(polar)
    };
}