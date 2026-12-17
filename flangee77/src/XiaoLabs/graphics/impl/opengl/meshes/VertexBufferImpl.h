#ifndef XL7_GRAPHICS_IMPL_OPENGL_MESHES_VERTEXBUFFERIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_MESHES_VERTEXBUFFERIMPL_H
#include "../../../meshes/VertexBuffer.h"

#include "../prerequisites.h"



namespace xl7::graphics::impl::opengl {
    class ResourceFactoryImpl;
namespace meshes {



class VertexBufferImpl final
    : public graphics::meshes::VertexBuffer
{

public:
    class Attorney
    {
        static VertexBufferImpl* create(const CreateContext& ctx, const graphics::meshes::VertexBufferDesc& desc) { return new VertexBufferImpl(ctx, desc); }
        friend class opengl::ResourceFactoryImpl;
    };



    VertexBufferImpl() = delete;

    VertexBufferImpl(const VertexBufferImpl&) = delete;
    VertexBufferImpl& operator=(const VertexBufferImpl&) = delete;
    VertexBufferImpl(VertexBufferImpl&&) = delete;
    VertexBufferImpl& operator=(VertexBufferImpl&&) = delete;



    /**
     * Returns the name of the OpenGL buffer object.
     */
    GLuint get_gl_buffer() const { return _gl_buffer; }



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    explicit VertexBufferImpl(const CreateContext& ctx, const graphics::meshes::VertexBufferDesc& desc);
    ~VertexBufferImpl() override = default;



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

}; // class VertexBufferImpl



} // namespace meshes
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_MESHES_VERTEXBUFFERIMPL_H
