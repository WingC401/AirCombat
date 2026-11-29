// ============================================================
// motionBlurPS.hlsl
// Speed line pass (pixel shader).
// Draws radial lines on the outer part of the screen and blurs the image along them.
// Author: Chan WingChung
// ============================================================
#include "common.hlsl"

// Speed lines: draws lines flowing outward from the center on the outer part of the screen.
// Only on the lines, the image is shifted outward and blurred (elsewhere the image is unchanged)

// Scene (image after bloom)
Texture2D		g_SceneTexture : register(t0);
SamplerState	g_SamplerState : register(s0);

// Values passed from the MOTION_BLUR class (same layout as MOTION_BLUR_PARAM in MotionBlur.cpp)
cbuffer MotionBlurParam : register(b5)
{
	// Point where the lines converge (texture coordinates, screen center is 0.5, 0.5)
	float2 Center;
	// Overall strength (0: off, up to 1)
	float Power;
	// Elapsed time (seconds)
	float Time;

	// Number of cells around the full circle (one cell is the slot for one line)
	float LineCount;
	// Rate of cells that have a line (0 to 1)
	float LineDensity;
	// Amount the image is shifted outward on a line (texture coordinates)
	float Distortion;
	// Nothing is drawn within this distance from the convergence point (screen height = 1)
	float MaskSize;

	// From there, the lines fade in over this distance
	float MaskEdge;
	// Aspect ratio of the screen (width / height)
	float Aspect;
	// How often the line layout changes (times per second)
	float AnimationSpeed;
	float Dummy;
}

// Number of samples taken when blurring
static const int SAMPLE_COUNT = 8;

// Makes a pseudo-random number in [0, 1) from two numbers (same input always gives the same result)
float Hash(float2 value)
{
	return frac(sin(dot(value, float2(127.1f, 311.7f))) * 43758.5453f);
}

void PSMain(in PS_IN In, out float4 outDiffuse : SV_Target)
{
	float2 uv = In.TexCoord;

	// Direction and distance of this pixel seen from the convergence point
	// (the screen is wide, so x is stretched before measuring; otherwise the clear area would become a wide ellipse)
	float2 toPixel = uv - Center;
	float2 scaled = float2(toPixel.x * Aspect, toPixel.y);
	float radius = length(scaled);
	float angle = atan2(scaled.y, scaled.x);

	// Change the line layout at a fixed interval (it switches frame by frame, which looks like flowing).
	// Wrap the value so the math stays precise even after a long time
	float tick = fmod(floor(Time * AnimationSpeed), 256.0f);

	// On every change, rotate all cells by a random angle (so the lines do not always appear at the same place)
	float turn = Hash(float2(tick, 7.0f));

	// Divide the circle into LineCount cells and find which cell this pixel is in, and where inside the cell
	float cell = (angle / 6.2831853f + 0.5f + turn) * LineCount;
	float cellIndex = fmod(floor(cell), LineCount);
	float cellPosition = frac(cell);

	// Whether this cell has a line (appears at the rate of LineDensity)
	float hasLine = step(1.0f - LineDensity, Hash(float2(cellIndex, tick)));
	// Width of the line and its position inside the cell (both change per cell and per switch)
	float lineWidth = lerp(0.1f, 0.3f, Hash(float2(cellIndex + 17.0f, tick + 3.0f)));
	float lineCenter = lerp(0.3f, 0.7f, Hash(float2(cellIndex + 31.0f, tick + 11.0f)));

	// Strongest at the center of the line, weaker toward its edges
	float lineRate = hasLine * saturate(1.0f - abs(cellPosition - lineCenter) / lineWidth);

	// Nothing near the convergence point (fades in toward the outside)
	float maskRate = smoothstep(MaskSize, MaskSize + MaskEdge, radius);

	float intensity = lineRate * maskRate * saturate(Power);

	// Only on the lines, make the image flow outward:
	// sample the image while stepping toward the convergence point and average (zero shift keeps the original image)
	float2 direction = toPixel / max(length(toPixel), 0.0001f);
	float2 sampleShift = direction * (Distortion * intensity / SAMPLE_COUNT);

	float3 color = float3(0.0f, 0.0f, 0.0f);
	for (int i = 0; i < SAMPLE_COUNT; i++)
	{
		color += g_SceneTexture.SampleLevel(g_SamplerState, saturate(uv - sampleShift * i), 0).rgb;
	}
	color /= SAMPLE_COUNT;

	outDiffuse = float4(color, 1.0f);
}
