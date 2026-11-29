// ============================================================
// bloomBrightPS.hlsl
// Bloom bright pass (pixel shader).
// Extracts only the parts of the scene brighter than the threshold.
// Author: Chan WingChung
// ============================================================
#include "common.hlsl"

Texture2D		g_Texture : register(t0);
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

// Extract only the bright parts (parts darker than the threshold become black)
void main(in PS_IN In, out float4 outDiffuse : SV_Target)
{
	float3 color = g_Texture.Sample(g_SamplerState, In.TexCoord).rgb;

	// Use the brightest color channel as the brightness
	float brightness = max(color.r, max(color.g, color.b));

	// Keep only the amount above the threshold (the hue is not changed)
	float rate = max(brightness - Threshold, 0.0f) / max(brightness, 0.0001f);

	outDiffuse = float4(color * rate, 1.0f);
}
