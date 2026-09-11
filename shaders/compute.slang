struct GradientPushCst{
    float4 top_color, bottom_color;
}

[[vk_push_constant]]
uint32_t push_cst;

[[vk::binding(0)]]
RWTexture2D out_text;

[shader("compute")]
[numthreads(32,32,1)]
func gradientCompute(uint3 threadId : SV_DispatchThreadID) {
    let text_coord = threadId.xy;
    var text_dim : uint2;
    var _lvl_nb : uint;
    out_text.GetDimensions(0,text_dim.x, text_dim.y, _lvl_nb );

    let top_color = float4(1,0,0,1);
    let bottom_color = float4(0,0,1,1);


    if(all(text_coord < text_dim) ){
        let blend = float((text_coord.y + push_cst) % text_dim.y) / text_dim.y;
        out_text[text_coord] = lerp(top_color, bottom_color, blend);
    }else{
        //DO NOTHING
    }
} 

[shader("compute")]
[numthreads(1,1,1)]
func dummy(){}