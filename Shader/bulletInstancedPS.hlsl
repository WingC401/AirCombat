// ============================================================
// bulletInstancedPS.hlsl
// Pixel shader for instanced drawing.
// Used by bullets and billboards (smoke, flare, flare trail).
// Author: Chan WingChung
// ============================================================
#include "common.hlsl"

Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

float4 main(in PS_IN_INSTANCED In) : SV_Target
{
    float4 color = In.Diffuse;
    
    // When the texture is enabled
    if (Material.TextureEnable)
    {
        color *= g_Texture.Sample(g_Sampler, In.TexCoord);
    }
    
    // Simple lighting (optional)
    if (Light.Enable)
    {
        float3 lightDir = normalize(-Light.Direction.xyz);
        float diffuse = max(dot(In.Normal, lightDir), 0.0f);
        
        // Ambient + diffuse
        float3 lighting = Light.Ambient.rgb + Light.Diffuse.rgb * diffuse;
        color.rgb *= lighting;
    }
    
    return color;
}
