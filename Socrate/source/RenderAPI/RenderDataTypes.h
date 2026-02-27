#pragma once
#include "pch.h"

namespace SOCRATE
{
	namespace RENDERTYPE
	{
		struct Light
		{
			DirectX::XMFLOAT3 position { 0.0f, 0.0f, 0.f };
			float strenght = 0.0f;
			DirectX::XMFLOAT3 direction { 0.0f, 0.0f, 0.f };
			float padding = 0.0f;
			DirectX::XMFLOAT4 color {1.0f, 1.0f, 1.0f, 1.0f};
		};

		struct Vertex
		{
			DirectX::XMFLOAT3 position { 0.0f, 0.0f, 0.f };
			DirectX::XMFLOAT3 normal{ 0.0f, 0.0f, 0.f };
		};

		struct  MaterialCellShader
		{
			DirectX::XMFLOAT4 diffuse{ 0.0f, 0.0f, 0.0f, 1.0f };
		};

		struct ObjectData
		{
			DirectX::XMMATRIX transform = DirectX::XMMatrixIdentity();
		};

		struct  PassData
		{
			DirectX::XMMATRIX viewProject = DirectX::XMMatrixIdentity();
			Light sceneLight;
		};
	}
}