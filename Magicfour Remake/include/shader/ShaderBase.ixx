module;

#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl.h>
#include <vector>
#include <fstream>

#include "core/GameException.hh"

export module ShaderModule;

Microsoft::WRL::ComPtr<ID3D10Blob> CompileShaderFromFile(
    const WCHAR* filename, const char* entry_point, const char* shader_model)
{
    Microsoft::WRL::ComPtr<ID3D10Blob> shader_buffer;
    Microsoft::WRL::ComPtr<ID3D10Blob> error_message;

    HRESULT result = D3DCompileFromFile(filename, NULL, NULL, entry_point, shader_model,
        D3D10_SHADER_ENABLE_STRICTNESS, 0, shader_buffer.GetAddressOf(), error_message.GetAddressOf());

    if (FAILED(result))
    {
        if (error_message)
        {
            OutputDebugStringA((char*)error_message->GetBufferPointer());
        }
        throw GAME_EXCEPTION(L"Failed to compile shader.");
    }

    return shader_buffer;
}

export class ShaderClass
{
public:
    template<typename T>
    using ComPtr = Microsoft::WRL::ComPtr<T>;

    using InputDescVector = std::vector<D3D11_INPUT_ELEMENT_DESC>;

public:
    ShaderClass() = default;
    ShaderClass(ID3D11Device* device, const WCHAR* vs_filename, const WCHAR* ps_filename,
        std::vector<D3D11_INPUT_ELEMENT_DESC> polygon_layout)
    {
        CreateShaderObject(device, nullptr, 0, vs_filename, ps_filename, polygon_layout);
    }

    virtual ~ShaderClass() = default;

public:
    static constexpr InputDescVector CreateInputDescriptor(const size_t size)
    {
		InputDescVector polygon_layout(size);
        for(auto& element : polygon_layout)
        {
            // These will need to be set by the user of this function, as it depends on the specific shader and vertex structure being used.
			element.SemanticName = nullptr; 
            element.SemanticIndex = 0;

            // Default format
            element.Format = DXGI_FORMAT_UNKNOWN;
            element.InputSlot = 0;
            element.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
            element.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            element.InstanceDataStepRate = 0;
		}
		polygon_layout[0].AlignedByteOffset = 0; // Ensure the first element starts at offset 0

		return polygon_layout;
    }

public:
    template<typename T>
    static ID3D11Buffer* CreateBasicConstantBuffer(ID3D11Device* device)
    {
        ID3D11Buffer* buffer;

        D3D11_BUFFER_DESC constantBufferDesc = {
            .ByteWidth = sizeof(T),
            .Usage = D3D11_USAGE_DYNAMIC,
            .BindFlags = D3D11_BIND_CONSTANT_BUFFER,
            .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
            .MiscFlags = 0,
            .StructureByteStride = 0
        };

        HRESULT result = device->CreateBuffer(&constantBufferDesc, NULL, &buffer);
        if (FAILED(result)) return nullptr;
        else return buffer;
    }

    static ID3D11SamplerState* CreateSamplerState(ID3D11Device* device,
        D3D11_TEXTURE_ADDRESS_MODE mode = D3D11_TEXTURE_ADDRESS_WRAP)
    {
        ID3D11SamplerState* sampler_state;
        const D3D11_SAMPLER_DESC sampler_desc = {
            .Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR,
            .AddressU = mode,
            .AddressV = mode,
            .AddressW = mode,
            .MipLODBias = 0.0f,
            .MaxAnisotropy = 1,
            .ComparisonFunc = D3D11_COMPARISON_ALWAYS,
            .BorderColor = { 0, 0, 0, 0 },
            .MinLOD = 0,
            .MaxLOD = D3D11_FLOAT32_MAX
        };

        HRESULT result = device->CreateSamplerState(&sampler_desc, &sampler_state);
        if (FAILED(result)) throw GAME_EXCEPTION(L"Failed to create sampler state.");

        return sampler_state;
    }

protected:
    void CreateShaderObject(ID3D11Device* device, ID3D11DeviceContext* device_context, HWND hwnd,
        const WCHAR* vs_filename, const WCHAR* ps_filename,
        std::vector<D3D11_INPUT_ELEMENT_DESC> polygon_layout)
    {
        HRESULT result;

        auto vs_buffer = CompileShaderFromFile(vs_filename, "vsMain", "vs_5_0");
        auto ps_buffer = CompileShaderFromFile(ps_filename, "psMain", "ps_5_0");
        
        result = device->CreateVertexShader(vs_buffer->GetBufferPointer(),
            vs_buffer->GetBufferSize(), NULL, vertex_shader_.GetAddressOf());
        if (FAILED(result)) throw GAME_EXCEPTION(L"Could not initialize the shader object.");

        result = device->CreatePixelShader(ps_buffer->GetBufferPointer(),
            ps_buffer->GetBufferSize(), NULL, pixel_shader_.GetAddressOf());
        if (FAILED(result)) throw GAME_EXCEPTION(L"Could not initialize the shader object.");

        result = device->CreateInputLayout(polygon_layout.data(), polygon_layout.size(),
            vs_buffer->GetBufferPointer(), vs_buffer->GetBufferSize(),
            input_layout_.GetAddressOf());
        if (FAILED(result)) throw GAME_EXCEPTION(L"Could not initialize the shader object.");
    }


    void SetShader(ID3D11DeviceContext* device_context)
    {
        device_context->IASetInputLayout(input_layout_.Get());
        device_context->VSSetShader(vertex_shader_.Get(), NULL, 0);
        device_context->PSSetShader(pixel_shader_.Get(), NULL, 0);
    }

    void OutputShaderErrorMessage(ID3D10Blob* error_message, HWND hwnd, const WCHAR* shader_filename)
    {
        std::ofstream fout("shader-error.txt");
        char* compileErrors = static_cast<char*>(error_message->GetBufferPointer());
        size_t bufferSize = error_message->GetBufferSize();

        for (size_t i = 0; i < bufferSize; i++) fout << compileErrors[i];

        MessageBox(hwnd, L"Error compiling shader. Check shader-error.txt for message.", shader_filename, MB_OK);
    }

protected:
    ComPtr<ID3D11VertexShader>  vertex_shader_;
    ComPtr<ID3D11PixelShader>   pixel_shader_;
    ComPtr<ID3D11InputLayout>   input_layout_;
};
