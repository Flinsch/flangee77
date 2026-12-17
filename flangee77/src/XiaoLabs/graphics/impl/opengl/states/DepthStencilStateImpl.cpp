#include "DepthStencilStateImpl.h"

#include "../mappings.h"



namespace xl7::graphics::impl::opengl::states {



namespace {

    GLenum _gl_stencil_operation_from(graphics::states::StencilOperation stencil_operation)
    {
        switch (stencil_operation)
        {
        case graphics::states::StencilOperation::Keep:      return GL_KEEP;
        case graphics::states::StencilOperation::Zero:      return GL_ZERO;
        case graphics::states::StencilOperation::Replace:   return GL_REPLACE;
        case graphics::states::StencilOperation::IncrClamp: return GL_INCR;
        case graphics::states::StencilOperation::DecrClamp: return GL_DECR;
        case graphics::states::StencilOperation::Invert:    return GL_INVERT;
        case graphics::states::StencilOperation::IncrWrap:  return GL_INCR_WRAP;
        case graphics::states::StencilOperation::DecrWrap:  return GL_DECR_WRAP;
        default:
            assert(false);
        }

        return GL_KEEP;
    }

    DepthStencilStateImpl::GlStencilFaceValues _gl_stencil_face_values_from(const graphics::states::StencilOperationDesc& desc)
    {
        return {
            .function = mappings::_gl_comparison_function_from(desc.stencil_test_function),
            .stencil_fail_operation = _gl_stencil_operation_from(desc.stencil_fail_operation),
            .depth_fail_operation = _gl_stencil_operation_from(desc.depth_fail_operation),
            .pass_operation = _gl_stencil_operation_from(desc.pass_operation),
        };
    }

} // namespace



    /**
     * Maps the specified depth/stencil state descriptor to corresponding OpenGL
     * values.
     */
    DepthStencilStateImpl::GlValues DepthStencilStateImpl::map_gl_values(const graphics::states::DepthStencilStateDesc& desc)
    {
        return {
            .is_depth_testing_enabled = desc.is_depth_testing_enabled,
            .depth_mask = desc.is_depth_writing_enabled ? GL_TRUE : GL_FALSE,
            .depth_function = mappings::_gl_comparison_function_from(desc.depth_test_function),
            .is_stenciling_enabled = desc.is_stenciling_enabled,
            .stencil_test_mask = desc.stencil_test_mask,
            .stencil_write_mask = desc.stencil_write_mask,
            .front_face = _gl_stencil_face_values_from(desc.front_face_stenciling),
            .back_face = _gl_stencil_face_values_from(desc.back_face_stenciling),
        };
    }



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    DepthStencilStateImpl::DepthStencilStateImpl(const CreateContext& ctx, const graphics::states::DepthStencilStateDesc& desc)
        : DepthStencilState(ctx, desc)
        , _gl_values(map_gl_values(desc))
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool DepthStencilStateImpl::_acquire_impl()
    {
        return true;
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool DepthStencilStateImpl::_dispose_impl()
    {
        return true;
    }



} // namespace xl7::graphics::impl::opengl::states
