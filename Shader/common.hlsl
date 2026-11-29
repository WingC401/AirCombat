// ============================================================
// common.hlsl
// Common definitions shared by all shaders.
// Constant buffers (world / view / projection / material / light) and vertex structures.
// Author: Chan WingChung
// ============================================================
cbuffer WorldBuffer : register(b0)
{
	matrix World;
}
cbuffer ViewBuffer : register(b1)
{
	matrix View;
}
cbuffer ProjectionBuffer : register(b2)
{
	matrix Projection;
}




struct MATERIAL
{
	float4 Ambient;
	float4 Diffuse;
	float4 Specular;
	float4 Emission;
	float Shininess;
	bool TextureEnable;
	float2 Dummy;
};

cbuffer MaterialBuffer : register(b3)
{
	MATERIAL Material;
}




struct LIGHT
{
	bool Enable;
	bool3 Dummy;
	float4 Direction;
	float4 Diffuse;
	float4 Ambient;
};

cbuffer LightBuffer : register(b4)
{
	LIGHT Light;
}





struct VS_IN
{
	float4 Position		: POSITION0;
	float4 Normal		: NORMAL0;
	float4 Diffuse		: COLOR0;
	float2 TexCoord		: TEXCOORD0;
};


struct PS_IN
{
	float4 Position		: SV_POSITION;
	float4 Diffuse		: COLOR0;
	float2 TexCoord		: TEXCOORD0;
};

// Input structure for instancing
struct VS_IN_INSTANCED
{
    float4 Position : POSITION0;
    float4 Normal : NORMAL0;
    float4 Diffuse : COLOR0;
    float2 TexCoord : TEXCOORD0;
    
    float4 I_World0 : I_WORLD0;
    float4 I_World1 : I_WORLD1;
    float4 I_World2 : I_WORLD2;
    float4 I_World3 : I_WORLD3;
    float4 I_Color : I_COLOR;
    
    uint InstanceID : SV_InstanceID;
};

struct PS_IN_INSTANCED
{
	float4 Position		: SV_POSITION;
	float4 Diffuse		: COLOR0;
	float2 TexCoord		: TEXCOORD0;
    float Death			: DEATH0;
	
    float3 Normal		: NORMAL0;
    float3 WorldPos		: TEXCOORD1;
};
