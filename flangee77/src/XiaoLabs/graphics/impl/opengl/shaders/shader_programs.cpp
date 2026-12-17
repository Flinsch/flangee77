#include "shader_programs.h"

#include "../../../GraphicsSystem.h"
#include "../../../pipeline/AbstractShaderStage.h"

#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>

#include <algorithm>
#include <vector>



namespace xl7::graphics::impl::opengl::shaders {



namespace {

    struct TypeInfo
    {
        graphics::shaders::ConstantType constant_type;
        unsigned row_count;
        unsigned column_count;
    };

    /**
     * Determines the constant type and the dimensions of the specified uniform
     * type. Returns false if the type is not supported.
     */
    bool _get_type_info(GLenum type, TypeInfo& type_info)
    {
        using graphics::shaders::ConstantType;

        switch (type)
        {
        case GL_FLOAT:              type_info = {.constant_type = ConstantType::Float, .row_count = 1, .column_count = 1}; return true;
        case GL_FLOAT_VEC2:         type_info = {.constant_type = ConstantType::Float, .row_count = 1, .column_count = 2}; return true;
        case GL_FLOAT_VEC3:         type_info = {.constant_type = ConstantType::Float, .row_count = 1, .column_count = 3}; return true;
        case GL_FLOAT_VEC4:         type_info = {.constant_type = ConstantType::Float, .row_count = 1, .column_count = 4}; return true;
        case GL_INT:                type_info = {.constant_type = ConstantType::Int, .row_count = 1, .column_count = 1}; return true;
        case GL_INT_VEC2:           type_info = {.constant_type = ConstantType::Int, .row_count = 1, .column_count = 2}; return true;
        case GL_INT_VEC3:           type_info = {.constant_type = ConstantType::Int, .row_count = 1, .column_count = 3}; return true;
        case GL_INT_VEC4:           type_info = {.constant_type = ConstantType::Int, .row_count = 1, .column_count = 4}; return true;
        case GL_BOOL:               type_info = {.constant_type = ConstantType::Bool, .row_count = 1, .column_count = 1}; return true;
        case GL_BOOL_VEC2:          type_info = {.constant_type = ConstantType::Bool, .row_count = 1, .column_count = 2}; return true;
        case GL_BOOL_VEC3:          type_info = {.constant_type = ConstantType::Bool, .row_count = 1, .column_count = 3}; return true;
        case GL_BOOL_VEC4:          type_info = {.constant_type = ConstantType::Bool, .row_count = 1, .column_count = 4}; return true;
        // A GLSL matCxR has C columns and R rows.
        case GL_FLOAT_MAT2:         type_info = {.constant_type = ConstantType::Float, .row_count = 2, .column_count = 2}; return true;
        case GL_FLOAT_MAT3:         type_info = {.constant_type = ConstantType::Float, .row_count = 3, .column_count = 3}; return true;
        case GL_FLOAT_MAT4:         type_info = {.constant_type = ConstantType::Float, .row_count = 4, .column_count = 4}; return true;
        case GL_FLOAT_MAT2x3:       type_info = {.constant_type = ConstantType::Float, .row_count = 3, .column_count = 2}; return true;
        case GL_FLOAT_MAT2x4:       type_info = {.constant_type = ConstantType::Float, .row_count = 4, .column_count = 2}; return true;
        case GL_FLOAT_MAT3x2:       type_info = {.constant_type = ConstantType::Float, .row_count = 2, .column_count = 3}; return true;
        case GL_FLOAT_MAT3x4:       type_info = {.constant_type = ConstantType::Float, .row_count = 4, .column_count = 3}; return true;
        case GL_FLOAT_MAT4x2:       type_info = {.constant_type = ConstantType::Float, .row_count = 2, .column_count = 4}; return true;
        case GL_FLOAT_MAT4x3:       type_info = {.constant_type = ConstantType::Float, .row_count = 3, .column_count = 4}; return true;
        default:
            return false;
        }
    }

    bool _is_sampler_type(GLenum type)
    {
        switch (type)
        {
        case GL_SAMPLER_1D:
        case GL_SAMPLER_2D:
        case GL_SAMPLER_3D:
        case GL_SAMPLER_CUBE:
        case GL_SAMPLER_1D_SHADOW:
        case GL_SAMPLER_2D_SHADOW:
        case GL_SAMPLER_1D_ARRAY:
        case GL_SAMPLER_2D_ARRAY:
        case GL_SAMPLER_1D_ARRAY_SHADOW:
        case GL_SAMPLER_2D_ARRAY_SHADOW:
        case GL_SAMPLER_CUBE_SHADOW:
        case GL_INT_SAMPLER_1D:
        case GL_INT_SAMPLER_2D:
        case GL_INT_SAMPLER_3D:
        case GL_INT_SAMPLER_CUBE:
        case GL_INT_SAMPLER_1D_ARRAY:
        case GL_INT_SAMPLER_2D_ARRAY:
        case GL_UNSIGNED_INT_SAMPLER_1D:
        case GL_UNSIGNED_INT_SAMPLER_2D:
        case GL_UNSIGNED_INT_SAMPLER_3D:
        case GL_UNSIGNED_INT_SAMPLER_CUBE:
        case GL_UNSIGNED_INT_SAMPLER_1D_ARRAY:
        case GL_UNSIGNED_INT_SAMPLER_2D_ARRAY:
            return true;
        default:
            return false;
        }
    }



    GLuint _get_active_resource_count(GLuint program, GLenum program_interface)
    {
        GLint count = 0;
        glGetProgramInterfaceiv(program, program_interface, GL_ACTIVE_RESOURCES, &count);
        return count > 0 ? static_cast<GLuint>(count) : 0;
    }

    GLint _get_resource_property(GLuint program, GLenum program_interface, GLuint index, GLenum property)
    {
        GLint value = 0;
        glGetProgramResourceiv(program, program_interface, index, 1, &property, 1, nullptr, &value);
        return value;
    }

    /**
     * Returns the name of the specified resource, without the "[0]" suffix of
     * arrays.
     */
    cl7::astring _get_resource_name(GLuint program, GLenum program_interface, GLuint index)
    {
        const GLint length = _get_resource_property(program, program_interface, index, GL_NAME_LENGTH);
        if (length <= 1)
            return {};

        cl7::astring name(static_cast<size_t>(length), '\0');
        GLsizei written = 0;
        glGetProgramResourceName(program, program_interface, index, length, &written, name.data());
        name.resize(static_cast<size_t>(written));

        if (name.ends_with("[0]"))
            name.resize(name.size() - 3);

        return name;
    }

    unsigned _to_stage_local(GLint binding, unsigned offset)
    {
        assert(binding >= 0 && static_cast<unsigned>(binding) >= offset);
        if (binding < 0 || static_cast<unsigned>(binding) < offset)
            return static_cast<unsigned>((std::max)(binding, 0));
        return static_cast<unsigned>(binding) - offset;
    }

    void _log_info_log(GLuint program, bool is_error)
    {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        if (length <= 1)
            return;

        cl7::astring info_log(static_cast<size_t>(length), '\0');
        GLsizei written = 0;
        glGetProgramInfoLog(program, length, &written, info_log.data());
        info_log.resize(static_cast<size_t>(written));

        const cl7::u8string messages = cl7::text::codec::to_utf8(info_log);
        for (size_t offset = 0; offset < messages.size(); )
        {
            size_t end = messages.find(u8'\n', offset);
            if (end == cl7::u8string::npos)
                end = messages.size();
            const cl7::u8string line = messages.substr(offset, end - offset);
            offset = end + 1;

            if (line.empty())
                continue;
            if (is_error)
                LOG_ERROR(line);
            else
                LOG_WARNING(line);
        }
    }

    /**
     * Moves the binding points of the uniform blocks and samplers of the specified
     * program from the stage-local slots to the actual OpenGL binding points.
     */
    void _offset_bindings(GLuint program, graphics::shaders::Shader::Type shader_type)
    {
        const BindingOffsets binding_offsets = get_binding_offsets(shader_type);

        if (binding_offsets.uniform_buffer > 0)
        {
            const GLuint block_count = _get_active_resource_count(program, GL_UNIFORM_BLOCK);
            for (GLuint block_index = 0; block_index < block_count; ++block_index)
            {
                const GLint binding = _get_resource_property(program, GL_UNIFORM_BLOCK, block_index, GL_BUFFER_BINDING);
                glUniformBlockBinding(program, block_index, static_cast<GLuint>(binding) + binding_offsets.uniform_buffer);
            }
        }

        if (binding_offsets.texture_unit > 0)
        {
            const GLuint uniform_count = _get_active_resource_count(program, GL_UNIFORM);
            for (GLuint uniform_index = 0; uniform_index < uniform_count; ++uniform_index)
            {
                if (_get_resource_property(program, GL_UNIFORM, uniform_index, GL_BLOCK_INDEX) != -1)
                    continue;
                if (!_is_sampler_type(static_cast<GLenum>(_get_resource_property(program, GL_UNIFORM, uniform_index, GL_TYPE))))
                    continue;

                const GLint location = _get_resource_property(program, GL_UNIFORM, uniform_index, GL_LOCATION);
                const GLint array_size = _get_resource_property(program, GL_UNIFORM, uniform_index, GL_ARRAY_SIZE);
                for (GLint element_index = 0; element_index < array_size; ++element_index)
                {
                    GLint unit = 0;
                    glGetUniformiv(program, location + element_index, &unit);
                    glProgramUniform1i(program, location + element_index, unit + static_cast<GLint>(binding_offsets.texture_unit));
                }
            } // for each uniform
        }
    }

    /**
     * Determines the declaration of the specified uniform (block member). Returns
     * false if the uniform is not supported.
     */
    bool _reflect_constant(GLuint program, GLuint uniform_index, const cl7::astring& block_name, graphics::shaders::ConstantDeclaration& constant_declaration)
    {
        static constexpr GLenum PROPERTIES[] = {GL_TYPE, GL_ARRAY_SIZE, GL_OFFSET, GL_ARRAY_STRIDE, GL_MATRIX_STRIDE, GL_IS_ROW_MAJOR};
        static constexpr auto PROPERTY_COUNT = static_cast<GLsizei>(std::size(PROPERTIES));
        GLint values[PROPERTY_COUNT] = {};
        glGetProgramResourceiv(program, GL_UNIFORM, uniform_index, PROPERTY_COUNT, PROPERTIES, PROPERTY_COUNT, nullptr, values);

        const auto type = static_cast<GLenum>(values[0]);
        const auto array_size = static_cast<unsigned>((std::max)(values[1], 1));
        const auto offset = static_cast<unsigned>(values[2]);
        const auto array_stride = static_cast<unsigned>((std::max)(values[3], 0));
        const auto matrix_stride = static_cast<unsigned>((std::max)(values[4], 0));
        const bool is_row_major = values[5] != 0;

        // The members of a uniform block with an instance name are prefixed by the
        // name of the block.
        cl7::astring name = _get_resource_name(program, GL_UNIFORM, uniform_index);
        if (name.starts_with(block_name + "."))
            name.erase(0, block_name.size() + 1);

        if (name.find('.') != cl7::astring::npos)
        {
            LOG_WARNING(u8"The structure member \"" + cl7::text::codec::to_utf8(name) + u8"\" of uniform block \"" + cl7::text::codec::to_utf8(block_name) + u8"\" is not supported and is ignored.");
            return false;
        }

        TypeInfo type_info;
        if (!_get_type_info(type, type_info))
        {
            LOG_WARNING(u8"The type of uniform \"" + cl7::text::codec::to_utf8(name) + u8"\" of uniform block \"" + cl7::text::codec::to_utf8(block_name) + u8"\" is not supported and the uniform is ignored.");
            return false;
        }

        const bool is_matrix = type_info.row_count > 1;

        graphics::shaders::ConstantClass constant_class;
        if (is_matrix)
            constant_class = is_row_major ? graphics::shaders::ConstantClass::MatrixRows : graphics::shaders::ConstantClass::MatrixColumns;
        else if (type_info.column_count > 1)
            constant_class = graphics::shaders::ConstantClass::Vector;
        else
            constant_class = graphics::shaders::ConstantClass::Scalar;

        // The "major" vectors of a matrix are matrix stride bytes apart, the last
        // one only counts with its actual size.
        unsigned element_size;
        if (!is_matrix)
            element_size = type_info.column_count * 4;
        else if (is_row_major)
            element_size = (type_info.row_count - 1) * matrix_stride + type_info.column_count * 4;
        else
            element_size = (type_info.column_count - 1) * matrix_stride + type_info.row_count * 4;

        constant_declaration.name = std::move(name);
        constant_declaration.constant_type = type_info.constant_type;
        constant_declaration.constant_class = constant_class;
        constant_declaration.row_count = type_info.row_count;
        constant_declaration.column_count = type_info.column_count;
        constant_declaration.element_count = array_size;
        constant_declaration.offset = offset;
        constant_declaration.size = (array_size - 1) * array_stride + element_size;
        constant_declaration.padded_size = constant_declaration.size;

        return true;
    }

} // namespace



    /**
     * Returns the offsets added to the (stage-local) slots of the specified shader
     * stage to get the actual OpenGL binding points.
     */
    BindingOffsets get_binding_offsets(graphics::shaders::Shader::Type shader_type)
    {
        if (shader_type != graphics::shaders::Shader::Type::PixelShader)
            return {.uniform_buffer = 0, .texture_unit = 0};

        const auto& capabilities = GraphicsSystem::instance().get_rendering_device()->get_capabilities();
        return {
            .uniform_buffer = capabilities.max_constant_buffer_slot_count,
            .texture_unit = capabilities.max_texture_sampler_slot_count,
        };
    }

    /**
     * Creates a separable OpenGL shader program from the given (preprocessed) GLSL
     * code and moves the binding points of its uniform blocks and samplers from
     * the stage-local slots (as declared via `layout(binding = N)`) to the actual
     * OpenGL binding points. Returns 0 on failure, after logging the compiler and
     * linker messages.
     */
    GLuint create_gl_shader_program(graphics::shaders::Shader::Type shader_type, cl7::byte_view glsl_code)
    {
        if (glsl_code.empty())
        {
            LOG_ERROR(u8"The given GLSL code is empty.");
            return 0;
        }

        GLenum gl_shader_type;
        switch (shader_type)
        {
        case graphics::shaders::Shader::Type::VertexShader:
            gl_shader_type = GL_VERTEX_SHADER;
            break;
        case graphics::shaders::Shader::Type::PixelShader:
            gl_shader_type = GL_FRAGMENT_SHADER;
            break;
        default:
            assert(false);
            return 0;
        }

        // The code is not necessarily null-terminated.
        const cl7::astring code{reinterpret_cast<const char*>(glsl_code.data()), glsl_code.size()};
        const GLchar* strings[] = {code.c_str()};

        const GLuint program = glCreateShaderProgramv(gl_shader_type, 1, strings);
        if (!program)
        {
            LOG_ERROR(u8"The OpenGL shader program could not be created.");
            return 0;
        }

        // Any compiler messages end up in the info log of the program.
        GLint link_status = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &link_status);
        if (link_status != GL_TRUE)
        {
            _log_info_log(program, true);
            glDeleteProgram(program);
            return 0;
        }

        _log_info_log(program, false);

        _offset_bindings(program, shader_type);

        return program;
    }

    /**
     * Performs a "reflection" on the specified OpenGL shader program (as created by
     * `create_gl_shader_program`) to determine its uniform blocks (constant
     * buffers) and samplers. The reported indices are the stage-local slots. A
     * sampler is reported as both texture and sampler declaration, because GLSL
     * combines the two.
     */
    graphics::shaders::ReflectionResult reflect_gl_shader_program(GLuint program, graphics::shaders::Shader::Type shader_type)
    {
        graphics::shaders::ReflectionResult reflection_result;
        reflection_result.success = false;

        if (!program)
            return reflection_result;

        const BindingOffsets binding_offsets = get_binding_offsets(shader_type);
        bool success = true;

        auto& constant_buffer_declarations = reflection_result.constant_buffer_declarations;
        auto& texture_sampler_declarations = reflection_result.texture_sampler_declarations;

        const GLuint block_count = _get_active_resource_count(program, GL_UNIFORM_BLOCK);
        for (GLuint block_index = 0; block_index < block_count; ++block_index)
        {
            cl7::astring block_name = _get_resource_name(program, GL_UNIFORM_BLOCK, block_index);
            const unsigned slot_index = _to_stage_local(_get_resource_property(program, GL_UNIFORM_BLOCK, block_index, GL_BUFFER_BINDING), binding_offsets.uniform_buffer);

            if (slot_index >= pipeline::AbstractShaderStage::MAX_CONSTANT_BUFFER_SLOTS)
            {
                LOG_ERROR(u8"The binding point " + cl7::text::codec::to_utf8(std::to_string(slot_index)) + u8" of uniform block \"" + cl7::text::codec::to_utf8(block_name) + u8"\" exceeds the supported number of constant buffer slots.");
                success = false;
                continue;
            }

            for (const auto& other : constant_buffer_declarations)
            {
                if (other.index != slot_index)
                    continue;
                LOG_ERROR(u8"The uniform blocks \"" + cl7::text::codec::to_utf8(other.name) + u8"\" and \"" + cl7::text::codec::to_utf8(block_name) + u8"\" share the binding point " + cl7::text::codec::to_utf8(std::to_string(slot_index)) + u8". Use layout(binding = N) to assign different ones.");
                success = false;
            }

            const auto variable_count = _get_resource_property(program, GL_UNIFORM_BLOCK, block_index, GL_NUM_ACTIVE_VARIABLES);
            std::vector<GLint> uniform_indices(static_cast<size_t>((std::max)(variable_count, 0)));
            if (!uniform_indices.empty())
            {
                static constexpr GLenum property = GL_ACTIVE_VARIABLES;
                glGetProgramResourceiv(program, GL_UNIFORM_BLOCK, block_index, 1, &property, static_cast<GLsizei>(uniform_indices.size()), nullptr, uniform_indices.data());
            }

            graphics::shaders::ConstantBufferDeclaration constant_buffer_declaration{.name = block_name, .index = slot_index, .layout = {}};
            for (const GLint uniform_index : uniform_indices)
            {
                graphics::shaders::ConstantDeclaration constant_declaration;
                if (_reflect_constant(program, static_cast<GLuint>(uniform_index), block_name, constant_declaration))
                    constant_buffer_declaration.layout.constant_declarations.emplace_back(std::move(constant_declaration));
            }

            constant_buffer_declaration.layout.sort_and_adjust_padded_sizes();
            constant_buffer_declarations.emplace_back(std::move(constant_buffer_declaration));
        } // for each uniform block

        const GLuint uniform_count = _get_active_resource_count(program, GL_UNIFORM);
        for (GLuint uniform_index = 0; uniform_index < uniform_count; ++uniform_index)
        {
            if (_get_resource_property(program, GL_UNIFORM, uniform_index, GL_BLOCK_INDEX) != -1)
                continue;

            cl7::astring name = _get_resource_name(program, GL_UNIFORM, uniform_index);

            if (!_is_sampler_type(static_cast<GLenum>(_get_resource_property(program, GL_UNIFORM, uniform_index, GL_TYPE))))
            {
                LOG_WARNING(u8"The uniform \"" + cl7::text::codec::to_utf8(name) + u8"\" outside of any uniform block is not supported and is ignored.");
                continue;
            }

            const GLint location = _get_resource_property(program, GL_UNIFORM, uniform_index, GL_LOCATION);
            const GLint array_size = _get_resource_property(program, GL_UNIFORM, uniform_index, GL_ARRAY_SIZE);

            GLint unit = 0;
            glGetUniformiv(program, location, &unit);

            graphics::shaders::TextureSamplerDeclaration texture_sampler_declaration;
            texture_sampler_declaration.type = graphics::shaders::TextureSamplerDeclaration::Type::Texture;
            texture_sampler_declaration.name = std::move(name);
            texture_sampler_declaration.index = _to_stage_local(unit, binding_offsets.texture_unit);
            texture_sampler_declaration.element_count = static_cast<unsigned>((std::max)(array_size, 1));

            if (texture_sampler_declaration.index + texture_sampler_declaration.element_count > pipeline::AbstractShaderStage::MAX_TEXTURE_SAMPLER_SLOTS)
            {
                LOG_ERROR(u8"The binding point of sampler \"" + cl7::text::codec::to_utf8(texture_sampler_declaration.name) + u8"\" exceeds the supported number of texture/sampler slots.");
                success = false;
                continue;
            }

            texture_sampler_declarations.push_back(texture_sampler_declaration);
            texture_sampler_declaration.type = graphics::shaders::TextureSamplerDeclaration::Type::Sampler;
            texture_sampler_declarations.emplace_back(std::move(texture_sampler_declaration));
        } // for each uniform

        reflection_result.success = success;
        return reflection_result;
    }



} // namespace xl7::graphics::impl::opengl::shaders
