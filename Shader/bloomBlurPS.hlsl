// ============================================================
// bloomBlurPS.hlsl
// Bloom blur pass (pixel shader).
// Blurs the bright image in one direction with a 9-tap Gaussian.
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

// Weights of the center and 4 samples on each side (sum is 1, smaller farther from the center)
static const float BLUR_WEIGHT[5] = { 0.227027f, 0.194594f, 0.121622f, 0.054054f, 0.016216f };

// Sample with texture coordinates clamped inside the screen
// (otherwise the color of the opposite edge would bleed in)
float3 SampleColor(float2 texCoord)
{
	return g_Texture.Sample(g_SamplerState, clamp(texCoord, 0.002f, 0.998f)).rgb;
}

// Blur in one direction (the direction of BlurStep selects horizontal or vertical)
void main(in PS_IN In, out float4 outDiffuse : SV_Target)
{
	float3 color = SampleColor(In.TexCoord) * BLUR_WEIGHT[0];

	[unroll]
	for (int i = 1; i < 5; i++)
	{
		float2 offset = BlurStep * (float)i;
		color += SampleColor(In.TexCoord + offset) * BLUR_WEIGHT[i];
		color += SampleColor(In.TexCoord - offset) * BLUR_WEIGHT[i];
	}

	outDiffuse = float4(color, 1.0f);
}
