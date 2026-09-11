
/*
layouts :
- push_cst : PushCst
- (0,0) : StructuredBuffer<Vertex>
*/

//////////////////////////////////////////////////////////////////////////////////////////////////////

struct PushCst {
  row_major float4x4 transform;
}

struct Instance {
  row_major float4x4 tranform;
};

struct Vertex {
  float3 pos;
  float u;
  float3 normal;
  float v;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////

[[vk::push_constant]]
ConstantBuffer<PushCst> pushed;

struct VertexOut {
  float4 sv_position : SV_Position;
  float2 uv : TEXTCOORD;
  float3 normal : NORMAL;
}

struct Fragment {
  float4 color : SV_Target;
  float depth : SV_Depth;
}

[[vk::binding(0, 0)]]
StructuredBuffer<Vertex> vtx_buff;
[[vk::binding(1, 0)]]
StructuredBuffer<Instance> instances;

[shader("vertex")]
func vertex_shader(uint vtx_id: SV_VulkanVertexID, uint inst_id: SV_VulkanInstanceID)
    ->VertexOut {
  let inst = instances[inst_id];
  let vtx = vtx_buff[vtx_id];
  if (inst_id != 0)
    printf("instance : %u\n", inst_id);

  var vtx_out : VertexOut;
  vtx_out.sv_position =
      mul(pushed.transform, mul(inst.tranform, float4(vtx.pos, 1)));
  vtx_out.uv = float2(vtx.u, vtx.v);
  vtx_out.normal = normalize(vtx.normal);

  return vtx_out;
}

[shader("fragment")]
func fragment_shader(VertexOut o)->Fragment {
  let color : float3 = lerp(o.normal, float3(o.uv, 1), 0.5) * o.sv_position.z;
  let depth : float = o.sv_position.z;
  return Fragment(float4(color, 1), depth);
}
