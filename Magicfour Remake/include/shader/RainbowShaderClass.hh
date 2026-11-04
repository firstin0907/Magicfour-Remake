#pragma once

#include "ShaderClass.hh"

#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <wrl.h>

#include <fstream>
#include <unordered_map>
#include <vector>

class D3DClass;
class ModelClass;

class RainbowShaderClass : public ShaderClass
{
private:
	template<typename T>
	using ComPtr = Microsoft::WRL::ComPtr<T>;

	using XMMATRIX = DirectX::XMMATRIX;
	using XMFLOAT3 = DirectX::XMFLOAT3;
	using XMFLOAT4 = DirectX::XMFLOAT4;

	struct MatrixBufferType
	{
		XMMATRIX mvp; // world * view * projection matrix
		XMMATRIX world_tr_inv;
	};

	struct LightBufferType
	{
		XMFLOAT4 diffuse_color;
		XMFLOAT3 light_direction;
		float padding;  // Added extra padding so structure is a multiple of 16 for CreateBuffer function requirements.
	};

    struct TimeBufferType
    {
        float seconds;
        XMFLOAT3 padding; // Added extra padding so structure is a multiple of 16 for CreateBuffer function requirements.
    };

public:
	RainbowShaderClass(ID3D11Device* device, ID3D11DeviceContext* device_context, HWND hwnd);
	RainbowShaderClass(const RainbowShaderClass&) = delete;
	~RainbowShaderClass();

	void PushRenderQueue(std::shared_ptr<ModelClass> model, XMMATRIX world_matrix);
	void PushRenderQueue(std::shared_ptr<ModelClass> model, XMMATRIX world_matrix,
		ID3D11ShaderResourceView* texture);

	/// @brief Enable the shader for rendering a frame. This function sets the shader parameters.
	void EnableShaderForFrame(const XMMATRIX& vp_matrix, XMFLOAT3 light_direction, XMFLOAT4 diffuse_color, float seconds);
	
	void ProcessRenderQueue(ID3D11DeviceContext* device_context);

private:
	void InitializeShader(ID3D11Device* device, ID3D11DeviceContext* device_context, HWND hwnd,
		const WCHAR* vs_filename, const WCHAR* ps_filename);

	void SetShaderParameters(ID3D11DeviceContext* device_context,
		XMMATRIX, XMMATRIX, ID3D11ShaderResourceView*, XMFLOAT3, XMFLOAT4, float seconds);

	void RenderShader(ID3D11DeviceContext* device_context, int index_count, int index_start = 0);

private:
	ComPtr<ID3D11SamplerState>	sample_state_;
	ComPtr<ID3D11Buffer>		matrix_buffer_;
	ComPtr<ID3D11Buffer>		light_buffer_;
    ComPtr<ID3D11Buffer>		time_buffer_;
	
	struct RenderCommand
	{
		std::shared_ptr<ModelClass>	model;
		XMMATRIX						world_matrix;
		ID3D11ShaderResourceView*		texture;
	};

	std::unordered_map<std::shared_ptr<ModelClass>, std::vector<RenderCommand> > render_queue_;

	
	struct RenderConstant
	{
		XMMATRIX	vp_matrix;
		XMFLOAT3 	light_direction;
		XMFLOAT4 	diffuse_color;
		float		seconds;
	};
	bool enabled_for_frame_ = false;
	RenderConstant render_constant_;
};