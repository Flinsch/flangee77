#include "vertex_arrays.h"

#include <CoreLabs/bits.h>
#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>

#include <algorithm>



namespace xl7::graphics::impl::opengl::meshes {



namespace {

    using Semantic = graphics::meshes::VertexLayout::Semantic;
    using DataType = graphics::meshes::VertexLayout::DataType;

    struct SemanticName
    {
        cl7::astring_view name;
        Semantic semantic;
    };

    constexpr SemanticName SEMANTIC_NAMES[] = {
        {.name = "POSITION", .semantic = Semantic::POSITION},
        {.name = "POSITIONT", .semantic = Semantic::POSITIONT},
        {.name = "NORMAL", .semantic = Semantic::NORMAL},
        {.name = "TANGENT", .semantic = Semantic::TANGENT},
        {.name = "BINORMAL", .semantic = Semantic::BINORMAL},
        {.name = "COLOR", .semantic = Semantic::COLOR},
        {.name = "TEXCOORD", .semantic = Semantic::TEXCOORD},
        {.name = "BLENDINDICES", .semantic = Semantic::BLENDINDICES},
        {.name = "BLENDWEIGHT", .semantic = Semantic::BLENDWEIGHT},
        {.name = "PSIZE", .semantic = Semantic::PSIZE},
    };

    /**
     * Splits the given input name into semantic and semantic index. Returns false
     * if the name does not follow the naming convention.
     */
    bool _parse_semantic(cl7::astring_view input_name, Semantic& semantic, unsigned& semantic_index)
    {
        size_t digits_pos = input_name.size();
        while (digits_pos > 0 && input_name[digits_pos - 1] >= '0' && input_name[digits_pos - 1] <= '9')
            --digits_pos;

        const cl7::astring_view name = input_name.substr(0, digits_pos);
        const cl7::astring_view digits = input_name.substr(digits_pos);
        if (digits.size() > 3)
            return false;

        for (const auto& semantic_name : SEMANTIC_NAMES)
        {
            if (semantic_name.name != name)
                continue;

            semantic = semantic_name.semantic;
            semantic_index = 0;
            for (const char digit : digits)
                semantic_index = semantic_index * 10 + static_cast<unsigned>(digit - '0');
            return true;
        }

        return false;
    }

    cl7::u8string _semantic_to_string(Semantic semantic, unsigned semantic_index)
    {
        for (const auto& semantic_name : SEMANTIC_NAMES)
            if (semantic_name.semantic == semantic)
                return cl7::text::codec::to_utf8(semantic_name.name) + cl7::text::codec::to_utf8(std::to_string(semantic_index));

        assert(false);
        return {};
    }

    void _set_attrib_format(GLuint vertex_array, GLuint location, DataType data_type, GLuint offset)
    {
        switch (data_type)
        {
        case DataType::FLOAT1:  glVertexArrayAttribFormat(vertex_array, location, 1, GL_FLOAT, GL_FALSE, offset); break;
        case DataType::FLOAT2:  glVertexArrayAttribFormat(vertex_array, location, 2, GL_FLOAT, GL_FALSE, offset); break;
        case DataType::FLOAT3:  glVertexArrayAttribFormat(vertex_array, location, 3, GL_FLOAT, GL_FALSE, offset); break;
        case DataType::FLOAT4:  glVertexArrayAttribFormat(vertex_array, location, 4, GL_FLOAT, GL_FALSE, offset); break;
        // Corresponds to D3DCOLOR of Direct3D 9 and DXGI_FORMAT_B8G8R8A8_UNORM of
        // Direct3D 11: the size GL_BGRA swizzles the components accordingly.
        case DataType::COLOR:   glVertexArrayAttribFormat(vertex_array, location, static_cast<GLint>(GL_BGRA), GL_UNSIGNED_BYTE, GL_TRUE, offset); break;
        // Corresponds to DXGI_FORMAT_R8G8B8A8_UINT of Direct3D 11 (uvec4 in GLSL).
        case DataType::UBYTE4:  glVertexArrayAttribIFormat(vertex_array, location, 4, GL_UNSIGNED_BYTE, offset); break;
        default:
            assert(false);
        }
    }

} // namespace



    bool VertexArrayLayoutKey::operator==(const VertexArrayLayoutKey& rhs) const noexcept
    {
        return composed_vertex_layout == rhs.composed_vertex_layout && vertex_attribute_locations == rhs.vertex_attribute_locations;
    }

    size_t VertexArrayLayoutKey::hash() const noexcept
    {
        size_t hash = composed_vertex_layout.hash();
        for (const auto& vertex_attribute_location : vertex_attribute_locations)
        {
            cl7::bits::hash_combine(hash, static_cast<size_t>(vertex_attribute_location.semantic));
            cl7::bits::hash_combine(hash, static_cast<size_t>(vertex_attribute_location.semantic_index));
            cl7::bits::hash_combine(hash, static_cast<size_t>(vertex_attribute_location.location));
        }
        return hash;
    }

    bool VertexArrayBindingKey::operator==(const VertexArrayBindingKey& rhs) const noexcept
    {
        return vertex_buffer_binding == rhs.vertex_buffer_binding && vertex_shader_id == rhs.vertex_shader_id;
    }

    size_t VertexArrayBindingKey::hash() const noexcept
    {
        size_t hash = vertex_buffer_binding.hash();
        cl7::bits::hash_combine(hash, vertex_shader_id.hash());
        return hash;
    }



    /**
     * Determines the vertex attribute locations of the specified (vertex shader)
     * program based on the naming convention of its inputs. Inputs that do not
     * follow the convention are logged and ignored.
     */
    VertexAttributeLocations query_vertex_attribute_locations(GLuint program)
    {
        VertexAttributeLocations vertex_attribute_locations;

        GLint input_count = 0;
        glGetProgramInterfaceiv(program, GL_PROGRAM_INPUT, GL_ACTIVE_RESOURCES, &input_count);

        for (GLint input_index = 0; input_index < input_count; ++input_index)
        {
            static constexpr GLenum PROPERTIES[] = {GL_NAME_LENGTH, GL_LOCATION};
            GLint values[2] = {};
            glGetProgramResourceiv(program, GL_PROGRAM_INPUT, static_cast<GLuint>(input_index), 2, PROPERTIES, 2, nullptr, values);

            cl7::astring name(static_cast<size_t>((std::max)(values[0], 1)), '\0');
            GLsizei written = 0;
            glGetProgramResourceName(program, GL_PROGRAM_INPUT, static_cast<GLuint>(input_index), static_cast<GLsizei>(name.size()), &written, name.data());
            name.resize(static_cast<size_t>(written));

            // Built-in inputs (such as gl_VertexID) have no location.
            if (name.starts_with("gl_") || values[1] < 0)
                continue;

            VertexAttributeLocation vertex_attribute_location{.semantic = Semantic::POSITION, .semantic_index = 0, .location = static_cast<GLuint>(values[1])};
            if (!_parse_semantic(name, vertex_attribute_location.semantic, vertex_attribute_location.semantic_index))
            {
                LOG_WARNING(u8"The vertex shader input \"" + cl7::text::codec::to_utf8(name) + u8"\" does not follow the naming convention (semantic name plus optional index, such as TEXCOORD0) and is ignored.");
                continue;
            }

            vertex_attribute_locations.push_back(vertex_attribute_location);
        } // for each input

        std::ranges::sort(vertex_attribute_locations, [](const auto& a, const auto& b) {
            if (a.semantic != b.semantic)
                return a.semantic < b.semantic;
            return a.semantic_index < b.semantic_index;
        });

        return vertex_attribute_locations;
    }

    /**
     * Creates an OpenGL vertex array object that maps the vertex elements of the
     * specified layout to the specified vertex attribute locations. The vertex
     * streams correspond to the binding indices of the vertex array object, the
     * buffers themselves are not part of it. Returns 0 on failure.
     */
    GLuint create_gl_vertex_array(const shared::meshes::ComposedVertexLayout& composed_vertex_layout, const VertexAttributeLocations& vertex_attribute_locations)
    {
        GLuint vertex_array = 0;
        glCreateVertexArrays(1, &vertex_array);
        if (!vertex_array)
        {
            LOG_ERROR(u8"The OpenGL vertex array object could not be created.");
            return 0;
        }

        std::vector<bool> provided(vertex_attribute_locations.size(), false);

        for (unsigned stream_index = 0; stream_index < composed_vertex_layout.stream_count; ++stream_index)
        {
            const auto& vertex_layout = composed_vertex_layout.vertex_layouts[stream_index];
            if (vertex_layout.elements.empty())
                continue;

            unsigned offset = 0;

            for (const auto& element : vertex_layout.elements)
            {
                for (size_t i = 0; i < vertex_attribute_locations.size(); ++i)
                {
                    const auto& vertex_attribute_location = vertex_attribute_locations[i];
                    if (vertex_attribute_location.semantic != element.semantic || vertex_attribute_location.semantic_index != element.semantic_index)
                        continue;

                    glEnableVertexArrayAttrib(vertex_array, vertex_attribute_location.location);
                    _set_attrib_format(vertex_array, vertex_attribute_location.location, element.data_type, offset);
                    glVertexArrayAttribBinding(vertex_array, vertex_attribute_location.location, stream_index);
                    provided[i] = true;
                    break;
                }

                offset += element.get_size();
            } // for each vertex element

            glVertexArrayBindingDivisor(vertex_array, stream_index, composed_vertex_layout.instance_data_step_rates[stream_index]);
        } // for each vertex stream

        for (size_t i = 0; i < vertex_attribute_locations.size(); ++i)
        {
            if (!provided[i])
                LOG_WARNING(u8"The vertex shader input " + _semantic_to_string(vertex_attribute_locations[i].semantic, vertex_attribute_locations[i].semantic_index) + u8" is not provided by the bound vertex buffers.");
        }

        return vertex_array;
    }



} // namespace xl7::graphics::impl::opengl::meshes
