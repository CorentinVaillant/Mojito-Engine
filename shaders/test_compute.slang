import "modules/randoms";
import "modules/utils";
import "modules/math";

struct PushCst {
  float time;
  float fov;
  float pitch;
  float height;
  float scale;
  float beach_width;
}

[[vk_push_constant]]
PushCst push_cst;

[[vk::binding(0)]]
RWTexture2D out_text;

[shader("compute")]
[numthreads(32, 32, 1)]
func noiseCompute(uint32_t3 threadId: SV_DispatchThreadID) {

  let text_coord = threadId.xy;
  var text_dim : uint2;
  var _lvl_nb : uint;
  out_text.GetDimensions(0, text_dim.x, text_dim.y, _lvl_nb);

  if (any(text_coord >= text_dim))
    return;

  let screen_uv : float2 = float2(text_coord) / float2(text_dim);
  let aspect = float(text_dim.x) / float(text_dim.y);

  out_text[text_coord] = float4(draw(screen_uv, aspect), 1);
}

public static let BLUE_OCEAN = float3(0, 0.286, 0.341);
public static let YELLOW_SAND = float3(0.875, 0.592, 0.160);
public static let BROWN_DIRT = float3(0.329, 0.176, 0.110);
public static let GREEN_TREE = float3(0, 1, 0);

func draw(const in float2 uv, const in float aspect)->float3 {

  let view_dir = get_view_dir(push_cst.fov, aspect, push_cst.pitch, uv);
  let view_pos = float3(0, push_cst.height, 0);

  if (view_dir.y > 0.1f) {
    return lerp(BLUE_OCEAN, draw_ground(view_dir, view_pos), sqrt(view_dir.y));
  } else {
    return draw_sky(view_dir, view_pos);
  }
}

func get_view_dir(float fov, float aspect_ratio, float pitch, float2 uv)
    ->float3 {
  let sensor_height = tan(fov / 2.f) * 2.f;
  let sensor_width = sensor_height * aspect_ratio;
  let sensor_pos = (uv - 0.5) * float2(sensor_width, sensor_height);

  let right = float3(1, 0, 0);
  let forward = float3(0, sin(pitch), cos(pitch));
  let up = cross(forward, right);

  let view_dir = right * sensor_pos.x + up * sensor_pos.y + forward;
  return normalize(view_dir);
}

func treashold(const in float val)->float {
  return clamp(float(uint(val)), 0, 1);
}

func draw_ground(const in float3 view_dir, const in float3 view_pos)->float3 {
  let dst_to_ground = -view_pos.y / max(view_dir.y, 0.1f);
  let ground_pos = view_pos + view_dir * dst_to_ground;

  let noise_val = fbm<16>(ground_pos.xz);

  let sea_treashold = treashold(noise_val * push_cst.scale);
  let wave_treashold = treashold(noise_val * push_cst.scale * 1.1);

  let wave_color = sq(sin(sq(noise_val) * 100.f)) / 10.f * wave_treashold;
  let ocean_color = (BLUE_OCEAN + wave_color) * sq(noise_val * 1.5 + 0.5);

  let land_color = draw_land(ground_pos.xz, noise_val);

  return (1 - sea_treashold) * ocean_color + sea_treashold * land_color;
}

func draw_land(const in float2 ground_pos, float noise_val)->float3 {
  let sand_treashold =
      treashold(noise_val * push_cst.scale / (1 + push_cst.beach_width));

  let only_dirt_color = fbm<16>(ground_pos * 10.f) * BROWN_DIRT;
  let green_patch = fbm<16>(ground_pos) * GREEN_TREE;
  let forest_treashold = treashold(noise_val * push_cst.scale * 100.f);
  let dirt_color =
      (1 - forest_treashold) * only_dirt_color + forest_treashold * green_patch;

  return (1 - sand_treashold) * YELLOW_SAND + (sand_treashold)*dirt_color;
}

func draw_sky(const in float3 view_dir, const in float3 view_pos)->float3 {
  return float3(0);
}
[shader("compute")]
[numthreads(1, 1, 1)]
func dummy() {}
