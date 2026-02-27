#pragma once
#include <DirectXMath.h>

using namespace DirectX;

namespace SOCRATE
{
	class SCCamera
	{
	public:
		SCCamera();

	public:
		void SetProjectionValue(float fovDegrees, float aspectRatio, float nearZ, float farZ);

		const DirectX::XMMATRIX& GetViewMatrix() const;
		const DirectX::XMMATRIX& GetProjectionMatrix() const;

		const DirectX::XMVECTOR& GetPositionVector() const;
		const DirectX::XMFLOAT3& GetPositionFloat3() const;
		const DirectX::XMVECTOR& GetRotationVector() const;
		const DirectX::XMFLOAT3& GetRotationFloat3() const;

		void SetPosition(const DirectX::XMVECTOR& pos);
		void SetPosition(float x, float y, float z);
		void AdjustPosition(const DirectX::XMVECTOR& pos);
		void AdjustPosition(float x, float y, float z);

		void SetRotation(const DirectX::XMVECTOR& rot);
		void SetRotation(float x, float y, float z);
		void AdjustRotation(const DirectX::XMVECTOR& rot);
		void AdjustRotation(float x, float y, float z);

		void SetLookAtPos(DirectX::XMFLOAT3 lookAtPos);

		const DirectX::XMVECTOR& GetForwardVector();
		const DirectX::XMVECTOR& GetRightVector();
		const DirectX::XMVECTOR& GetBackwardVector();
		const DirectX::XMVECTOR& GetLeftVector();

	private:
		void UpdateViewMatrix();

		float CalculatePitch(DirectX::XMFLOAT3 lookAtPos);
		float CalculateYaw(DirectX::XMFLOAT3 lookAtPos);
		bool XMFloat3Compare(DirectX::XMFLOAT3 inputValue) const;

	private:
		DirectX::XMVECTOR posVector;
		DirectX::XMVECTOR rotVector;
		DirectX::XMFLOAT3 pos;
		DirectX::XMFLOAT3 rot;
		DirectX::XMMATRIX viewMatrix;
		DirectX::XMMATRIX projectionMatrix;

		const DirectX::XMVECTOR DEFAULT_FORWARD_VECTOR = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
		const DirectX::XMVECTOR DEFAULT_UP_VECTOR = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
		const DirectX::XMVECTOR DEFAULT_BACKWARD_VECTOR = XMVectorSet(0.0f, 0.0f, -1.0f, 0.0f);
		const DirectX::XMVECTOR DEFAULT_LEFT_VECTOR = XMVectorSet(-1.0f, 0.0f, 0.0f, 0.0f);
		const DirectX::XMVECTOR DEFAULT_RIGHT_VECTOR = XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);

		DirectX::XMVECTOR vec_forward;
		DirectX::XMVECTOR vec_left;
		DirectX::XMVECTOR vec_right;
		DirectX::XMVECTOR vec_backward;
	};
}



