struct PS_INPUT
{
    float4 position : SV_Position;
    float3 normal : NORMAL;
};

struct MaterialData
{
    float4 diffuse;
};

struct LightData
{
    float3 position;
    float strenght;
    float3 direction;
    float padding;
    float4 color;
};

struct PassData
{
    float4x4 viewproj;
    LightData light;
};

ConstantBuffer<PassData> gPassData : register(b0);
ConstantBuffer<MaterialData> gMaterialData : register(b2);

float4 main(PS_INPUT input) : SV_Target
{
    float3 normal = normalize(input.normal);
    float3 lightDir = normalize(gPassData.light.direction);
    float nDotL = max(0.0f, dot(lightDir, normal));
    
    //float intensity;
    //float4 color;
    
    //intensity = dot(lightDir, normal);

    float4 ambientLighting = dot(gPassData.light.color, gPassData.light.strenght) * nDotL;
    float4 finalColor = gMaterialData.diffuse * ambientLighting;
    
    return finalColor; //gMaterialData.diffuse; // * nDotL;

}