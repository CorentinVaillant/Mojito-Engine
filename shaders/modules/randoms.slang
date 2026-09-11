module randoms;

import math;

public typealias Seed = uint32_t;

// -- this part is get from : https://github.com/nvpro-samples/vk_raytracing_tutorial_KHR/tree/master/ray_tracing_jitter_cam

// Generate a random unsigned int from two unsigned int values, using 16 pairs
// of rounds of the Tiny Encryption Algorithm. See Zafar, Olano, and Curtis,
// "GPU Random Numbers via the Tiny Encryption Algorithm"
public func tea(uint32_t val0, uint32_t val1) -> uint32_t
{
    var v0 : uint32_t = val0;
    var v1 : uint32_t = val1;
    var s0 : uint32_t = 0;

    [[unroll]]
    for (uint32_t n = 0; n < 16; n++)
    {
        s0 += 0x9e3779b9;
        v0 += ((v1 << 4) + 0xa341316c) ^ (v1 + s0) ^ ((v1 >> 5) + 0xc8013ea4);
        v1 += ((v0 << 4) + 0xad90777d) ^ (v0 + s0) ^ ((v0 >> 5) + 0x7e95761e);
    }

    return v0;
}

public static let LCG_MAX : uint32_t = 0x01000000u;

// Generate a random unsigned int in [0, 2^24) given the previous RNG state
// using the Numerical Recipes linear congruential generator
public func lcg(inout Seed prev) -> uint32_t
{
    uint32_t LCG_A = 1664525u;
    uint32_t LCG_C = 1013904223u;
    prev = (LCG_A * prev + LCG_C);
    return prev & 0x00FFFFFF;
}

public func pcg(uint v) -> uint
{
    let state = v * 747796405u + 2891336453u;
    let word  = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}


// Generate a random float in [0, 1) given the previous RNG state
public func rnd(inout Seed prev) -> float
{
    return (float(lcg(prev)) / float(LCG_MAX));
}

// --

public func random(inout Seed seed, float min = 0, float max = 1) -> float
{
    return min + (max - min) * rnd(seed);
}

/// @brief Generate a random uint32_t number between min and max
public func random(inout Seed seed, uint32_t min, uint32_t max) -> uint32_t
{
    return uint(random(seed, float(min), float(max))); // ? probably a better way !
}

//== Noises ==//

public func hash(const in float32_t v) -> uint32_t{
    let val = reinterpret<uint32_t>(v);
    return pcg(val);
}

public func hash2(const in float32_t2 v) -> uint32_t{
    return tea(hash(v.x), hash(v.y));
}


///@brief predictable noise
///@return A float value between 0 and 1
///@note from https://thebookofshaders.com/11/
public func noise(const in float2 uv) -> float{
    let h = hash2(uv);
    return float(h >> 8u) / 16777216.f;
}

///@brief predictable noise
///@return A float2 value between 0 and 1
///@note from https://thebookofshaders.com/11/
public func noise2(const in float2 uv) -> float2{
    let h1 = hash2(uv);
    let h2 = pcg(h1);
    return float2(h1 >> 8u, h2 >> 8u) / 16777216.f;
}

///@brief predictable smoothstep noise
///@return A float value between 0 and 1
///@note from https://thebookofshaders.com/11/
public func smooth_noise(const in float2 uv) -> float{

    let i : float2 = floor(uv);
    let f : float2 = fract(uv);

    // Four corners in 2D of a tile
    let a : float = noise(i);
    let b : float = noise(i + float2(1.0, 0.0));
    let c : float = noise(i + float2(0.0, 1.0));
    let d : float = noise(i + float2(1.0, 1.0));

    // Smooth Interpolation
    let u = f*f*(3.0-2.0*f);

    return lerp(a, b, u.x) +
      (c - a)* u.y * (1.0 - u.x) +
      (d - b) * u.x * u.y
    ;
}

//-- Voronoi noise

public struct VoironoiRes{
    public float dist;
    public float2 cell;
}

public func manhatan_voronoi_noise(const in float2 uv) -> VoironoiRes{

    // tile 
    float2 i_uv = floor(uv);
    float2 f_uv = fract(uv);

    let cell_pos = noise2(i_uv);
    var min_dist = 1.f;
    var cell : float2 = i_uv;

    [[unroll]]
    for(int i = -1; i<=1; i++)
      [[unroll]]
      for(int j = -1; j<=1; j++){
        let neighbor_pos = noise2(i_uv + float2(i,j)) + float2(i,j);
        let diff = neighbor_pos - f_uv;
        let dist = abs(diff.x) + abs(diff.y);
        min_dist = min(min_dist, dist);
        if(min_dist == dist)
          cell = i_uv + float2(i,j);
      }

    

    return {min_dist, cell};
}

public func chebyshev_voronoi_noise(const in float2 uv) -> VoironoiRes{

    // tile 
    float2 i_uv = floor(uv);
    float2 f_uv = fract(uv);

    let cell_pos = noise2(i_uv);
    var min_dist = 1.f;
    var cell : float2 = i_uv;

    [[unroll]]
    for(int i = -1; i<=1; i++)
      [[unroll]]
      for(int j = -1; j<=1; j++){
        let neighbor_pos = noise2(i_uv + float2(i,j)) + float2(i,j);
        let diff = abs(neighbor_pos - f_uv);
        let dist = max(diff.x, diff.y);
        min_dist = min(min_dist, dist);
        if(min_dist == dist)
          cell = i_uv + float2(i,j);
      }

    return {min_dist, cell};

}

public func eucl_voronoi_noise(const in float2 uv) -> VoironoiRes{

    // tile 
    float2 i_uv = floor(uv);
    float2 f_uv = fract(uv);

    let cell_pos = noise2(i_uv);
    var min_dist = 1.f;
    var cell : float2 = i_uv;

    [[unroll]]
    for(int i = -1; i<=1; i++)
      [[unroll]]
      for(int j = -1; j<=1; j++){
        let neighbor_pos = noise2(i_uv + float2(i,j)) + float2(i,j);
        let diff = neighbor_pos - f_uv;
        let dist = length(diff);
        min_dist = min(min_dist, dist);
        if(min_dist == dist)
          cell = i_uv + float2(i,j);
      }

    return {min_dist, cell};
}

public func sq_voronoi_noise(const in float2 uv) -> VoironoiRes{

    // tile 
    float2 i_uv = floor(uv);
    float2 f_uv = fract(uv);

    let cell_pos = noise2(i_uv);
    var min_dist = 1.f;
    var cell : float2 = i_uv;

    [[unroll]]
    for(int i = -1; i<=1; i++)
      [[unroll]]
      for(int j = -1; j<=1; j++){
        let neighbor_pos = noise2(i_uv + float2(i,j)) + float2(i,j);
        let diff = neighbor_pos - f_uv;
        let dist = dot(diff,diff);
        min_dist = min(min_dist, dist);
        if(min_dist == dist)
          cell = i_uv + float2(i,j);
      }

    return {min_dist, cell};
}

//-- Brownian

public func fractal_brownian_motion<uint OCT = 16>(const in float2 uv) -> float{
    var value = 0.0;
    var amplitude = 0.5;
    var frequency = 0.0;

    var loc_uv = uv;

    [[unroll]]
    for(uint i = 0; i < OCT; i++){
        value += amplitude * smooth_noise(loc_uv);
        loc_uv *= 2;
        amplitude *= 0.5;
    }   

    return value;
}

[[ForceInline]]
public func fbm<uint OCT = 16>(const in float2 uv) -> float{
    return fractal_brownian_motion<OCT>(uv);
}