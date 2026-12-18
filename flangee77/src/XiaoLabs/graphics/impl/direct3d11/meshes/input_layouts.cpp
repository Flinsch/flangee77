#include "input_layouts.h"

#include "../errors.h"

#include <CoreLabs/bits.h>
#include <CoreLabs/logging.h>

#include <d3dcompiler.h>

#include <vector>



namespace xl7::graphics::impl::direct3d11::meshes {



namespace {

    using Semantic = graphics::meshes::VertexLayout::Semantic;
    using DataType = graphics::meshes::VertexLayout::DataType;

    LPCSTR _d3d_semantic_name_from(Semantic semantic)
    {
        switch (semantic)
        {
        case Semantic::POSITION:       return "POSITION";
        case Semantic::POSITIONT:      return "POSITIONT";
        case Semantic::NORMAL:         return "NORMAL";
        case Semantic::TANGENT:        return "TANGENT";
        case Semantic::BINORMAL:       return "BINORMAL";
        case Semantic::COLOR:          return "COLOR";
        case Semantic::TEXCOORD:       return "TEXCOORD";
        case Semantic::BLENDINDICES:   return "BLENDINDICES";
        case Semantic::BLENDWEIGHT:    return "BLENDWEIGHT";
        case Semantic::PSIZE:          return "PSIZE";
        default:
            assert(false);
        }

        return "";
    }

    DXGI_FORMAT _dxgi_format_from(DataType data_type)
    {
        switch (data_type)
        {
        case DataType::FLOAT1:     return DXGI_FORMAT_R32_FLOAT;
        case DataType::FLOAT2:     return DXGI_FORMAT_R32G32_FLOAT;
        case DataType::FLOAT3:     return DXGI_FORMAT_R32G32B32_FLOAT;
        case DataType::FLOAT4:     return DXGI_FORMAT_R32G32B32A32_FLOAT;
        case DataType::COLOR:      return DXGI_FORMAT_B8G8R8A8_UNORM; // Corresponds to D3DCOLOR/D3DFMT_A8R8G8B8 of Direct3D 9.
        case DataType::UBYTE4:     return DXGI_FORMAT_R8G8B8A8_UINT;
        default:
            assert(false);
        }

        return DXGI_FORMAT_UNKNOWN;
    }

} // namespace



    bool InputLayoutKey::operator==(const InputLayoutKey& rhs) const noexcept
    {
        return composed_vertex_layout == rhs.composed_vertex_layout && input_signature == rhs.input_signature;
    }

    size_t InputLayoutKey::hash() const noexcept
    {
        size_t hash = composed_vertex_layout.hash();
        for (const std::byte byte : input_signature)
            cl7::bits::hash_combine(hash, static_cast<size_t>(byte));
        return hash;
    }

    bool InputLayoutBindingKey::operator==(const InputLayoutBindingKey& rhs) const noexcept
    {
        return vertex_buffer_binding == rhs.vertex_buffer_binding && vertex_shader_id == rhs.vertex_shader_id;
    }

    size_t InputLayoutBindingKey::hash() const noexcept
    {
        size_t hash = vertex_buffer_binding.hash();
        cl7::bits::hash_combine(hash, vertex_shader_id.hash());
        return hash;
    }



    /**
     * Extracts the input signature from the specified (compiled) vertex shader
     * bytecode. Returns empty data on failure.
     */
    cl7::byte_vector extract_input_signature(cl7::byte_view bytecode)
    {
        wrl::ComPtr<ID3DBlob> d3d_blob;
        HRESULT hresult = ::D3DGetInputSignatureBlob(bytecode.data(), bytecode.size(), &d3d_blob);
        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d11_result(hresult, u8"::D3DGetInputSignatureBlob"));
            return {};
        }

        cl7::byte_vector input_signature(d3d_blob->GetBufferSize());
        std::memcpy(input_signature.data(), d3d_blob->GetBufferPointer(), input_signature.size());
        return input_signature;
    }

    /**
     * Creates a Direct3D 11 input layout of the elements of the specified vertex
     * layout, validated against the specified input signature. The vertex streams
     * correspond to the input slots. Returns NULL on failure.
     */
    wrl::ComPtr<ID3D11InputLayout> create_d3d_input_layout(ID3D11DeviceN* d3d_device, const shared::meshes::ComposedVertexLayout& composed_vertex_layout, cl7::byte_view input_signature)
    {
        std::vector<D3D11_INPUT_ELEMENT_DESC> d3d_input_element_descs;
        for (unsigned stream_index = 0; stream_index < composed_vertex_layout.stream_count; ++stream_index)
        {
            unsigned offset = 0;

            for (const auto& element : composed_vertex_layout.vertex_layouts[stream_index].elements)
            {
                D3D11_INPUT_ELEMENT_DESC d3d_input_element_desc;
                d3d_input_element_desc.SemanticName = _d3d_semantic_name_from(element.semantic);
                d3d_input_element_desc.SemanticIndex = element.semantic_index;
                d3d_input_element_desc.Format = _dxgi_format_from(element.data_type);
                d3d_input_element_desc.InputSlot = stream_index;
                d3d_input_element_desc.AlignedByteOffset = offset;
                d3d_input_element_desc.InputSlotClass = composed_vertex_layout.instance_data_step_rates[stream_index] > 0 ? D3D11_INPUT_PER_INSTANCE_DATA : D3D11_INPUT_PER_VERTEX_DATA;
                d3d_input_element_desc.InstanceDataStepRate = composed_vertex_layout.instance_data_step_rates[stream_index];

                d3d_input_element_descs.push_back(d3d_input_element_desc);

                offset += static_cast<unsigned>(element.get_size());
            } // for each vertex element
        } // for each vertex stream

        wrl::ComPtr<ID3D11InputLayout> d3d_input_layout;
        HRESULT hresult = d3d_device->CreateInputLayout(
            d3d_input_element_descs.data(),
            static_cast<unsigned>(d3d_input_element_descs.size()),
            input_signature.data(),
            input_signature.size(),
            &d3d_input_layout);

        if (FAILED(hresult))
        {
            LOG_ERROR(errors::d3d11_result(hresult, u8"ID3D11Device::CreateInputLayout"));
            return nullptr;
        }

        return d3d_input_layout;
    }



} // namespace xl7::graphics::impl::direct3d11::meshes
