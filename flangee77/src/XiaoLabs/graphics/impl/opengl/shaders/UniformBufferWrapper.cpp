#include "UniformBufferWrapper.h"

#include <CoreLabs/logging.h>

#include <algorithm>



namespace xl7::graphics::impl::opengl::shaders {



namespace {

    /**
     * Calculates the size of the uniform buffer, measured from the beginning of
     * the block (not from the first constant) and rounded up to a multiple of 16.
     */
    size_t _calculate_buffer_size(const graphics::shaders::ConstantBufferLayout& layout)
    {
        unsigned end = 0;
        for (const auto& constant_declaration : layout.constant_declarations)
            end = (std::max)(end, constant_declaration.offset + constant_declaration.size);

        return static_cast<size_t>((end + 15) / 16 * 16);
    }

} // namespace



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    UniformBufferWrapper::UniformBufferWrapper(graphics::shaders::ConstantBufferLayout layout)
        : _layout(std::move(layout))
        , _data(_calculate_buffer_size(_layout))
    {
        if (_data.empty())
            return;

        glCreateBuffers(1, &_gl_buffer);
        if (!_gl_buffer)
        {
            LOG_ERROR(u8"The OpenGL buffer object for a uniform buffer could not be created.");
            return;
        }

        glNamedBufferStorage(_gl_buffer, static_cast<GLsizeiptr>(_data.size()), _data.data(), GL_DYNAMIC_STORAGE_BIT);
    }

    UniformBufferWrapper::~UniformBufferWrapper()
    {
        if (_gl_buffer)
            glDeleteBuffers(1, &_gl_buffer);
    }



    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Checks whether the uniform buffer matches the specified layout.
     */
    bool UniformBufferWrapper::matches(const graphics::shaders::ConstantBufferLayout& layout) const
    {
        // A 1-to-1 correspondence is required, just like for
        // the "actual" constant buffers of Direct3D 11.
        if (layout.constant_declarations.size() != _layout.constant_declarations.size())
            return false;

        for (const auto& constant_declaration : layout.constant_declarations)
        {
            const bool found = std::ranges::any_of(_layout.constant_declarations, [&constant_declaration](const auto& candidate_declaration) {
                return candidate_declaration.offset == constant_declaration.offset
                    && candidate_declaration.size == constant_declaration.size
                    && candidate_declaration.constant_type == constant_declaration.constant_type
                    && candidate_declaration.constant_class == constant_declaration.constant_class
                    && candidate_declaration.row_count == constant_declaration.row_count
                    && candidate_declaration.column_count == constant_declaration.column_count
                    && candidate_declaration.element_count == constant_declaration.element_count
                    && candidate_declaration.name == constant_declaration.name;
            });

            if (!found)
                return false;
        } // for each constant declaration

        return true;
    }

    /**
     * Copies the mapped part of the given (source) constant buffer data into the
     * local copy of the data, marking it dirty if anything has changed.
     */
    bool UniformBufferWrapper::update(cl7::byte_view data, const graphics::shaders::ConstantMapping& constant_mapping)
    {
        assert(constant_mapping.size > 0);
        if (constant_mapping.size == 0)
            return true;

        assert(data.size() >= static_cast<size_t>(constant_mapping.source_offset + constant_mapping.size));
        assert(_data.size() >= static_cast<size_t>(constant_mapping.shader_offset + constant_mapping.size));

        std::byte* target = _data.data() + constant_mapping.shader_offset;
        const std::byte* source = data.data() + constant_mapping.source_offset;

        if (std::memcmp(target, source, constant_mapping.size) == 0)
            return true;

        std::memcpy(target, source, constant_mapping.size);

        const unsigned begin = constant_mapping.shader_offset;
        const unsigned end = constant_mapping.shader_offset + constant_mapping.size;
        if (_dirty_size == 0)
        {
            _dirty_offset = begin;
            _dirty_size = end - begin;
        }
        else
        {
            const unsigned dirty_begin = (std::min)(_dirty_offset, begin);
            const unsigned dirty_end = (std::max)(_dirty_offset + _dirty_size, end);
            _dirty_offset = dirty_begin;
            _dirty_size = dirty_end - dirty_begin;
        }

        return true;
    }

    /**
     * Transfers the dirty part of the local copy of the data to the OpenGL buffer
     * object.
     */
    bool UniformBufferWrapper::flush()
    {
        if (_dirty_size == 0)
            return true;

        if (!_gl_buffer)
            return false;

        glNamedBufferSubData(_gl_buffer, static_cast<GLintptr>(_dirty_offset), static_cast<GLsizeiptr>(_dirty_size), _data.data() + _dirty_offset);

        _dirty_offset = 0;
        _dirty_size = 0;
        return true;
    }

    /**
     * Increments the reference count and returns the new value.
     */
    unsigned UniformBufferWrapper::add_reference()
    {
        return ++_reference_count;
    }

    /**
     * Decrements the reference count and returns the new value.
     */
    unsigned UniformBufferWrapper::release()
    {
        assert(_reference_count > 0);
        if (_reference_count > 0)
            --_reference_count;
        return _reference_count;
    }



} // namespace xl7::graphics::impl::opengl::shaders
