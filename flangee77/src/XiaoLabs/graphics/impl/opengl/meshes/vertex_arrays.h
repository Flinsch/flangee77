#ifndef XL7_GRAPHICS_IMPL_OPENGL_MESHES_VERTEXARRAYS_H
#define XL7_GRAPHICS_IMPL_OPENGL_MESHES_VERTEXARRAYS_H

#include "../../shared/meshes/ComposedVertexLayout.h"
#include "../../shared/meshes/VertexBufferBinding.h"

#include "../prerequisites.h"

#include <vector>



namespace xl7::graphics::impl::opengl::meshes {



/**
 * The location of a vertex shader input, identified by its semantic. By
 * convention, the vertex shader inputs are named after the semantic name and
 * index, such as `POSITION0` or `TEXCOORD1` (an omitted index means 0).
 */
struct VertexAttributeLocation
{
    /** The semantic of the vertex shader input. */
    graphics::meshes::VertexLayout::Semantic semantic;
    /** The semantic index of the vertex shader input. */
    unsigned semantic_index;
    /** The location of the vertex shader input. */
    GLuint location;

    bool operator==(const VertexAttributeLocation& other) const = default;
};

/**
 * The vertex attribute locations of a vertex shader, sorted by semantic and
 * semantic index.
 */
using VertexAttributeLocations = std::vector<VertexAttributeLocation>;



/**
 * The key of a vertex array object that is shared by all vertex buffer
 * combinations of the same layout and all vertex shaders with the same
 * attribute locations.
 */
struct VertexArrayLayoutKey
{
    shared::meshes::ComposedVertexLayout composed_vertex_layout;
    VertexAttributeLocations vertex_attribute_locations;

    bool operator==(const VertexArrayLayoutKey& rhs) const noexcept;
    size_t hash() const noexcept;
};

/**
 * The key for quickly looking up the vertex array object for a specific vertex
 * buffer combination and vertex shader.
 */
struct VertexArrayBindingKey
{
    shared::meshes::VertexBufferBinding vertex_buffer_binding;
    resources::ResourceId vertex_shader_id;

    bool operator==(const VertexArrayBindingKey& rhs) const noexcept;
    size_t hash() const noexcept;
};



    /**
     * Determines the vertex attribute locations of the specified (vertex shader)
     * program based on the naming convention of its inputs. Inputs that do not
     * follow the convention are logged and ignored.
     */
    VertexAttributeLocations query_vertex_attribute_locations(GLuint program);

    /**
     * Creates an OpenGL vertex array object that maps the vertex elements of the
     * specified layout to the specified vertex attribute locations. The vertex
     * streams correspond to the binding indices of the vertex array object, the
     * buffers themselves are not part of it. Returns 0 on failure.
     */
    GLuint create_gl_vertex_array(const shared::meshes::ComposedVertexLayout& composed_vertex_layout, const VertexAttributeLocations& vertex_attribute_locations);



} // namespace xl7::graphics::impl::opengl::meshes



template <>
struct std::hash<xl7::graphics::impl::opengl::meshes::VertexArrayLayoutKey>
{
    size_t operator()(const xl7::graphics::impl::opengl::meshes::VertexArrayLayoutKey& key) const noexcept
    {
        return key.hash();
    }
};

template <>
struct std::hash<xl7::graphics::impl::opengl::meshes::VertexArrayBindingKey>
{
    size_t operator()(const xl7::graphics::impl::opengl::meshes::VertexArrayBindingKey& key) const noexcept
    {
        return key.hash();
    }
};

#endif // XL7_GRAPHICS_IMPL_OPENGL_MESHES_VERTEXARRAYS_H
