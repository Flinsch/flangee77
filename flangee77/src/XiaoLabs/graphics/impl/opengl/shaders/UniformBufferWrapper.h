#ifndef XL7_GRAPHICS_IMPL_OPENGL_SHADERS_UNIFORMBUFFERWRAPPER_H
#define XL7_GRAPHICS_IMPL_OPENGL_SHADERS_UNIFORMBUFFERWRAPPER_H

#include "../../../shaders/ConstantBufferLayout.h"
#include "../../../shaders/ConstantMapping.h"

#include "../prerequisites.h"

#include <CoreLabs/byte_vector.h>
#include <CoreLabs/byte_view.h>



namespace xl7::graphics::impl::opengl::shaders {



/**
 * An OpenGL uniform buffer of a specific layout, along with a local copy of
 * its data. It is the counterpart of the "actual" constant buffers of
 * Direct3D 11 and can be shared by multiple shaders whose uniform blocks have
 * the same layout.
 */
class UniformBufferWrapper
{

public:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    UniformBufferWrapper() = delete;

    explicit UniformBufferWrapper(graphics::shaders::ConstantBufferLayout layout);

    UniformBufferWrapper(const UniformBufferWrapper&) = delete;
    UniformBufferWrapper& operator=(const UniformBufferWrapper&) = delete;
    UniformBufferWrapper(UniformBufferWrapper&&) = delete;
    UniformBufferWrapper& operator=(UniformBufferWrapper&&) = delete;

    ~UniformBufferWrapper();



    // #############################################################################
    // Properties
    // #############################################################################

    /**
     * Returns the layout of the uniform buffer.
     */
    const graphics::shaders::ConstantBufferLayout& get_layout() const { return _layout; }

    /**
     * Returns the size of the uniform buffer, in bytes.
     */
    unsigned get_size() const { return static_cast<unsigned>(_data.size()); }

    /**
     * Returns the name of the OpenGL buffer object.
     */
    GLuint get_gl_buffer() const { return _gl_buffer; }

    /**
     * Returns the number of shaders referencing the uniform buffer.
     */
    unsigned get_reference_count() const { return _reference_count; }

    /**
     * Returns the local copy of the data.
     */
    cl7::byte_view get_data() const { return _data; }

    /**
     * Indicates whether the local copy of the data has changed since the last
     * flush.
     */
    bool is_dirty() const { return _dirty_size > 0; }



    // #############################################################################
    // Methods
    // #############################################################################

    /**
     * Checks whether the uniform buffer matches the specified layout.
     */
    bool matches(const graphics::shaders::ConstantBufferLayout& layout) const;

    /**
     * Copies the mapped part of the given (source) constant buffer data into the
     * local copy of the data, marking it dirty if anything has changed.
     */
    bool update(cl7::byte_view data, const graphics::shaders::ConstantMapping& constant_mapping);

    /**
     * Transfers the dirty part of the local copy of the data to the OpenGL buffer
     * object.
     */
    bool flush();

    /**
     * Increments the reference count and returns the new value.
     */
    unsigned add_reference();

    /**
     * Decrements the reference count and returns the new value.
     */
    unsigned release();



private:

    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The layout of the uniform buffer.
     */
    graphics::shaders::ConstantBufferLayout _layout;

    /**
     * The local copy of the data.
     */
    cl7::byte_vector _data;

    /**
     * The name of the OpenGL buffer object.
     */
    GLuint _gl_buffer = 0;

    /**
     * The number of shaders referencing the uniform buffer.
     */
    unsigned _reference_count = 0;

    /**
     * The offset of the dirty part of the local copy of the data, in bytes.
     */
    unsigned _dirty_offset = 0;

    /**
     * The size of the dirty part of the local copy of the data, in bytes.
     */
    unsigned _dirty_size = 0;

}; // class UniformBufferWrapper



} // namespace xl7::graphics::impl::opengl::shaders

#endif // XL7_GRAPHICS_IMPL_OPENGL_SHADERS_UNIFORMBUFFERWRAPPER_H
