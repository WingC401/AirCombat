// ============================================================
// bulletInstancedVS.hlsl
// Vertex shader for instanced drawing.
// Builds the world matrix from per-instance data (I_WORLD0-3) and applies the instance color.
// Author: Chan WingChung
// ============================================================
#include "common.hlsl"

void main(in VS_IN_INSTANCED In, out PS_IN_INSTANCED Out)
{
    // Rebuild the world matrix of the instance
    matrix instanceWorld = matrix(
        In.I_World0,
        In.I_World1,
        In.I_World2,
        In.I_World3
    );
    
    // World -> view -> projection transform
    matrix wvp;
    wvp = mul(instanceWorld, View);
    wvp = mul(wvp, Projection);
    
    // Final position
    Out.Position = mul(In.Position, wvp);
    
    // Texture coordinates
    Out.TexCoord = In.TexCoord;
    
    // Color = vertex color * instance color * material color
    Out.Diffuse = In.Diffuse * In.I_Color * Material.Diffuse;
    
    // Transform the normal (for lighting)
    Out.Normal = mul(In.Normal.xyz, (float3x3)instanceWorld);
    Out.Normal = normalize(Out.Normal);
    
    // World position (if needed)
    Out.WorldPos = mul(In.Position, instanceWorld);
    
    // Death (0 when not used)
    Out.Death = 0.0f;
}
