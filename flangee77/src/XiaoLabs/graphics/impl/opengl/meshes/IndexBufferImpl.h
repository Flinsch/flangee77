#ifndef XL7_GRAPHICS_IMPL_OPENGL_MESHES_INDEXBUFFERIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_MESHES_INDEXBUFFERIMPL_H
#include "../../../meshes/IndexBuffer.h"

#include "../prerequisites.h"



namespace xl7::graphics::impl::opengl {
    class ResourceFactoryImpl;
namespace meshes {



class IndexBufferImpl final
    : public graphics::meshes::IndexBuffer
{

public:
    class Attorney
    {
        static IndexBufferImpl* create(const CreateContext& ctx, const graphics::meshes::IndexBufferDesc& desc) { return new IndexBufferImpl(ctx, desc); }
        friend class opengl::ResourceFactoryImpl;
    };



    IndexBufferImpl() = delete;

    IndexBufferImpl(const IndexBufferImpl&) = delete;
    IndexBufferImpl& operator=(const IndexBufferImpl&) = delete;
    IndexBufferImpl(IndexBufferImpl&&) = delete;
    IndexBufferImpl& operator=(IndexBufferImpl&&) = delete;



    /**
     * Returns the name of the OpenGL buffer object.
     */
    GLuint get_gl_buffer() const { return _gl_buffer; }

    /**
     * Returns the OpenGL type of the indices.
     */
    GLenum get_gl_index_type() const { return _gl_index_type; }



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    explicit IndexBufferImpl(const CreateContext& ctx, const graphics::meshes::IndexBufferDesc& desc);
    ~IndexBufferImpl() override = default;



private:

    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool _acquire_impl() override;

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool _dispose_impl() override;

    /**
     * Flushes recent changes made to the local data copy by transferring them
     * "dirty" parts to the hardware and returns true after a successful transfer.
     */
    bool _flush_data_impl() override;



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The name of the OpenGL buffer object.
     */
    GLuint _gl_buffer = 0;

    /**
     * The OpenGL type of the indices.
     */
    GLenum _gl_index_type;

}; // class IndexBufferImpl



} // namespace meshes
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_MESHES_INDEXBUFFERIMPL_H
