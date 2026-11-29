// ============================================================
// bloomCompositePS.hlsl
// Bloom composite pass (pixel shader).
// Adds the blurred glow to the scene and applies the monochrome effect.
// Author: Chan WingChung
// ============================================================
#include "common.hlsl"

// Original scene and the blurred glow
Texture2D		g_SceneTexture : register(t0);
Texture2D		g_BloomTexture : register(t1);
SamplerState	g_SamplerState : register(s0);

// Values passed from the BLOOM class (same layout as BLOOM_PARAM in Bloom.cpp)
cbuffer BloomParam : register(b6)
{
	// Step to the neighboring sample when blurring (in texture coordinates)
	float2 BlurStep;
	// Only parts brighter than this value glow
	float Threshold;
	// Strength of the glow added to the scene
	float Intensity;
	// Monochrome rate (0: original color, 1: fully monochrome). Used only in the final composite
	float Monochrome;
	float3 Dummy;
}

// Add the blurred glow to the original scene, then convert to monochrome by the given rate
void main(in PS_IN In, out float4 outDiffuse : SV_Target)
{
	float3 scene = g_SceneTexture.Sample(g_SamplerState, In.TexCoord).rgb;
	float3 bloom = g_BloomTexture.Sample(g_SamplerState, clamp(In.TexCoord, 0.002f, 0.998f)).rgb;

	float3 color = scene + bloom * Intensity;

	// Convert to monochrome (luminance weighted for red, green and blue to match human vision)
	float gray = dot(color, float3(0.299f, 0.587f, 0.114f));
	color = lerp(color, float3(gray, gray, gray), saturate(Monochrome));

	outDiffuse = float4(color, 1.0f);
}
