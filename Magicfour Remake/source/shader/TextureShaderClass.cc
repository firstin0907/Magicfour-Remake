#include "shader/TextureShaderClass.hh"

#include "core/GameException.hh"
#include "graphics/ModelClass.hh"

TextureShaderClass::TextureShaderClass(HWND hwnd)
{
	// Initialize the vertex and pixel shaders.
	InitializeShader(hwnd, L"shader/texture.vs", L"shader/texture.ps");
}

constexpr ShaderClass::InputDescVector TextureShaderClass::GetInputDescriptor()
{
  	auto polygon_layout = ShaderClass::CreateInputDescriptor(2);

	polygon_layout[0].SemanticName = "POSITION";
	polygon_layout[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	polygon_layout[0].AlignedByteOffset = 0;

	polygon_layout[1].SemanticName = "TEXCOORD";
	polygon_layout[1].Format = DXGI_FORMAT_R32G32_FLOAT;
	polygon_layout[1].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;

	return polygon_layout;
}



void TextureShaderClass::Render(ID3D11DeviceContext* device_context, class ModelClass* model,
	XMMATRIX world_matrix, XMMATRIX vp_matrix, ID3D11ShaderResourceView* texture)
{
	SetShaderParameters(world_matrix, vp_matrix, texture);
	RenderShader(model->GetIndexCount(), 0);
}

void TextureShaderClass::InitializeShader(HWND hwnd,
	const WCHAR* vs_filename, const WCHAR* ps_filename)
{
	CreateShaderObject(hwnd, vs_filename, ps_filename, GetInputDescriptor());

	// Create the texture sampler state.
	sample_state_ = CreateSamplerState();

	// cbuffer(constant buffer)
	matrix_buffer_ = CreateBasicConstantBuffer<MatrixBufferType>();
	if (!matrix_buffer_) throw GAME_EXCEPTION(L"Failed to create matrix buffer");
}

void TextureShaderClass::SetShaderParameters(ID3D11DeviceContext* device_context,
	XMMATRIX world_matrix, XMMATRIX vp_matrix, ID3D11ShaderResourceView* texture)
{
	HRESULT result;
	D3D11_MAPPED_SUBRESOURCE mappedResource;

	// Lock Matrix Buffer
	// (����������[ex) �����Ӹ���] ������ �ֵ鿡�Ը� Map, Unmap�� ����
	// �װ� �ƴϸ� UpdateSubresource�� ���(at. 5[texture])
	result = device_context_->Map(matrix_buffer_.Get(), 0, D3D11_MAP_WRITE_DISCARD,
		0, &mappedResource);
	if (FAILED(result)) throw GAME_EXCEPTION(L"Failed to lock matrix buffer to set shader parameter.");

	auto dataPtr = static_cast<MatrixBufferType*>(mappedResource.pData);

	dataPtr->mvp = XMMatrixTranspose(world_matrix * vp_matrix);

	// Unlock the constant buffer.
	device_context_->Unmap(matrix_buffer_.Get(), 0);

	// position of cbuffer in shader?
	unsigned int bufferNumber = 0;
	device_context_->VSSetConstantBuffers(bufferNumber, 1, matrix_buffer_.GetAddressOf());

	// Set shader texture resource in the pixel shader.
	device_context_->PSSetShaderResources(0, 1, &texture);
}

void TextureShaderClass::RenderShader(ID3D11DeviceContext* device_context, int indexCount, int index_start)
{
	// Set the sampler state in the pixel shader.
	device_context_->PSSetSamplers(0, 1, sample_state_.GetAddressOf());

	// Render the triangle.
	device_context_->DrawIndexed(indexCount, index_start, 0);
}