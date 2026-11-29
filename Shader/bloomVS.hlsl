// ============================================================
// bloomVS.hlsl
// Full-screen quad vertex shader.
// Shared by the post-process passes (bloom, speed lines).
// Author: Chan WingChung
// ============================================================
#include "common.hlsl"

// Draws a quad that covers the whole screen.
// The vertex position is used directly as the screen coordinate (-1 to 1), so no matrix is applied
void main(in VS_IN In, out PS_IN Out)
{
	Out.Position = float4(In.Position.xy, 0.0f, 1.0f);
	Out.TexCoord = In.TexCoord;
	Out.Diffuse = In.Diffuse;
}
