import "modules/utils";

//////////////////////////////////////////////////////////////////////////////////////////////////////

struct PushCst {
  float4x4 global_transform;
}

struct Vertex {
  float3 pos;
  float u;
  float3 normal;
  float v;
}

struct Instance {
  uint32_t texture_index;
  float4x4 local_transform;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////

struct VertexOut {
  float4 sv_position : SV_Position;
  float2 uv : TextCoord;
  nointerpolation uint texture_id : TextIdx;
}

struct Fragment {
  float4 color : SV_Target;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////

[[vk::push_constant]]
ConstantBuffer<PushCst> pushed;

[[vk::binding(0, 0)]]
StructuredBuffer<Vertex> vtx_buff;

[[vk::binding(1, 0)]]
Texture2D textures[];

[[vk::binding(2, 0)]]
SamplerState sampler;

[[vk::binding(3, 0)]]
StructuredBuffer<Instance> instances;

//////////////////////////////////////////////////////////////////////////////////////////////////////

[shader("vertex")]
func vertex_shader(uint vtx_id: SV_VulkanVertexID,
                   uint instance_id: SV_InstanceID)
    ->VertexOut {
  let vtx = vtx_buff[vtx_id];
  let instance = instances[instance_id];

  var vtx_out : VertexOut;
  vtx_out.sv_position = mul(pushed.global_transform,
                            mul(instance.local_transform, float4(vtx.pos, 1)));
  vtx_out.uv = float2(vtx.u, vtx.v);
  vtx_out.texture_id = instance.texture_index;

  return vtx_out;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////

[shader("fragment")]
func fragment_shader(VertexOut i)->Fragment {
  var output : Fragment;

  // if (NonUniformResourceIndex(i.texture_id) < textures.getCount()) {
  //   let texture = textures[NonUniformResourceIndex(i.texture_id)];
  //   output.color = texture.Sample(sampler, i.uv);
  // } else {
  //   output.color = sample_missing_texture(i.uv);
  // }

  let texture = textures[NonUniformResourceIndex(i.texture_id)];
  output.color = texture.Sample(sampler, i.uv);
  output.color = sample_missing_texture(i.uv);
  return output;
}
