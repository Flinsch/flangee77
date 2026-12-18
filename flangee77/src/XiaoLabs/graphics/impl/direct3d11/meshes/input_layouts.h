#ifndef XL7_GRAPHICS_IMPL_D3D11_MESHES_INPUTLAYOUTS_H
#define XL7_GRAPHICS_IMPL_D3D11_MESHES_INPUTLAYOUTS_H

#include "../prerequisites.h"

#include "../../shared/meshes/ComposedVertexLayout.h"
#include "../../shared/meshes/VertexBufferBinding.h"

#include <CoreLabs/byte_vector.h>
#include <CoreLabs/byte_view.h>



namespace xl7::graphics::impl::direct3d11::meshes {



/**
 * The key of an input layout that is shared by all vertex buffer combinations of
 * the same layout and all vertex shaders with the same input signature.
 */
struct InputLayoutKey
{
    shared::meshes::ComposedVertexLayout composed_vertex_layout;
    cl7::byte_vector input_signature;

    bool operator==(const InputLayoutKey& rhs) const noexcept;
    size_t hash() const noexcept;
};

/**
 * The key for quickly looking up the input layout for a specific vertex buffer
 * combination and vertex shader.
 */
struct InputLayoutBindingKey
{
    shared::meshes::VertexBufferBinding vertex_buffer_binding;
    resources::ResourceId vertex_shader_id;

    bool operator==(const InputLayoutBindingKey& rhs) const noexcept;
    size_t hash() const noexcept;
};



    /**
     * Extracts the input signature from the specified (compiled) vertex shader
     * bytecode. Returns empty data on failure.
     */
    cl7::byte_vector extract_input_signature(cl7::byte_view bytecode);

    /**
     * Creates a Direct3D 11 input layout of the elements of the specified vertex
     * layout, validated against the specified input signature. The vertex streams
     * correspond to the input slots. Returns NULL on failure.
     */
    wrl::ComPtr<ID3D11InputLayout> create_d3d_input_layout(ID3D11DeviceN* d3d_device, const shared::meshes::ComposedVertexLayout& composed_vertex_layout, cl7::byte_view input_signature);



} // namespace xl7::graphics::impl::direct3d11::meshes



template <>
struct std::hash<xl7::graphics::impl::direct3d11::meshes::InputLayoutKey>
{
    size_t operator()(const xl7::graphics::impl::direct3d11::meshes::InputLayoutKey& key) const noexcept
    {
        return key.hash();
    }
};

template <>
struct std::hash<xl7::graphics::impl::direct3d11::meshes::InputLayoutBindingKey>
{
    size_t operator()(const xl7::graphics::impl::direct3d11::meshes::InputLayoutBindingKey& key) const noexcept
    {
        return key.hash();
    }
};

#endif // XL7_GRAPHICS_IMPL_D3D11_MESHES_INPUTLAYOUTS_H
